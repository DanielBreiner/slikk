# Skiff on the FM-1: control by context matrix (as-is)

## Scope and sources
- **Code:** firmware/src at commit 392c1df, Skiff 2.7.2, default FM-1 build.
- **Main dispatcher:** `ui_input()`, ui_input.c:2177-2678. File references below are relative to firmware/src/.
- **Physical controls** (panel.c:12-13):
  - 14 buttons: FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT-, OCT+.
  - 7 endless encoders: SELECT, ALGORITHM, PRESETS, K1, K2, K3, K4.
  - 27 keys: 16 white, 11 black, F3-G5.
  - The analogue MASTER pot.
- **No encoder has a push switch** in the code: there is no press event for any encoder. The brief's "encoder press" column is therefore empty throughout.

### Gesture definitions
- **Tap:** press and release before HOLD (MENU › CONTROL › HOLD, 0.3-0.6 s; `btn_hold`, ui_input.c:2009-2024).
- **When a tap acts:**
  - Page buttons (ENV, LFO, SEL, EDIT, GLO, ARP, FX, SEQ, SAVE) act on **release** (ui_input.c:2553-2563).
  - REC, PLAY and OCT-/+ act on **press**. On dialogs, action pages, NAME, SET layers, MIDI LEARN and FREE TAKE, OCT acts on release (`oct_taps`, ui_input.c:1806-1822).
- **Hold:** pressed past HOLD.
- **SHIFT+X:** HOME held, then X (ui_input.c:2236-2275, 2503-2545, 2612-2619).
- **Held + Y:** this control is the held modifier and Y is pressed or turned with it.
- **Generic behaviours not repeated in every cell:**
  - Screen off: the first control only wakes the screen, except PLAY, which still stops (ui_input.c:2214-2217).
  - HARDWARE CALIBRATION captures every control.
  - A locked layer is closed by any button except PLAY, REC, OCT-, OCT+ and HOME; that button then does its normal job (ui_layer.c:183-198).

---

## Table A: base gestures (no overlay open, on an ordinary parameter page)

| Control | Tap | Hold (alone) | SHIFT + it | It held + another control (it is the modifier) | Notes |
|---|---|---|---|---|---|
| FX | FX family; again: next FX page, wraps (ui.c:1273-1298) | FX HOLD layer map (5.1) | lock = FX LATCH; again: unlatch (ui_layer.c:205-225) | + white keys: effects; + black: mutes; + K1-4: macros; + HOME: latch; + OCT+: keep macros | |
| SEL | SEL family / next | SEL SET layer | lock SEL layer | + keys: ROOT; + K1-4: ROOT SCALE CHORD VOICING; + OCT-: put back; + HOME: lock | DRUM / DRUM-X: tap says "NO SCALE ON DRUM" (ui.c:1264-1276) |
| ENV | ENV family / next (on release) | same as tap (no layer; DESIGN.md:52-65) | – (no SHIFT+ENV handler in ui_input.c:2236-2275) | – | FM6, DRUM, DRUM-X: "NO ENV ON <eng>" |
| LFO | LFO family / next (on release) | MOMENTARY: knob turns temporary while held (ui_input.c:82-130) | – | + K1-4: momentary values; + OCT+: KEEP (ui_input.c:2219-2223) | let go: "BACK" (ui_input.c:2208) |
| EDIT | EDIT family / next | EDIT SET layer | NOTES/FEEL: DELETE selection; SONG: clear entry, no dialog; elsewhere: lock EDIT layer (ui_input.c:2258-2275) | + white keys: engine; + F5: INIT dialog; + black 1-8 (drum): lane mute; + K1-3: ENG / No. / FAV; + OCT+ (drum): ALL LANES ON; + OCT-: put back; + HOME: lock | |
| GLO | GLO pages: last used, then MIXER › DELAY › REVERB › CHORUS › GLOBAL › MIXER (ui.c:1300-1316) | GLO SET layer | lock GLO layer | + SELECT: tempo; + PLAY: RESTART; + white: SOLO / ALL / FILL / TAP; + black: mutes; + K1-4: four track LEVELs; + ALGORITHM: track; + OCT-: put back mix and BPM; + HOME: lock | |
| HOME | HOME; on HOME: tracks ↔ scope (ui_input.c:2493-2501) | 250 ms: SHIFT map. Past HOLD, then release: MENU (ui_input.c:2224-2234, 2371-2384) | n/a (HOME is SHIFT) | HOME is the SHIFT modifier; see "SHIFT + it" for each control | HINTS OFF: no map; past HOLD it says "LET GO: MENU" (ui_input.c:2385-2386) |
| SAVE | SAVE family (USER the first time) / next | UNDO, opening the undo window (ui_input.c:2424-2427) | playing: TAKE; stopped: FREE TAKE (ui_take.c:492-590) | PERFORM (KEYS SCENE) + white key: store scene | in any held layer: no undo, no page (ui_input.c:2313-2314) |
| ARP | ARP family / next | PERFORM layer | lock PERFORM | + SELECT: LAUNCH; + PRESETS: KEYS; + ALGORITHM: track; + white keys: entries or scenes; + black: staged mutes; + K1-4: throws; + OCT+: keep; + OCT-: cancel staged; + HOME: lock | LED flashes the ARP beat (ui_input.c:208-215) |
| SEQ | SEQ family / next | SEQ TOOLS layer | lock SEQ TOOLS | + white keys: tools; + black 1-8 (drum): lane; + K1-4: LENGTH DIV SWING GATE (EUCLID: HITS STEPS ROTATE); + OCT-: put back; + OCT+/- in EUCLID: apply / cancel; + HOME: lock | |
| PLAY | start / stop. Stopped with SONG ONCE: from the top. Counting in: stop (ui_input.c:558-571) | – (acts on press) | SONG: FROM HERE (`song_from`); elsewhere plain PLAY (ui_input.c:2509-2515) | – | |
| REC | press: selected track armed → disarm ALL; else arm selected (adds). Stopped on NOTES roll: no transport ("KEYS WRITE STEPS"). Stopped elsewhere: transport starts (ui_input.c:535-554) | – (acts on press; REC is never a hold-layer, ui_layer.c:105-106) | REC SET layer, locked (ui_input.c:2269-2275) | – | in a locked REC layer: closes it, no arming (ui_input.c:2257, 2516-2518) |
| OCT- | octave -1, clamped -3 (on press) | – | NOTES/FEEL: COPY (ui_input.c:2534-2543); elsewhere octave | + OCT+: see "OCT- + OCT+" | |
| OCT+ | octave +1, clamped +3 | – | NOTES/FEEL: PASTE; elsewhere octave | + OCT-: see "OCT- + OCT+" | |
| OCT- + OCT+ | both pressed: octave 0 (ui_input.c:2547-2548) | 2 s: UPDATE MODE countdown. 5 s: UPDATE MODE (main.c:333-360). At power-on: HARDWARE CALIBRATION (main.c:269-272). | – | – | letting go in 2-5 s: "UPDATE CANCELLED" |
| SELECT (turn) | previous / next page in family, no wrap. BPM LOCK OFF: tempo. HOME with BPM LOCK ON: "BPM LOCKED / GLO + SELECT: TEMPO" (ui_input.c:2622-2639) | n/a | – | – | sheets: windows first (ui_input.c:1990-2004) |
| PRESETS (turn) | sound, previous / next (`presets_turn`, ui_input.c:1945-1984); page exceptions in Table C | n/a | NOTES/FEEL: RANGE, which stretches the selection (`sel_shift`, ui_input.c:1896-1910); elsewhere as a plain turn | – | |
| ALGORITHM (turn) | track -1 / +1, one per event, no wrap (ui_input.c:2620-2621) | n/a | – | – | |
| K1-K4 (turn) | page parameter (screens.md §4); HOME: engine macros | n/a | – | – | turns ignored 250 ms after a layer closes (ui_layer.c:305-310) |
| White keys | play the selected track | hold: notes sustain | – | NOTES: held during step entry + K = lock; grid: held + K = lock (ui_input.c:1346-1372) | |
| Black keys | play the selected track | – | – | – | |
| MASTER pot | output volume (master.c) | – | – | – | analogue; no other meaning |

---

## Table B: system overlays (they override everything below them)

Overlay order, highest first (ui_draw.c:1477-1561):
1. UPDATE countdown
2. MENU
3. count-in
4. dialog
5. NAME
6. layer or SHIFT map
7. page

FREE TAKE is a picker that takes over the K-row and OCT.

| Control | MENU (6) | Dialog (8) | NAME (7) | FREE TAKE picker (9.3) | Count-in (9.4) |
|---|---|---|---|---|---|
| FX SEL ENV LFO EDIT GLO ARP SEQ | nothing (ui_input.c:2390-2397) | nothing | nothing | nothing (ui_input.c:2408-2423) | as default |
| HOME | tap or hold: close MENU (ui_input.c:2362-2370) | nothing; hold disabled (ui_input.c:2224) | nothing | nothing | as default |
| SAVE | nothing | nothing (no undo: ui_input.c:2235) | nothing | SHIFT+SAVE: keep | as default |
| PLAY | start / stop | start / stop (ui_input.c:2387-2389) | only stops a running transport | LISTEN / STOP | stop |
| REC | nothing | nothing | nothing | nothing | as default |
| OCT- | value down; ABOUT: back to tabs | cancel | cancel | put back ("FREE TAKE: BACK") | as default |
| OCT+ | value up; action row: do it (CALIBRATION, RESET SETTINGS, ABOUT, MIDI LEARN, LEARN CLEAR) | do it | write | keep ("FREE TAKE KEPT") | as default |
| SELECT | tab, wraps (ui_menu.c:526-533) | nothing | nothing | nothing | as default |
| PRESETS | row, wraps; ABOUT: scroll | nothing | nothing | nothing | as default |
| ALGORITHM | tab, wraps | nothing | nothing | nothing | as default |
| K1 | value | nothing | cursor | GUESS BPM | as default |
| K2 | value | nothing | character | BARS | as default |
| K3 | value | nothing | nothing | FROM NOTE | as default |
| K4 | value | nothing | nothing | TEMPO SET / KEEP | as default |
| White keys | play notes (ui_input.c:2360) | play notes | type letter groups | nothing | play / record |
| Black keys | play notes | play notes | cursor left / SPACE / cursor right / DELETE / ABC-123 | nothing | play / record |

---

## Table C: page and state contexts that override the default

| Control | HOME (2) | Action pages: USER PROJECT PATTERNS SLICES AUTOMATION SONG | SEQ › NOTES, roll | SEQ › NOTES, drum grid | FEEL / PATTERN | Sheets: FM6 OPERATOR / ALL OPS, DRUM-X SOUND | Undo window (about 2.7 s after an undo) | MIDI LEARN on | LFO held (MOMENTARY) | Step held (lock) |
|---|---|---|---|---|---|---|---|---|---|---|
| EDIT tap | EDIT family | EDIT family | REC armed: "STEP CLEARED", cursor +1; step held: clear its locks (ui_input.c:2091-2108) | same as roll | EDIT family | next EDIT page | – | – | – | clear the held steps' locks |
| HOME tap | toggle tracks / scope | HOME | HOME | HOME | HOME | HOME | HOME | HOME | HOME | HOME |
| PLAY | as default | SONG: SHIFT+PLAY = FROM HERE | default | default | default | default | default | default | default | default |
| REC | arm (transport starts) | arm (transport starts) | stopped: arm for step entry, no transport ("KEYS WRITE STEPS"); playing: arm for live recording ("KEYS RECORD LIVE") | "KEYS RECORD LANES" | arm | arm | arm | arm | arm | arm |
| OCT- | octave | drop the pick; with none picked, HOME. SONG: `song_back`. AUTOMATION: drop DELETE (ui_input.c:2565-2581) | octave; SHIFT: COPY | octave; SHIFT: COPY | octave; SHIFT on FEEL: COPY | octave | undo further back (ui_input.c:2544-2546) | clear the picked CC (`ml_oct`) | octave | octave |
| OCT+ | octave | do the picked action (`act_do`, ui_input.c:1683-1802; AUTOMATION `ev_oct`; SONG `song_act_name`) | octave; SHIFT: PASTE | octave; SHIFT: PASTE | octave; SHIFT on FEEL: PASTE | octave | redo | done ("LEARN DONE") | KEEP ("KEPT") | octave |
| SELECT | BPM LOCKED message (or tempo) | page | page | page | page | window, then page | page | page | page | page |
| PRESETS | sound | K1's job: USER slot, PROJECT slot, PATTERNS pattern, SLICES slice, AUTOMATION row, SONG entry | step cursor; in step entry with a chord held: chord LENGTH 1..128 (ui_input.c:1300-1307) | step cursor | FEEL: step cursor. PATTERN: DIR. | OPERATOR: OP1-6. DRUM-X: lane. | sound | sound | sound | sound |
| ALGORITHM | track | track | track | track | track | track | track | track | track | track |
| K1-K4 | engine macros (`home_param`, ui.c:2338-2343), captured as automation | pick, or set, the action column (screens.md §4.7, 4.9.5, 4.9.6, 4.5.9) | PITCH START LENGTH VELOCITY of the selection | LANE, HIT, ACC, VELOCITY | FEEL: CHANCE RATCHET NUDGE TYPE. PATTERN: LENGTH DIV SWING GATE. | window's four parameters | as page | the page's own edit, plus pick for learning | momentary (`mom_turn`) | lock of the last sound page's four parameters (`lock_turn`) |
| White keys | play | SLICES: pick slice (ui_input.c:2593-2595) | not armed: pick or unpick that note in the selection; otherwise "[REC] WRITE STEPS". Armed stopped: write at the cursor (`seq_entry`). Armed playing: record live (ui_input.c:2598-2620) | toggle the lane's hit on steps 1-16 of the grid page; with ACC held: accent (`grid_keys`, ui_input.c:1311-1344) | play | DRUM-X SOUND: pick lane | play | play | play | hold = the step held |
| Black keys | play | SLICES: pick slice | as white (notes) | 1-8: lane; 9 (C#5): ACC, held; 10 (D#5): grid page down; 11 (F#5): grid page up | play | DRUM-X SOUND: pick lane | play | play | play | – |

Further page-specific overrides of PRESETS:
- GLO › DELAY and FX › DELAY: MODE.
- INSERT: MIX.
- LANE MIX: a key struck picks the lane.
- SAMPLES: a key picks the sample.

Sources: ui_input.c:1945-1984; ui.c:614-622.

---

## Table D: inside the layers (layer button held, or locked)

Common rules (ui_input.c:2310-2345):
- PRESETS is swallowed except in PERFORM.
- ALGORITHM works only in PERFORM and GLO.
- SELECT is the tempo in GLO, LAUNCH in PERFORM, nothing elsewhere.
- SAVE gives no undo and no page.
- HOME locks the layer.
- A second layer's button: "ONE LAYER AT A TIME" (ui_layer.c:138-155).

| Control | FX HOLD | FX LATCH (locked FX) | GLO SET | SEL SET | EDIT SET | SEQ TOOLS | EUCLID (SEQ F4) | REC SET (SHIFT+REC) | PERFORM (ARP) |
|---|---|---|---|---|---|---|---|---|---|
| White keys | effects while held: F3-E5 = REPEAT 1/8, 1/16, 1/32, REVERSE, LPF, HPF, TAPE STOP, FREEZE, OCT UP, OCT DN, GATE, DUB, FLANGE, VINYL | the same effects, toggled on / off | F3-D4: SOLO T1-6 (held); E4: ALL; F4: FILL (held); G4: TAP | any key: ROOT | F3-E5: engine 1-14; F5: INIT dialog | F3-E5: tools (screens.md §5.5) | – | F3 (held): CLEAR; G3: CLICK; A3: COUNT-IN; B3: CLICK LEVEL | A-P: entry, or scene; SAVE held + key: store scene |
| Black keys | F#3-F#4: MUTE T1-6 (tap toggles, hold cuts) | MUTE | MUTE T1-6 | ROOT | 1-8 (drum): lane mute | 1-8 (drum): lane | – | – | staged mutes |
| K1 / K2 / K3 / K4 | FILTER / CRUSH / THROW / DEPTH or SHIMR | same | LEVEL of 4 tracks shown | ROOT / SCALE / CHORD / VOICING | ENG / No. / FAV / – | LENGTH / DIV / SWING / GATE | HITS / STEPS / ROTATE / – | CLICK / COUNT-IN / CLICK LVL / FEEL | throws: CUT / VERB / DLY / DRV |
| OCT- | octave (not a SET layer) | ALL OFF | UNDONE: MIX | UNDONE: SCALE | undo of the loads; lane mutes back | UNDONE: SEQUENCE | EUCLID CANCELLED | UNDONE: REC | CANCELLED / NOTHING STAGED |
| OCT+ | KEPT (macros) | – | – | – | drum: ALL LANES ON | – | EUCLID APPLIED | – | keep throws |
| SELECT | – | – | tempo | – | – | – | – | – | LAUNCH LOOP / BAR / BEAT / NOW |
| PRESETS | – | – | – | – | – | – | – | – | KEYS SCENE / TRACK |
| ALGORITHM | – | – | track | – | – | – | – | – | track |
| PLAY | play / stop | play / stop | RESTART (stopped: play) | play / stop | play / stop | play / stop | play / stop | play / stop | play / stop |
| REC | arm / disarm | arm / disarm | arm / disarm | arm / disarm | arm / disarm | arm / disarm | arm / disarm | closes the layer | arm / disarm |
| HOME | lock (latch) | tap: HOME + unlatch | lock | lock | lock | lock | lock | tap: HOME + close | lock |
| SAVE | – | closes latch, then SAVE | – | – | – | – | – | – | scene store modifier |
| Own button | release: close | press: unlatch; hold: peek | release: close | release: close | release: close | release: close | release: close | REC: close | release: close |

---

## Summary: distinct meanings per control

### Counting rule
- A *meaning* is a distinct effect on the instrument or the screen.
- Not counted:
  - "nothing";
  - waking the screen;
  - teaching in CALIBRATION;
  - the generic "closes a locked layer, then acts";
  - messages that only refuse.
- Variants of the same effect are folded together. For example, "octave +1" on any page counts once, and "a page's parameter" counts once per knob. The page-by-page labels are catalogued in screens.md.
- "Semantic groups" folds cancel, back and put-back into one, and do, keep, write and confirm into one.

| Control | Distinct meanings | Semantic groups | List of meanings |
|---|---|---|---|
| FX | 4 | 3 | family / next page; FX HOLD layer; FX LATCH on / off; peek a latch |
| SEL | 4 | 3 | family / next; SEL SET layer; lock; peek / unlock |
| ENV | 1 | 1 | family / next |
| LFO | 2 | 2 | family / next; MOMENTARY |
| EDIT | 8 | 5 | family / next; EDIT SET layer; lock; peek / unlock; STEP CLEARED (NOTES, armed); clear held step's locks; SHIFT: DELETE selection; SHIFT on SONG: clear entry |
| GLO | 4 | 3 | GLO pages round; GLO SET layer; lock; peek / unlock |
| HOME | 6 | 5 | go HOME; toggle tracks / scope; SHIFT (map plus modifier); open MENU (hold then release); close MENU; lock the held layer |
| SAVE | 5 | 5 | family / next; UNDO; TAKE (SHIFT, playing); FREE TAKE open / keep (SHIFT, stopped); scene store modifier (PERFORM) |
| ARP | 4 | 3 | family / next; PERFORM layer; lock; peek / unlock |
| SEQ | 4 | 3 | family / next; SEQ TOOLS layer; lock; peek / unlock |
| PLAY | 3 | 3 | start / stop; FROM HERE (SHIFT, SONG); RESTART (GLO held) |
| REC | 5 | 3 | arm and start transport; arm for step entry (NOTES, stopped); disarm all; REC SET layer (SHIFT); close REC layer |
| OCT- | 14 | 6 | octave -1; MENU value down; ABOUT back; dialog cancel; NAME cancel; action-page drop / HOME (SONG back); undo further; SHIFT: COPY; SET-layer put back (5 kinds counted once); FX LATCH all off; EUCLID cancel; PERFORM cancel staged; FREE TAKE back; MIDI LEARN clear CC |
| OCT+ | 15 | 6 | octave +1; MENU value up; MENU action (5 rows counted once); dialog confirm; NAME write; action-page do; redo; SHIFT: PASTE; MOMENTARY keep; FX macros keep; PERFORM keep throws; EUCLID apply; EDIT (drum): ALL LANES ON; FREE TAKE keep; MIDI LEARN done |
| OCT- + OCT+ | 4 | 3 | octave 0; UPDATE countdown; UPDATE MODE; at power-on: CALIBRATION |
| SELECT | 5 | 4 | page; tempo (BPM LOCK OFF or GLO held); sheet window; MENU tab; PERFORM LAUNCH |
| PRESETS | 14 | 7 | sound; step cursor; chord LENGTH (step entry); RANGE (SHIFT); action-page K1 job (5 pages counted once); DIR; MODE; MIX; FM6 operator; DRUM-X lane; slice; MENU row; ABOUT scroll; PERFORM KEYS |
| ALGORITHM | 2 | 2 | track; MENU tab |
| K1 | 15 | 6 | page parameter; HOME macro 1; step lock; momentary; FX FILTER; GLO T(top) LEVEL; SEL ROOT; EDIT ENG; SEQ LENGTH; EUCLID HITS; REC CLICK; PERFORM CUT; MENU value; NAME cursor; FREE TAKE GUESS BPM |
| K2 | 15 | 6 | page parameter; HOME macro 2; step lock; momentary; CRUSH; LEVEL; SCALE; No.; DIV; STEPS; COUNT-IN; VERB; MENU value; NAME character; BARS |
| K3 | 14 | 6 | page parameter; HOME macro 3; step lock; momentary; THROW; LEVEL; CHORD; FAV; SWING; ROTATE; CLICK LVL; DLY; MENU value; FROM NOTE |
| K4 | 12 | 6 | page parameter; HOME macro 4; step lock; momentary; DEPTH or SHIMR; LEVEL; VOICING; GATE; REC FEEL; DRV; MENU value; TEMPO SET / KEEP; (EDIT, EUCLID, NAME: none) |
| White keys | 19 | 8 | play; pick notes in the selection (NOTES); step entry; live record; grid hits; grid accents (ACC held); step held for locks; slice pick; lane pick (DRUM-X SOUND, LANE MIX); sample pick; NAME letters; FX effects (held); FX LATCH toggles; GLO SOLO / ALL / FILL / TAP; SEL ROOT; EDIT engine / INIT; SEQ tools; REC settings / CLEAR; PERFORM entries / scenes |
| Black keys | 13 | 6 | play; NOTES as white; slice / lane pick (SLICES, DRUM-X SOUND, LANE MIX); grid lane; grid ACC; grid page down; grid page up; NAME edit keys (5 counted once); FX / GLO mute (tap) and cut (hold); EDIT lane mute; SEQ lane pick; PERFORM staged mute; SEL ROOT |
| MASTER | 1 | 1 | volume |
| **Total** | **193** | **106** | Over 25 rows: 14 buttons, the OCT- + OCT+ pair, 7 encoders, white keys, black keys and MASTER. K1-K4 each count "page parameter" once; the per-page knob labels number in the hundreds and are in screens.md. |

### Observations from the counts (factual)
- **Controls with one meaning:** ENV and MASTER.
- **Most meanings:** white keys (19), OCT+ (15), OCT- (14), PRESETS (14), and the knobs (12-15 contexts each, before counting per-page labels).
- **HOME** is the only button whose *hold* has two time-separated meanings: SHIFT map at 250 ms, MENU past HOLD on release.
- **Same family button, different hold meaning:** ENV hold = tap; LFO hold = MOMENTARY; SAVE hold = UNDO; FX, SEL, EDIT, GLO, ARP and SEQ hold = a layer; REC has no hold.
- **Where OCT acts:**
  - On release (via `oct_taps`) in MENU, dialogs, action pages, NAME, SET layers, MIDI LEARN and FREE TAKE.
  - On press everywhere else (ui_input.c:2287, 2528-2551).
