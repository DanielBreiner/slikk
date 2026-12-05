# Recording: a rethink (design document, first version)

*2026-12-05. Written while the owner was away, for the owner to review. It starts from the "Recording" section of
[../../to-rethink.md](../../to-rethink.md) and the review's P5 / P5a ([../../ui-review-2026-12.md](../../ui-review-2026-12.md)).
Nothing in the firmware was changed: the prototype lives in a patch (see [the appendix](#appendix-how-the-pictures-were-made)).*

**Pictures.** Every picture says what it is:
- **Real render**: drawn by the firmware's own UI code (tests/ui_render.c through tools/screens), at 2x. Some of them
  come from the prototype patch and are marked so.
- **Drawing**: an SVG mockup or diagram drawn for this document (tools/mock.py, tools/flows.py). Drawings show the idea,
  not the pixels: the fonts and spacing are not the firmware's.

---

## Contents

1. [Summary](#1-summary)
2. [How recording works today](#2-how-recording-works-today)
3. [The problems](#3-the-problems)
4. [Who records what: goals and flows](#4-who-records-what-goals-and-flows)
5. [How other instruments do it](#5-how-other-instruments-do-it)
6. [Principles for the redesign](#6-principles-for-the-redesign)
7. [Five models](#7-five-models)
8. [Decisions every model needs](#8-decisions-every-model-needs)
9. [The models side by side](#9-the-models-side-by-side)
10. [Recommendation](#10-recommendation)
11. [Open questions for the owner](#11-open-questions-for-the-owner)
12. [Implementation sketch](#12-implementation-sketch)
13. [Appendix: how the pictures were made](#appendix-how-the-pictures-were-made)

---

## 1. Summary

**Today**, REC arms *the selected track*. Several tracks can be armed, and REC on any armed track disarms *all* of
them. Arming while stopped starts the transport, except on NOTES' piano roll, where it arms step entry instead. The
header's REC ring takes the place of the play/stop icon; it is filled when the *selected* track is armed and outlined
when *another* one is. On HOME's lanes the same filled/outlined pair means *playing/stopped*, and the mixer uses red
squares. Knob recording, the count-in and the TAKE have their own rules and no common sign.

**The main problems** (section 3): one press does different things depending on the page and on what else is armed;
the screen does not say which tracks record; the same mark means different things in different places; you can't
prepare a multi-track recording while stopped; knob recording is invisible.

**Five models** are worked out (section 7): **A** REC follows the selected track; **B** one armed track, more on
purpose; **C** arm marks plus a REC button that punches in (tape style); **D** a dedicated record view; **E** STEP and
LIVE as two named modes.

**The recommendation** (section 10) is model **A with pins**: REC is one switch ("recording is on"). It records the
selected track, and recording follows the selection. For multi-channel MIDI you pin tracks in the REC layer
(SHIFT + REC). REC no longer starts the transport: stopped, REC means READY (on NOTES the keys write steps), and PLAY
starts recording, with the count-in. One set of signs is used everywhere: a **REC chip** in the header names the
tracks ("REC 3", "REC 1 3 5", "STEP 1"); filled means recording now and outlined means ready; the play/stop icon is
always the transport. The sign part was prototyped and rendered (section 10.2).

---

## 2. How recording works today

Read from the code on 2026-12-05 (branch ux/research, Skiff 2.7.2): `ui_input.c` (`rec_tap`, `play_press`,
`live_rec_sel`, `seq_entry`, `rec_pass_undo`, the button loop), `seq.c` (`rec_on`, `rec_note`, `rec_put`,
`rec_hold`, the count-in `cin_*`, `input_on`), `motion.c` (`motion_capture`), `take.c` / `ui_take.c` (TAKE,
FREE TAKE), `ui_layer.c` (the REC layer), `ui_blocks.c` / `ui_draw.c` / `ui_home.c` / `ui_graph.c` (the signs), and
the tests (`tests/ui_test.c` `test_rec`, `test_step_rec`, the REC layer and count-in tests; `tests/motion_test.c`).

### 2.1 Words

| Word | Meaning today |
|---|---|
| **armed** | a bit per track in `song.rec`. Set and cleared only by `rec_tap`. Not saved in projects. Kept across stops, page changes and track changes. |
| **recording (live)** | `rec_on(t)`: the track is armed **and** the transport plays. Notes go into the nearest step (`rec_note`). |
| **step entry** | the track is armed, the transport is stopped, and NOTES' piano roll is open (`roll_on`). The keys write the cursor step (`seq_entry`). |
| **count-in** | `cin_bars` (REC layer: OFF, 1 BAR, 2 BARS). It runs when the transport starts from stop with *any* track armed. |
| **motion / automation** | knob moves recorded as automation events (`motion_capture`), only for the *selected* track, when it is armed and playing. 64 records shared by all tracks. |
| **TAKE** | SHIFT + SAVE while playing and *not* recording: the last whole pass of what you played goes into the track (`take_commit`). |
| **FREE TAKE** | SHIFT + SAVE while stopped: what you played since the stop, with a guessed tempo, in a picker (`free_open`). |
| **pass** | one run through the track's LEN steps. |

### 2.2 Every way to start, stop, arm and record

| # | Action | What happens |
|---|---|---|
| 1 | **REC** on a not-armed selected track | It is armed. If the transport is stopped and you are not on NOTES' roll, the transport starts (`chain_top`, `transport_req = 1`), and the count-in runs first if it is set. On the roll it stays stopped: "KEYS WRITE STEPS". On the drum grid: "KEYS RECORD LANES". On NOTES while playing: "KEYS RECORD LIVE". Works on every page and in every layer; not in MENU, ABOUT, NAME or a dialog. |
| 2 | **REC** on an armed selected track | **Every** track is disarmed (1.4.1). The transport goes on. |
| 3 | **REC** on a not-armed track while another is armed | This track is armed too (several armed). Stopped: the transport starts. |
| 4 | **REC** on SEQ > SONG (timeline) | Arms when released; REC + EDIT deletes the entry instead. |
| 5 | **SHIFT + REC** | Opens the REC layer, locked; nothing is armed. A REC tap closes it. |
| 6 | **REC held + PLAY** | Armed and playing (no layer). |
| 7 | **PLAY**, stopped, a track armed | The count-in (if set), then live recording. On NOTES this ends step entry: the keys now record live. |
| 8 | **PLAY**, playing | Stop. The arm stays (back to step entry on NOTES). |
| 9 | **PLAY** during the count-in | Cancels it; nothing is recorded. |
| 10 | **REC** during the count-in | Disarms; from the code, the count-in seems to finish and the transport plays with nothing armed. |
| 11 | **Keys** | Play the selected track. Recorded if it is armed and playing (with the ARP on, the ARP's notes are recorded, not the keys). On the roll, armed and stopped: step entry (PRESETS while a key is held sets the length; EDIT clears the cursor step). Not armed on the roll: they pick notes, and the header says "[REC] WRITE STEPS" now and then. |
| 12 | **Drum grid keys** | White keys always toggle steps (armed or not). Lane keys play the lanes, recorded live when armed and playing. |
| 13 | **MIDI IN notes** | GLO > SYSTEM ROUT CH1-6: channel n plays track n and records into it if *that* track is armed. ROUT SEL: every channel plays the selected track. MIDI can't step-enter (`seq_entry` reads the panel keys only). |
| 14 | **MIDI IN CCs** (standard map) | Set the parameter on the channel's track; recorded as automation **only on the selected track** (`motion_capture` checks `t == TSEL`). |
| 15 | **Knob turns** (HOME, sound pages, MIXER, DRUM-X lanes, web editor) | Recorded as automation events on the selected track, when it is armed and playing, quantised to the nearest step; an event at the same step and parameter is replaced. |
| 16 | **Notes in the count-in's last eighth** | Kept and put on step 1 (`cin_keep`, `cin_record`). |
| 17 | **SHIFT + SAVE** | Playing, not recording: TAKE. Stopped: FREE TAKE. Recording: refused, "DISARM REC FOR A TAKE". |
| 18 | **REC layer, F3 held** | CLEAR the selected track's steps and automation (one undo). |
| 19 | **SAVE held** | Undo. Arming takes an undo copy of the selected track ("RECORDING"); disarming with nothing recorded drops it. |

### 2.3 What a recorded note becomes

- **Quantised** to the nearest (swung) step: the playing one, or the next one if you are past its middle. With RAND
  direction, the playing one.
- **Overdub only.** A POLY step adds the note (up to 4 notes); MONO, LEGATO and UNISON replace the step's note. A drum
  hit adds a lane hit. There is no replace mode and no way to erase while recording.
- **Held notes** become TIEs (`rec_hold`); on a POLY track going forward, overlapping notes tie each on their own (2.0).
- **FEEL** (REC layer, knob 4) keeps the played timing as the step's NUDGE.
- **Velocity** over 110 sets the accent.

### 2.4 Every sign of recording today

| Where | Sign | Meaning |
|---|---|---|
| REC LED | lit | some track is armed (LEDS INV: it breathes). It breathes while the REC layer is open. |
| PLAY LED | green on each beat | the count-in |
| Header, left | the REC ring **replaces** the play/stop icon | filled: the *selected* track is armed; outlined: *another* track is armed. Playing or stopped look the same, except that the position "1.1" turns grey when stopped. |
| Header, left (count-in) | the play icon in the accent colour | counting in |
| HOME lane | a REC disc in place of the track's number (P5a, commit 3a8bb69) | filled: armed **and playing**; outlined: armed and stopped |
| HOME lane | a small dot after the number | MIDI IN is playing this track |
| MIXER strip | a small red square | filled: armed and playing; outlined: armed and stopped |
| Header message | "KEYS WRITE STEPS", "KEYS RECORD LIVE", "KEYS RECORD LANES", "[REC] WRITE STEPS" | the only place where the mode is named; gone after a moment |
| NOTES footer | "KEYS: WRITE" or "KEYS: PICK"; "EDIT: DELETE" or "SHIFT + EDIT: DELETE" | armed or not |
| Count-in | a full-screen overlay: COUNT-IN, 1 BAR / BAR 1 OF 2, the four beats, "RECORDING STARTS AFTER 1", PLAY: STOP | counting in |
| MENU, ABOUT | the REC ring in their header ("● OCT-" in ABOUT) | armed |
| SHIFT map | "+ REC / REC SET", "+ SAVE / TAKE" | |
| TAKE box | "TAKE KEPT / 14 NOTES, 3 KNOB MOVES / HOLD SAVE: UNDO" | a TAKE |
| Undo box | "UNDO RECORDING / 1 OF 3 UNDONE" | undoing a recording pass |
| Knob card | the card turned lights up (the accent), as any turn does | nothing says the move is being written |

### 2.5 The current screens

![Header variants (real render)](img/current-header.png)
*Real render. The header's REC ring. (1) Playing, the selected track armed: filled ring. (2) Playing, another track
(T3) armed: outlined ring, and nothing says which one. (3) **Stopped**, the selected track armed: the same filled ring as
(1); only the grey "1.1" shows it is stopped. (4) Stopped, T1 T3 T5 armed, T3 selected: the header says "filled", the
lanes say "outlined".*

![Lane and mixer marks (real render)](img/current-marks.png)
*Real render. The same three armed tracks while playing (1) and stopped (2): HOME's discs are filled when playing and
outlined when stopped. The mixer (3, 4) says the same thing with small squares.*

![Which track (real render)](img/current-which.png)
*Real render. (1) T1 and T5 armed, T3 selected: the header shows an outlined ring, and only HOME's lanes tell you which
tracks. (2) The library's six-track HOME: T1 armed, T5 selected. (3) The six-track MIXER with T2 and T4 armed.*

![Step entry and live recording on NOTES (real render)](img/current-step.png)
*Real render. (1) NOTES, stopped, armed: step entry. Only the header ring and "EDIT: DELETE" in the footer say so; the
cursor looks as it does when nothing is armed. (2) The message right after arming. (3) Playing and armed: live
recording, the same look plus the playhead. (4) The drum grid, armed: its white keys still toggle steps.*

![Count-in (real render)](img/current-countin.png)
*Real render. The count-in covers the page. (1) 1 BAR, on its second beat. (2) 2 BARS. (3) Three tracks armed: the
screen doesn't say which ones will record.*

![TAKE and FREE TAKE (real render)](img/current-take.png)
*Real render. (1) The hint after a stop. (2) TAKE KEPT. (3) TAKE PARTIAL. (4) SHIFT + SAVE while recording: refused.
(5, 6) The FREE TAKE picker: guess, bars, first note, tempo.*

![Knob recording (real render)](img/current-motion.png)
*Real render. (1) SEQ > AUTOMATION while armed: PLAY OFF, 0 RECORDS. (2) A knob (ATTACK) turned while recording. (3)
The same turn while not recording: the card looks the same.*

![REC layer and SHIFT map (real render)](img/current-layer.png)
*Real render. (1) SHIFT + REC: the REC layer (CLEAR held, CLICK, COUNT-IN, CLICK LEVEL; knob 4 FEEL). (2) The same,
armed. (3) SHIFT's map: "+ REC / REC SET", "+ SAVE / TAKE".*

![Undo and ABOUT (real render)](img/current-undo.png)
*Real render. (1) Undoing a recording pass. (2) ABOUT with a track armed: the back hint is cut to "● OCT-" (review,
17.1.2).*

![Today as states (drawing)](img/states-today.svg)
*Drawing. Today's states and what moves between them.*

---

## 3. The problems

Numbered R1..R12 so the owner can answer them one by one.

**R1. Several armed tracks happen by accident, and you can't drop one.** Arming is per track, but REC acts only on the
selected track. Select T1, REC, select T3, REC: both are armed, often without meaning to. Then REC on either one
disarms *all* (1.4.1, so that a lit REC LED could always be turned off). There is no way to disarm just one track.
This is the owner's main complaint.

**R2. The screen doesn't say which tracks record.** The header's ring says "the selected track" (filled) or "some other
track" (outlined). HOME's lanes (since the P5a stopgap) and the mixer say which, but other pages (NOTES, sound pages,
FX) only have the header.

**R3. One mark, three meanings.** Filled vs outlined means *selected vs another* in the header, *playing vs stopped* on
HOME's lanes, and the mixer uses a square for *playing vs stopped*. The two can contradict each other on the same
screen (current-header.png, 4).

**R4. REC hides the transport.** The REC ring takes the play/stop icon's place. Armed and stopped looks almost like
armed and playing (only the grey "1.1" differs, current-header.png, 1 and 3).

**R5. REC from stop depends on the page.** On NOTES' roll it arms step entry and the transport stays stopped; on every
other page (the drum grid too) it starts the transport and records live. The difference can only be learned, and the
message that names it is gone after a moment.

**R6. You can't prepare a multi-track recording while stopped.** Arming from stop starts the transport (R5). To arm
T1, T3 and T5 for a multi-channel MIDI source you have to arm the first, let it run (or stop it and arm again, which
starts it again), or do it all on NOTES' roll.

**R7. Multi-arm records only half of the input.** On the other armed tracks, notes from MIDI are recorded, but their
CCs (and any knob) are not: `motion_capture` records the selected track only. The undo copy is also taken for the
selected track only, and the "nothing recorded" clean-up looks at the selected track only.

**R8. Knob recording is invisible and can't be turned off.** A turn that writes automation looks like any other turn.
To overdub notes without recording a stray tweak you have to keep your hands off the knobs. The 64 records are shared
by all tracks, and the only warning comes when they are full.

**R9. Overdub is the only way.** There is no replace mode and no erase while recording (Elektron, MPC and Circuit all
have one or the other). On MONO tracks a recorded note silently replaces the step's note, which is a kind of replace
nobody asked for.

**R10. The count-in hides the page and doesn't say what will record.** It covers everything under the header, so on
NOTES you can't see where you are about to record. It says "RECORDING STARTS AFTER 1" but not which tracks, and REC
during the count-in seems to disarm without stopping it.

**R11. Two names for TAKE.** The playing take's box says "TAKE KEPT", its header message says "FREE TAKE T1", and its
undo copy is labelled "FREE TAKE", which is the name of the stopped take (review P7). The refusal "DISARM REC FOR A
TAKE" uses the word *disarm*, which appears nowhere else on the screen.

**R12. Step entry is keys only.** MIDI IN can't step-enter, and there is no sign of *where* the keys will write except
the ordinary cursor frame.

---

## 4. Who records what: goals and flows

Five things people want to do. The first three are the everyday ones.

| Flow | Goal | Who |
|---|---|---|
| **F1** Jam a loop live | play a line over the running loop until it sounds right, keep it, move on | everyone; the core groovebox loop |
| **F2** Record from an external keyboard | play a part on a bigger keyboard over MIDI into one track | owners of a MIDI keyboard |
| **F3** Step-enter notes | write a bass line or chords note by note, stopped, at the cursor | acid-style programmers; careful editing |
| **F4** Record knob moves | a filter sweep or a decay change that plays back with the pattern | sound shapers |
| **F5** Record several tracks from a multi-channel source | a DAW, a sequencer or a split keyboard sends channels 1..6 at once | studio users (1.4.1 added multi-arm for this) |

![The five flows today (drawing)](img/flows-today.svg)
*Drawing. Each flow press by press, with the traps of today in red.*

What the flows ask for:
- F1 must stay **one or two presses** from silence to recording, and stopping recording must not stop the music.
- F2 and F5 need the screen to say **which tracks record** and **which input feeds them**.
- F3 needs the mode named, and the place where the keys write marked.
- F4 needs the knob's write to be visible, and a way to record notes without knobs.
- Every flow needs **one undo** that takes the whole pass back.

---

## 5. How other instruments do it

General knowledge of common instruments, for patterns only (no design is copied). The details are from memory and may be
off by a firmware version; the owner may want to check the ones that matter.

| Instrument | Arming / target | Live vs step | Signs | Overdub, erase, undo |
|---|---|---|---|---|
| **Elektron** (Digitakt, Syntakt, Digitone) | records the *active* track; no per-track arm. MIDI can pick the track by channel (an auto channel) | REC alone = grid (step) recording; REC + PLAY = live recording | the REC key lit (grid) or blinking (live); the trigs show what is written | live is overdub; hold NO + a trig to erase that sound while recording; knob turns in live mode become locks |
| **Teenage Engineering** (OP-1, OP-Z, OP-XY) | the current track; one red record state | live by default; step entry is a mode of the sequencer | the screen turns to a "recording" look; red is used only for recording | undo of the last take on some models |
| **Polyend Tracker** | the pattern under the cursor | REC toggles edit mode (step entry at the cursor); live recording is REC with PLAY | a red frame around the pattern while in record mode | overwrite at the cursor in step mode |
| **Ableton Push / Live** | per-track arm buttons; by default **arm follows selection** ("auto-arm") and arming is *exclusive*; Ctrl/Cmd adds tracks | session record (overdub into the clip) vs a new clip; step sequencing is always on in the step view | arm buttons red on each track; the record button lit or blinking (count-in) | separate *automation arm*; "Capture MIDI" keeps what you just played (like Skiff's TAKE); undo per action |
| **Akai MPC** | the current track; multi-track MIDI recording needs explicit per-track arm | **REC** (replaces) and **OVERDUB** are two buttons; step entry in the step sequencer | REC/OVERDUB LEDs; the screen shows the loop counter | hold ERASE + a pad while playing to erase; "undo sequence" takes back the last pass |
| **Roland** (TR-8S, MC-707) | the current track | TR-REC (step) vs real-time recording | step LEDs; the REC LED | hold CLEAR + a pad to erase while playing |
| **Novation Circuit** | the current track | REC toggles live recording; the pads in step view write steps | the REC button red | knob moves are recorded while REC is on; CLEAR + a step erases |

**Patterns that come back:**
1. **The target is the current track** on almost every hardware groovebox. Per-track arming shows up where there is
   a DAW-like track list (Push, MPC), and even there it is *exclusive by default*, with a modifier to add tracks.
2. **Step and live are named apart**, either as two gestures (Elektron REC vs REC + PLAY, Roland TR-REC vs real time) or
   as a mode with a strong frame (Polyend).
3. **REC alone rarely starts the transport.** Live recording is REC + PLAY, or REC while already playing. One-press
   "record from silence" is the exception (OP-1 style tape).
4. **One red thing means recording**, and it is big: a frame, a lit button, a red screen. Hardware uses blinking for
   *armed/ready/counting* and steady for *recording*.
5. **Erase while playing** is a held button plus the sound (Elektron NO + trig, MPC ERASE + pad, Roland CLEAR + pad).
6. **Knob recording follows REC**, and some products separate it (Ableton's automation arm).
7. **Capture after the fact** (Ableton's Capture MIDI) is respected as a separate, safe feature; Skiff's TAKE is that.

---

## 6. Principles for the redesign

1. **One switch, one meaning.** REC means the same thing on every page and whatever else is armed.
2. **Name the target.** The screen always says which tracks record, by number, wherever you are.
3. **The transport icon is the transport.** Play/stop is never replaced by REC.
4. **One mark, one meaning everywhere:** filled = recording now, outlined = ready (stopped or counting in). The same in
   the header, on the lanes, in the mixer and on the LED (steady vs blinking).
5. **What you play is what is recorded:** the target is the track you hear, unless you have *chosen* otherwise.
6. **Every mode has a name on the screen while it lasts**, not only in a message that fades.
7. **One pass, one undo.**
8. **Cheap for the ISR.** `seq.c`'s recording (`rec_on`, `rec_note`) should not change; the redesign lives in the UI.

---

## 7. Five models

Each model is a complete answer to "how do you say what records, and when". Section 8 then covers the decisions
every model needs anyway (transport, overdub, count-in, knobs, undo, TAKE).

### Model A: REC follows the selected track (with optional pins)

**Idea.** There are no per-track arms in the user's mind. REC is one switch: *recording is on*. It records the
selected track. Select another track while recording, and the recording moves with you. For F5 (multi-channel MIDI)
you **pin** tracks in the REC layer; while pins are set, they are what records, and the selection no longer matters.

**Rules.**
- REC toggles recording on/off for the whole instrument. The LED is that switch.
- The target is the selected track (FOLLOW), or the pinned tracks if any are pinned.
- Changing the selected track while recording moves the target (FOLLOW only).
- MIDI: with ROUT CH1-6, each target track records its own channel; with ROUT SEL, every channel records into the
  selected track.
- Knob moves and CCs record on every target track (this fixes R7).

**Screens.**

![Model A (drawing)](img/model-a-follow.svg)
*Drawing. A1: recording, the chip says REC 3. A2: ALGORITHM to T5, the chip says REC 5, and the lane disc moved. A3:
three pinned tracks recording. A4: the REC layer with a row of pins (keys C4..A4), and FOLLOW when none is pinned.*

**Buttons.**

| Control | Action |
|---|---|
| REC | recording on / off (stopped: READY, section 8.1) |
| ALGORITHM | select the track; with FOLLOW, the recording follows |
| SHIFT + REC | REC layer: CLEAR, CLICK, COUNT-IN, KNOBS; **pins** on keys C4..A4 (FOLLOW = none) |
| REC held + PLAY | record from here now |

**Pros.** The simplest model to explain ("REC records what you play"). R1 and R3 go away: there is no per-track arm to
forget. It matches Elektron, Circuit and Push's auto-arm. F1 and F2 become shorter. Building a loop track by track while
it runs needs only ALGORITHM between parts, no REC presses.
**Cons.** Moving to another track to tweak its sound while recording records the tweak (with KNOBS: REC). You have to
switch REC off first, or set KNOBS OFF. Pins are a second concept for the few who need F5.
**Migration.** `song.rec` stays the bit mask that `seq.c` reads; the UI keeps it equal to the target (selected track
or pins) while the switch is on, and 0 while it is off. Projects don't store arming, so nothing to convert. The
1.4.1 multi-arm users move to pins.
**Cost.** Small to medium (section 12): `rec_tap`, `track_select`, the REC layer's pin row, the signs.
**Risks.** Accidental recording on a track you only wanted to listen to (mitigated by the chip, which changes number as
you move, and by KNOBS OFF). Pins left set from last time could surprise you; the chip shows them ("REC 1 3 5").

### Model B: one armed track, more on purpose (exclusive arm)

**Idea.** Keep per-track arming, but make it *exclusive*: REC arms the selected track and disarms any other. Adding a
track takes a deliberate gesture. Arming stays put when you select another track. This is Ableton's "exclusive arm"
default, and the owner's first suggestion.

**Rules.**
- REC on a not-armed track: it becomes **the** armed track; others are disarmed ("REC MOVED: T1 > T3").
- REC on the armed track: disarms it.
- REC held + ALGORITHM (or REC held + a track key in a layer) adds or removes a track ("REC + T3: T1 T3 ARMED").
- With several armed, REC on one of them disarms only that one (fixing R1's "all at once").
- Selecting another track does not move the arm.

![Model B (drawing)](img/model-b-exclusive.svg)
*Drawing. B1: T1 armed while T3 is selected: the chip names T1. B2: REC on T3 moves the arm. B3: REC held + ALGORITHM
adds T3. B4: stopped, ready, outlined.*

**Buttons.**

| Control | Action |
|---|---|
| REC | arm the selected track only / disarm it |
| REC held + ALGORITHM | add or remove the track turned to |
| SHIFT + REC | REC layer (as today) |

**Pros.** Closest to today and to the code (`song.rec` as is). The arm is stable: you can wander to other tracks
without recording them. Multi-arm still exists, but you can't get it by accident.
**Cons.** Two concepts stay (selected vs armed). Playing the keys on a not-armed selected track while another is armed
records nothing, which still surprises people (only the chip helps). "REC moved" is a new idea to learn.
**Migration.** Change `rec_tap`'s one line plus a REC-held gesture. Tests for 1.4.1 change.
**Cost.** Smallest of all.
**Risks.** The REC-held + knob gesture is hidden; it needs the SHIFT map and the REC layer to show it.

### Model C: arm marks + REC punches in (tape style)

**Idea.** Separate *which* from *when*. Arm marks are a standing setting per track (like a tape machine's track arm
switches), set in a list. REC is the record button: it punches in and out on all armed tracks. Nothing arms by itself;
by default the selected track is armed (so F1 needs no setup).

**Rules.**
- Arm marks: set per track in an ARM list (SHIFT + REC). Default: FOLLOW (the selected track).
- REC: punch in (start recording on all armed tracks) / punch out. Stopped: READY; PLAY starts.
- A PUNCH setting: NOW or at the next BAR / LOOP.
- MODE: OVERDUB or REPLACE.

![Model C (drawing)](img/model-c-punch.svg)
*Drawing. C1: two tracks armed, nothing recording ("ARMED 1 3", outlined). C2: playing, the marks wait. C3: REC
punches in on both. C4: the arm list.*

**Pros.** The clearest model for F5 and studio users. Punching at the bar makes clean takes easy. MODE and PUNCH have a
natural home.
**Cons.** Three states per track (not armed, armed, recording) instead of two. More words (ARMED, PUNCH). The arm list
is one more screen. F1 is the same as model A only while the default is FOLLOW.
**Migration.** A new bit mask for marks, `song.rec` as "recording now". The REC layer becomes the arm list or gets a
page.
**Cost.** Medium to large (a new list screen, punch timing in `seq.c` if "at the next bar").
**Risks.** Feels like a DAW on a pocket groovebox; "armed but not recording" is easy to misread without strong signs.

### Model D: a dedicated record view

**Idea.** REC opens a **RECORD** screen (replacing the REC layer) where everything about recording lives: the six
tracks with their arm and their input (KEYS, MIDI 2…), the mode (LIVE / STEP), count-in, click and knobs. PLAY records
from there. While recording, the view shows the loop, the bar and how many notes went into each track. You can leave
it: recording goes on, and the header chip says so.

![Model D (drawing)](img/model-d-view.svg)
*Drawing. D1: the record view, ready: T1 from the keys, T2 from MIDI 2. D2: recording: notes counted per track, the
loop and the bar. D3: back on HOME, still recording.*

**Buttons.**

| Control | Action |
|---|---|
| REC | open the RECORD view / close it (recording goes on) |
| keys C4..A4 (in the view) | arm tracks 1..6 |
| KNOB 1..4 | MODE, COUNT-IN, CLICK, KNOBS |
| PLAY (in the view) | record (with the count-in) / stop |

**Pros.** Everything is visible in one place, and it answers "what will happen" before it happens. A good home for
input routing (F2, F5), which today is hidden in GLO > SYSTEM. Recording progress (loop, bar, counts) gives
confidence.
**Cons.** One more screen to reach before you can record; F1 gets slower unless REC also works directly. It takes REC
away from its quick role. It is the biggest build.
**Migration.** Replaces the REC layer; arming logic as model A or C under it.
**Cost.** Large (a new page with its own drawing and input, plus the arming logic).
**Risks.** Two ways to record (in the view and outside) are worse than one; a view you have to visit is easy to forget
to close.

### Model E: STEP and LIVE as two named modes

**Idea.** This model doesn't answer *which track*, but *which kind* of recording. It removes R5 by giving each kind its
own gesture, as Elektron and Roland do: REC alone is **STEP** mode (on any page it opens NOTES or the drum grid at the
cursor), and REC + PLAY (or REC while playing) is **LIVE**. It combines with A, B or C for the target.

![Model E (drawing)](img/model-e-modes.svg)
*Drawing. E1: REC from HOME opens NOTES in STEP mode, with the cursor in red. E2: REC + PLAY: LIVE. E3: LIVE on HOME, the
same chip.*

**Pros.** No page-dependent surprises: the gesture says the mode. STEP is reachable from anywhere.
**Cons.** REC alone jumping to NOTES takes you away from where you were; REC while playing means LIVE and REC while
stopped means STEP, which is still a rule to learn. On a drum track STEP is the grid, which always edits steps anyway.
**Migration.** `rec_tap` gains a page jump; `roll_on` stops being the switch.
**Cost.** Small to medium.
**Risks.** Users who used REC from HOME to start jamming get a page jump instead.

---

## 8. Decisions every model needs

### 8.1 Does REC start the transport?

| Option | Rule | For | Against |
|---|---|---|---|
| **T1** today | REC from stop starts playing (count-in first), except on NOTES | one press from silence to recording | R5 and R6 stay |
| **T2** never | REC from stop = READY. PLAY (or REC held + PLAY) starts, with the count-in. On NOTES, READY is step entry | one rule everywhere; you can prepare several tracks; step entry is no longer an exception, just what READY means on NOTES; it matches the pattern of most grooveboxes | one more press for F1 from stop (but not while playing, which is the usual case) |
| **T3** a setting | MENU > REC STARTS PLAY ON/OFF | everyone gets their way | a setting to explain; two behaviours to test |

**Proposed: T2.** REC held + PLAY already works today ("REC held + PLAY: armed, no layer"), so the one-gesture start
exists.

### 8.2 Overdub, replace, erase

- Keep **overdub** as the default (it is what TAKE does too, and it never loses notes).
- Add **erase while recording**: hold EDIT while recording live, and the steps the playhead passes are cleared on the
  target track (with their locks), in one undo with the pass. On NOTES armed and stopped, EDIT already clears the
  cursor step, so EDIT keeps one meaning: *remove*.
- A **REPLACE** mode (each new pass clears what it plays over) can come later as a REC layer row; it is an open
  question (section 11).
- MONO's silent per-step replace stays (it is what MONO means), but it should be written in the manual.

### 8.3 Count-in

- Name the tracks: "T1 RECORDS AFTER 1", "T1 T3 T5 RECORD AFTER 1" (prototyped, section 10.2).
- REC during the count-in cancels it, as PLAY does.
- Later: a smaller count-in (in the header, or a band over the cards) that leaves the page visible, so on NOTES you
  see where you are about to record. Open question.

### 8.4 Knob recording

- A REC layer row **KNOBS: REC / OFF** (on by default, as today).
- While recording, the card being written gets a **red dot and a red gauge** (drawing below, R1 vs R2).
- Knobs and CCs record on every target track, not only the selected one (R7).
- Warn earlier about the 64 shared records: the AUTOMATION page could say "52 OF 64 USED", and the chip could blink
  once when they fill. Open question.

![Smaller signs (drawing)](img/rec-extras.svg)
*Drawing. R1: a knob written while recording: a red dot and a red gauge on its card. R2: without it, as today, the turn looks like any other. R3: EDIT
held while recording erases under the playhead.*

### 8.5 Undo

- **One undo per pass per track**, as today, but for every track the pass recorded into. Take the copy when a track
  becomes a target (REC on, the selection moving with FOLLOW, a pin), and drop the copies of tracks nothing went into
  when REC goes off. The undo ring has 6 copies (`UNDO_N`), so a 6-track pass would push out older ones: say so in the
  box ("UNDO T1 T3 T5 RECORDING" would be better as one entry: see 12.3).
- Later: **undo the last loop while still recording** (MPC style): SAVE held while recording takes back only the last
  pass and keeps recording. Open question.

### 8.6 TAKE and FREE TAKE

- Keep both: TAKE is "record after the fact", and it is the safe way to jam. It stays SHIFT + SAVE.
- One name in the UI: **TAKE** for both; the picker's header says TAKE when stopped too (fixing R11). Or keep FREE TAKE
  only for the stopped one, but never for the playing one (the undo label and "FREE TAKE T1" message today).
- While recording, the refusal says "REC IS ON: IT'S RECORDED" instead of "DISARM REC FOR A TAKE".

### 8.7 One sign system

| State | LED | Header | HOME lane | MIXER | NOTES |
|---|---|---|---|---|---|
| off | dark | play/stop icon | number | nothing | white cursor |
| READY (stopped) | REC **blinks** | chip **outlined** "REC 3" | **outlined** disc | **outlined** disc | (step entry) chip "STEP 3", **red cursor** |
| COUNT-IN | PLAY green on beats, REC blinks | play icon in the accent, chip outlined | outlined disc | outlined disc | the count-in names the tracks |
| RECORDING | REC **steady** | play icon, chip **filled** "REC 3" | **filled** disc | **filled** disc | white cursor, playhead |

The MIXER's squares become the same discs as HOME's lanes.

---

## 9. The models side by side

| | A Follow (+ pins) | B Exclusive | C Marks + punch | D Record view | E Named modes |
|---|---|---|---|---|---|
| Fixes R1 (accidental multi-arm) | yes | yes | yes | yes | no (needs A/B/C) |
| Fixes R2/R3 (which, one meaning) | with the chip | with the chip | with the chip | yes (the view) + chip | with the chip |
| Fixes R5/R6 (page rule, prep while stopped) | with T2 | with T2 | yes (READY) | yes | yes |
| F1 jam (presses from stop) | 2 (REC, PLAY) or 1 (REC+PLAY) | same | same | 3 (REC, PLAY, back) | 1 (REC+PLAY) |
| F5 multi-channel | pins | REC held + ALGO | arm list | the view | via A/B/C |
| New concepts | pins | "REC moved" | arm marks, punch | a view | two modes |
| Code risk (ISR untouched?) | low (UI only) | lowest | medium (punch timing) | high (a new page) | low |
| Effort (rough) | 3-5 days | 1-2 days | 5-8 days | 8-12 days | 2-3 days |

---

## 10. Recommendation

### 10.1 What and why

**Model A (FOLLOW, with pins), with T2 (REC never starts the transport), the sign system of 8.7, the count-in naming,
KNOBS ON/OFF, and erase with EDIT held.**

Why:
- It removes the owner's three complaints at their root rather than patching them. There is nothing to forget armed
  (R1), and the chip says where recording goes (R2). Filled and outlined mean one thing everywhere (R3). REC behaves the
  same on every page (R5).
- It follows the pattern of most hardware grooveboxes (the current track records), so people coming from Elektron,
  Circuit or Push will find their way.
- It keeps multi-channel recording (the reason for 1.4.1) as a deliberate setting, which is where a rare studio feature
  belongs.
- The ISR doesn't change: `song.rec` keeps meaning "these tracks record when playing", and only the UI decides what is
  in it. Tests of `seq.c` recording stay as they are.
- It is cheap enough to do in steps: the signs first (they help today's model too), then the behaviour.

Model B is the fallback if the owner prefers the arm to stay put when changing tracks; its signs are identical, so
phase 1 serves both.

### 10.2 The prototype (real renders)

The sign part was prototyped in the firmware (patches/02-proto-rec-chip-and-step-cursor.patch) on *today's*
behaviour. In the prototype the header keeps the play/stop icon and shows a REC chip after the BPM, listing the
armed tracks: filled while playing or counting in, outlined when stopped, "STEP" on NOTES when stopped. The title
gives way when there isn't room for both. The count-in names the tracks, and the roll's cursor turns red in step entry.

![Prototype: the header (real render, before | after)](img/proto-header.png)
*Real render, left today, right the prototype. (1) Playing, T1 armed: "REC 1" filled, the play icon stays. (2)
Stopped, T1 armed: "REC 1" outlined, the stop icon stays (today both look alike). (3) T1 T3 T5 armed: "REC 1 3 5". (4)
T1 and T5 armed, T3 selected: the chip names them (today: an outlined ring).*

![Prototype: step entry, live, count-in, mixer (real render, before | after)](img/proto-step.png)
*Real render, left today, right the prototype. (1) NOTES, stopped, armed: "STEP 1" and a red cursor where the keys
write. (2) NOTES, recording live: the message over the header as today; after it, "REC 1" filled. (3) The count-in with
three tracks: "T1 T3 T5 RECORD AFTER 1", and the play icon in the accent stays (the prototype fills the chip while
counting in; 8.7 proposes it outlined, as "not recording yet"). (4) The MIXER: "REC 2 4" in the header beside MIXER (its
squares are not changed in the prototype).*

### 10.3 The flows and states with the recommendation

![The five flows proposed (drawing)](img/flows-proposed.svg)
*Drawing. F1..F5 with the recommendation, the improvements in green.*

![The recommendation as states (drawing)](img/states-proposed.svg)
*Drawing. OFF, READY, COUNT-IN, RECORDING, PLAYING, and the presses between them.*

### 10.4 Button map (recommended)

| Control | Stopped | Playing |
|---|---|---|
| REC | READY on / off (on NOTES: step entry) | recording on / off (the music goes on) |
| PLAY | play; READY: count-in, then record | stop (REC stays on: READY) |
| REC held + PLAY | record from the top now (count-in if set) | (restart, as GLO + PLAY) |
| ALGORITHM | select; FOLLOW: the target moves | the same, while recording |
| EDIT | on NOTES, READY: clear the cursor step | held while recording: erase under the playhead |
| SHIFT + REC | REC layer: CLEAR (held), CLICK, COUNT-IN, CLICK LEVEL, KNOBS; pins on C4..A4; FEEL on knob 4 | the same |
| SHIFT + SAVE | FREE TAKE | TAKE (refused while recording) |
| SAVE held | undo (a pass is one per track) | the same |

---

## 11. Open questions for the owner

1. **Follow or stay?** When you change tracks while recording, should the recording follow you (model A) or stay on
   the track you armed (model B)? This is the main fork; everything else works with either.
2. **REC starting PLAY.** Are you happy that REC from stop no longer starts the transport (T2), with REC held + PLAY
   as the one-gesture start? Or keep one-press start as a setting (T3)?
3. **Pins.** Is a row of pins in the REC layer (keys C4..A4) the right place for multi-channel recording, or should the
   pins live in GLO > SYSTEM next to ROUT, where the channels are set?
4. **Knobs.** KNOBS: REC / OFF in the REC layer: default REC (as today) or OFF?
5. **Erase.** EDIT held while recording to erase under the playhead: wanted? On every track, or drum lanes only (held
   lane key + EDIT erases one lane)?
6. **Replace.** Is a REPLACE mode worth a row, or is erase enough?
7. **Count-in.** Keep the full-screen count-in, or make it small so the page stays visible?
8. **Undo.** One undo entry for a multi-track pass (needs a change in the undo ring), or one per track as now? And undo
   of the last loop while still recording?
9. **Names.** TAKE for both takes, or keep FREE TAKE for the stopped one? "READY" or "ARMED" on the screen?
10. **MIDI step entry.** Should MIDI IN notes write steps in step entry like the keys (R12)?
11. **The REC LED.** Is blinking for READY acceptable on the hardware (LEDS INV already breathes for armed)?

---

## 12. Implementation sketch

### 12.1 Phase 1: one sign system (helps today's model too)

| What | Where | Notes |
|---|---|---|
| The header keeps the transport icon; the REC chip with track numbers (filled / outlined / STEP); the title gives way | `ui_blocks.c` `draw_head_blocks` | prototyped (patch 02); add the chip to the header's `sig` hash |
| The same in MENU / ABOUT's header | `ui_draw.c` `draw_rec_mark` | today the ring; ABOUT's cut hint (17.1.2) gets room |
| MIXER: discs instead of squares | `ui_graph.c` `mix_strip` | the 12 px REC icon doesn't exist: draw the disc, or add the icon |
| The count-in names the tracks | `ui_draw.c` `draw_countin` | prototyped |
| The red step cursor | `ui_graph.c` (the roll's cursor frame) | prototyped; the drum grid's cursor the same? |
| The knob card's red dot and gauge while writing | `ui_blocks.c` (the knob card) | when `rec_on(TSEL)` and `motion_param(id)` |
| REC LED: steady when recording, blinking when ready | `ui_input.c` LED block (`led_put` with `nb`) | LEDS INV: check with #134 |

Effort: 1-2 days with goldens. Tests: `tests/ui_golden.txt` (the header changes on every armed scene), the screen
library, `ui_test.c` LED test "(2.7, #134) LEDS INV: REC armed breathes".

### 12.2 Phase 2: behaviour (model A + T2)

| What | Where |
|---|---|
| A REC switch (`rec_sw`) and pins (`rec_pin`, a bit mask) next to `song.rec`; `rec_target()` recomputes `song.rec` = switch ? (pins ? pins : 1 << sel) : 0 | `ui_input.c` (`rec_tap`), `ui.c` (`track_select` calls `rec_target`) |
| `rec_tap`: toggle the switch; never `transport_req = 1`; messages "READY" / "STEP" not needed (the chip says it) | `ui_input.c` `rec_tap` |
| `roll_on()` stays as the step-entry test (READY on NOTES) | `ui_input.c` |
| REC during the count-in: cancel it | `ui_input.c` `rec_tap` (`transport_req = 2` while `seq_counting()`) |
| The REC layer: pins on C4..A4, KNOBS on a knob or key row | `ui_layer.c` (`rec_key`, `rec_set`, its drawing at `LAYER_REC`) |
| Knobs and CCs record on every target track | `motion.c` `motion_capture`: `t != TSEL` becomes "t not a target" |
| Undo: a copy per target track, dropped if unchanged | `ui_input.c` `rec_pass_undo`, called from `rec_target` |
| The SHIFT map's cells | `ui_layer.c` `shift_map` (and the planned SHIFT map overhaul) |
| SMK-37: the same REC (its buttons map through `panel_btn_of`) | `smk_ui.c` check only |
| The web editor reads `song.rec` per track: unchanged meaning | `editor.c` (ED state), `web/editor.html` |

`seq.c` is unchanged: `rec_on(t)` still reads `song.rec` and `song.playing`, and the count-in still starts when
`song.rec` is set and the transport starts from stop.

Effort: 2-4 days. Tests to update in `tests/ui_test.c`:
- `test_rec` (lines ~611-646): "REC on TRACKS: arms the selected track, PLAY starts" (no start under T2), "REC on HOME
  records without changing the screen" (`transport_req == 1u` becomes 0), the two (1.4.1) checks (multi-arm becomes pins).
- `test_step_rec` (#133, ~4070-4154): mostly unchanged (it already arms from stop on NOTES); "the DRUM grid unchanged:
  ... REC from stop starts PLAY" changes.
- "REC in every layer: arms the track and starts PLAY" (~3949).
- The REC layer tests (~6391-6578): "(U2) REC arms / disarms on its press (HOME starts PLAY, STEP: step recording)",
  "REC held + PLAY: armed, no layer", plus new checks for pins and KNOBS.
- The count-in from the UI (~7272): add "REC cancels the count-in".
- "REC plus a sound knob records motion through the UI" (~2232) and `tests/motion_test.c`: add a pinned non-selected
  track recording a CC.
- New: FOLLOW moves `song.rec` with `track_select` while on; pins override; REC off clears `song.rec`; one undo per
  touched track.

### 12.3 Phase 3: extras (each on its own)

| What | Where | Effort |
|---|---|---|
| Erase with EDIT held while recording: clear each step as the playhead enters it (main loop, watching `seq_idx`; or a flag the ISR reads in `seq_tick`) | `ui_input.c`, `seq.c` (if in the ISR) | 1-2 days |
| One undo entry for a multi-track pass | `ui.c` undo ring (`undo_take`, `undo_step`) | 2-3 days |
| A smaller count-in | `ui_draw.c` | 1 day |
| MIDI step entry | `midi_control.c` into `seq_entry` | 1 day |
| REPLACE mode | `seq.c` `rec_note` (clear a step the first time a pass records into it) | 1-2 days |
| TAKE names (R11) | `ui_take.c` | hours |

### 12.4 Risks

- Golden renders: every armed scene changes (28 of 427 states changed in the prototype).
- A blinking REC LED might fight with LEDS INV's breathing (#134).
- Pins forgotten from an earlier session: the chip shows them; pins could be cleared at power-on (open question).
- The undo ring (6 copies) can be flushed by a 6-track pass.

---

## Appendix: how the pictures were made

- `patches/01-render-recording-states.patch` adds 14 scenes to `tests/ui_render.c` (`rec_home_ready`,
  `rec_home_multi`, `rec_home_multi_other`, `rec_home_multi_ready`, `rec_mixer_ready`, `rec_roll_step`,
  `rec_roll_step_msg`, `rec_roll_live`, `rec_grid_live`, `rec_take_no`, `rec_undo`, `rec_roll_step_home`,
  `rec_countin_multi`, `rec_motion_card`). The other renders are the library's own (`head_play_rec`, `head_rec_other`,
  `countin`, `countin_2bars`, `take_box`, `take_partial`, `free_take`, `free_take_turned`, `hint_free_take`,
  `motion_rec`, `motion_card`, `layer_rec`, `layer_rec_set`, `shift_home`, `mixer`, `six_home`, `six_mixer`,
  `about_rec`).
- `patches/02-proto-rec-chip-and-step-cursor.patch` is the prototype (firmware only: `ui_blocks.c`, `ui_draw.c`,
  `ui_graph.c`). Apply both, then run `python3 tools/screens/library.py`.
- `tools/sheets.sh` makes the PNG sheets from two copies of `build/screens/ppm` (`build/design/current` without the
  prototype, `build/design/proto-signs` with it); `tools/sheet.py` is a grid version of tools/screens/compare.py.
- `tools/mock.py` draws the model screens, `tools/flows.py` the flows and states (plain SVG, no dependencies).
- The renders need `build/gen` (`tools/build.py`'s `generate()`); `ui_fonts.h`, `ui_icons.h` and `ui_keycaps.h` need
  PIL, which was not installed, so they were copied from an earlier build.
