# The position in the header ("1.2") and a visible beat

Design document, first version (2026-12-05). Topic from [to-rethink.md](../../to-rethink.md) ("The position in the
header") and the UI review's P5, "the beat has no mark" ([ui-review-2026-12.md](../../ui-review-2026-12.md)).
Status: **V11 implemented** (2026-12-05, commit e7bcd88; section 7b). Defaults taken for the open questions: the pips
fill up, the flash is ACCENT on every beat's pip and on all four on the downbeat, no strip while stopped (as the
song strip), SONG's "BAR 1 OF 8" kept (shortened to "1 OF 8" when tight). The prototype is kept as a patch here.

**Picture labels.** Every picture is one of three kinds:
- **Real render, firmware today**: the screen library's renderer (`tools/screens/library.py`) on the code as it is.
- **Real render, prototype**: the same renderer with [prototype.patch](prototype.patch) applied. These are the real
  fonts, colours and pixels of the 240x240 screen, drawn by the real `draw_head_blocks()`.
- **Drawing**: made by hand (SVG). It explains an idea. It is not a screen.

All renders have **BPM LOCK off**, so a knob icon follows "BPM" on HOME. The device's default is LOCK on, so on a
device the knob is usually absent and the header has about 18 px more room.

---

## 1. Summary

Today's "1.2" mixes two different things. It looks like the song's bar and beat, but it counts **the selected track's
own steps** (16 steps a bar, 4 a beat). On a 1/8 track, a 12-step track, a triplet track or a chain, it does not agree
with the click, the count-in, the BAR/BEAT launch or the song. Nothing on the screen marks the beat.

This document proposes to split the two things:
- **The beat** belongs to the **clock** (the click's beat, the same for every track). Show it as **four beat pips**.
  The first pip is bigger (the bar's "one"). On the first 16th of every bar, all four pips flash in the accent colour.
- **The place in the loop** belongs to the **selected track** (or to the **song** while a song plays). Show it as
  **"3 OF 4"** (bar 3 of a 4-bar loop), counted in real bars, a chain counted on. Show it only when the loop is
  longer than one bar.

Recommendation: **V3b, "pips + 3 OF 4"** (section 6). Seven looks were prototyped and rendered (section 4).

---

## 2. Today

### 2.1 The header and its width

The header is 240 x 24 px. From the left (`ui_blocks.c`, `draw_head_blocks`):

| x (px) | What | Notes |
|---|---|---|
| 4..20 | Transport icon | Stop, play, song disc. Accent while counting in. The REC ring in its place when a track is armed (filled: the selected track, outlined: another). |
| 22..~40 | Position "1.2" (`HB_POS_X`) | M font. MID grey when stopped ("1.1"), TEXT when playing. |
| 52.. (`HB_BPM_X`) | BPM "124", then "BPM" (or "USB" / "TRS" for an external clock, "WAIT" in red) | The accent while it is being turned. |
| after BPM | Knob icon | Only on HOME with BPM LOCK off (SELECT turns the tempo). |
| right, up to 214 | Title (page, HOME: project name), project box, OCT, the pattern mark ("C · 06 · 2x"), SONG's "BAR 1 OF 8" | Marks shorten or drop when there is no room (`head_mark_short`). The title itself is never shortened. |
| 214..236 | Battery | |
| rows 21..23 | Song strip (HOME and SONG while a song plays) | Progress of the song, a notch at each entry's end. |

A message, a refusal or a layer's title takes the place of the position and everything after it.

### 2.2 What "1.2" means in the code

- `draw_head_blocks()` formats `seq_at(TSEL) / 16 + 1` "." `seq_at(TSEL) % 16 / 4 + 1`.
- `seq_at()` (`seq.c`) is the selected track's playing step in its pass (for REV, PING, RAND: the count of steps
  played in the pass, so it still counts up).
- It counts **steps**, not time: a step is 1/16 only on a 1/16 track. DIV changes it.
- In a chain, `seq_at()` is the step **in the part playing**. NOTES counts a chain on ("NOTES 69", `step_off()` in
  `ui.c`), the header does not.
- Stopped: "1.1" in MID ("PLAY starts at the top").
- Counting in: "1.1" in MID, the play icon in the accent. The count-in screen shows the beats in big cells.
- The header is redrawn only when its signature (`sig`, compared with `ui.head_sig`) changes. The position's text is
  part of the signature, so today the header is redrawn once per beat of the selected track.
- The clock has its own beat: `click_beat_now()` (`seq.c`, 0..3, -1 when stopped), from `clk_step` (the 1/16 of the
  bar, internal or external clock) or from the count-in. The click, the count-in and the ARP LED use it. Its comment
  still mentions "the header's metronome", which no longer exists. `launch_steps` counts 1/16 steps since PLAY (BAR
  and BEAT launches use it, and Song Position Pointer sets it).

### 2.3 Every header variant today

![Header variants today](now-headers.png)

*Real render, firmware today (header rows only, 2x). 1: HOME playing. 2: stopped, "1.1" in MID. 3, 4: count-in, the
icon in the accent, "1.1" frozen. 5, 6: REC ring filled / outlined. 7, 8: the library's "downbeat" and "beat 2"
states. They are pixel-identical, because the scenes move the clock (`clk_step`) but the header reads the track's step
(the review's note on 16.2.13 = 16.2.14). 9: BPM being turned. 10: BPM LOCK on, no knob. 11: external clock waiting.
12: SONG page playing, "BAR 1 OF 8" in the track's colour. 13: HOME with a song playing, the strip on the bottom
rows. 14: the SONG timeline, the strip in segments. 15: NOTES, "NOTES 7" is the cursor's step, a second number in the
header. 16: OCT +2. 17: a message hides the position. 18: a page, stopped.*

![Whole screens today](now-screens.png)

*Real render, firmware today. HOME playing, the count-in screen, the SONG page, the SONG timeline. Note how many
"where am I" marks there are: the header's "1.2", the HOME lanes' playheads, the count-in cells, "BAR 1 OF 8", the
song strip, the timeline's playhead, the footer's "BARS 3-4".*

### 2.4 The problems

![What 1.2 counts](drawing-what-it-counts.svg)

*Drawing. Five tracks over four bars of the clock, and what today's header would show with each one selected. Only
the plain 16-step 1/16 track agrees with the click.*

![Today's header in states where it misleads](now-problems.png)

*Real render, firmware today (the prototype's harness at look 0, which is today's code). Labels give the clock's
real bar.beat and what the header shows.*

1. **It reads like song time but it is track steps.** A 1/8 track shows "1.3" at the clock's bar 2 beat 2. A 16T
   track's "bar" is 2/3 of a bar. A 12-step track starts "1.1" again on the clock's beat 4.
2. **A chain is counted per part.** At step 71 of an A-B chain (64 + 64 steps) the header says "1.2"; NOTES says 71.
3. **No "of how many".** "3.2" in a 64-step loop does not say that bar 4 is the last one. When recording a 4-bar
   loop this is the most useful fact.
4. **The beat has no mark** (review P5). The only beat feedback on the screen is a digit changing in small type.
   The ARP LED blinks on the beat when an ARP plays; PLAY's LED blinks on the count-in's beats only.
5. **The downbeat is not marked at all.** Launches on BAR wait for the clock's bar, which is not the track's "x.1".
6. **Song position is in three places**, each on some pages only: "BAR 1 OF 8" (SONG page, playing), the strip (HOME
   and SONG), the timeline's playhead and "BARS 37-52" in the footer.
7. **Count-in**: the header freezes at "1.1"; only the count-in screen counts.
8. **Width (a bug today)**: with LOCK off and a 12-letter project name, the project box is drawn over the knob icon
   (last frame of the picture above). The title is never shortened.

---

## 3. What a player needs from the header

The header is the one place visible on every page. It should answer, at a glance, the questions that do not depend
on the page.

| Moment | The player's question | Which clock answers it | Where it is today |
|---|---|---|---|
| Jamming, launching patterns on BAR or BEAT | "When is the next ONE?" | The clock (launch_steps, clk_step) | Nowhere on screen |
| Playing along, finding the groove after a break | "Is this the downbeat?" | The clock | The click only (if on) |
| Count-in | "How many beats until recording?" | The count-in | Count-in screen (not on top of a layer) |
| Recording a loop | "Which bar of my loop is this? Is it the last?" | The selected track's loop | HOME lane playhead (16 cells only); header "x.y" without the total |
| Editing steps while it plays | "Where is the playhead?" | The selected track | The page's own grid (NOTES, FEEL) - the header is not needed |
| Arranging a song | "Which bar of the song?" | The song | SONG page only ("BAR 1 OF 8"), the strip |
| Synced to other gear | "Is my ONE their ONE? Is the clock running?" | The clock (external pulses, SPP) | "USB"/"TRS" after the BPM, "WAIT" in red |

Two kinds of answers come out of this table:
- **The beat and the downbeat** always come from **the clock**. They are the same for every track and every page.
  They match what the ears hear (the click) and what the hands use (BAR/BEAT launch, count-in).
- **The place** comes from **the selected track's loop**, or from **the song** while a song plays. It should say
  "of how many", in real bars, a chain counted on, as NOTES already counts.

**Flows** (what the header shows, step by step, in the recommended design):
1. *Record a 4-bar loop.* Arm, PLAY. Count-in: the pips fill in the accent, one per beat (with the count-in screen's
   cells). Recording starts: all four pips flash, the count reads "1 OF 4". Each bar: the flash on the one, the
   count goes 2, 3, "4 OF 4" says the next ONE is the loop's start. Stop: pips dim, "1 OF 4" in MID.
2. *Jam with BAR launches.* A pattern is staged for the next bar. The pips fill up 1-2-3-4; the launch comes in on
   the flash. No number is needed for 1-bar loops, so none is shown.
3. *Arrange.* SONG ON, PLAY: the count is the song's, "5 OF 32", on every page (not only SONG), with HOME's strip
   under it. The pips still give the beat.
4. *External clock.* "124 USB". The pips follow the incoming clock (clk_step); a Song Position Pointer moves the
   count. Waiting for pulses: stopped look, "WAIT USB" in red, as today.

---

## 4. The designs

Seven looks were prototyped in `draw_head_blocks()` (switch `hv` in [prototype.patch](prototype.patch)) and rendered
in the same 30+ states. Each look has a **beat strip**: frames of one bar, each beat's first 16th (when a flash
shows) and its second 16th (after the flash), like an animation. And a **states sheet**: count-in, REC, long
patterns, chains, divisions, song, external clock, a message, NOTES, OCT, and the widest HOME header.

The flash lasts **the first 16th of the beat** (the clock's `clk_step % 4 == 0`; while counting in, the first
quarter of the count-in beat, as PLAY's LED does). That is 121 ms at 124 BPM, 75 ms at 200 BPM, 250 ms at 60 BPM,
always several UI frames (a frame is at least 15 ms).

### V1. PIPS: the beat only, no number

Four pips replace "1.2". They follow the **clock**. The first pip is wider and taller: the bar's one. Pips fill up
to the beat (white); the rest are dim. On a beat's first 16th its pip is in the accent; on the downbeat all four are.
Stopped: all dim. Counting in: they fill in the accent.

![V1 beats](v1-pips-beats.png)

*Real render, prototype V1. One bar, frame by frame.*

![V1 states](v1-pips-states.png)

*Real render, prototype V1. Note "SONG PAGE": "BAR 1 OF 8" is dropped, because the pips push the BPM 11 px right
and the mark no longer fits.*

- Pros: reads at a glance, even from a distance; the same in every state; the downbeat is obvious; matches the
  click, the count-in and BAR launches; no wrong numbers on 1/8, 16T, odd lengths, chains.
- Cons: no place in the loop at all ("bar 3 of 4" is lost); costs 11 px of width (SONG's mark drops).
- Readability: very high for the beat, nothing for the place.
- Cost: small. About 30 lines. Redraw: twice per beat (beat change, flash end), 8 per bar, instead of 4 today.
- Risk: low. The flash is small (about 34 x 12 px).

### V2. LOOP: "3/4" and a loop line under the header

The number becomes the selected track's **bar of its loop / bars in the loop**, in real bars (`DIV_48`, 192 a bar),
a chain counted on. A 2 px line along the header's bottom shows the loop's progress in the track's colour, a gap at
each bar. While a song plays, the number and the line are the song's (the existing strip). The downbeat (clock)
turns the transport icon to the accent for one 16th.

![V2 beats](v2-loop-beats.png)

*Real render, prototype V2.*

![V2 states](v2-loop-states.png)

*Real render, prototype V2.*

- Pros: answers "which bar of how many" everywhere; the line shows loop length and progress even for odd lengths;
  honest for 1/8 ("2/2") and chains ("5/8").
- Cons: "1/1" on every 1-bar loop is noise; "1/8" looks like the DIV value 1/8 (Skiff uses "1/8", "1/16" as DIV
  names); the track-colour line looks like REC's red on T1; the icon flash is weak (16 px, and not shown while REC
  is on, the icon being REC's); the line moves every step, so the header redraws up to 16 times per bar.
- Readability: good for place, poor for beat.
- Cost: medium. About 50 lines. Redraw: per pixel of the line, up to every 16th.
- Risk: the line fights the song strip for the same rows; colour meaning.

### V3. PIPS + COUNT: the beat from the clock, "3/4" from the loop

V1's pips, then V2's count, **only when the loop or the song is longer than one bar**. 1-bar loops show pips only.

![V3 beats](v3-pips-count-beats.png)

*Real render, prototype V3.*

![V3 states](v3-pips-count-states.png)

*Real render, prototype V3. In "LONG NAME BOX OCT KNOB" the project name is cut to "MI…" (the prototype shortens the
title with an ellipsis when it does not fit; that also fixes today's overlap).*

- Pros: both answers, each from the right clock; no number when there is nothing to say; the SONG page's "BAR 1 OF
  8" becomes redundant (the count says it on every page).
- Cons: wide: the BPM moves +11 px (pips only) to +42 px ("3/4"); "1/8" still looks like a DIV.
- Cost: medium. About 60 lines (pips + count + title fit). Redraw: 8 per bar plus once per bar for the count.
- Risk: width on HOME with LOCK off and a long name.

### V3b. PIPS + "3 OF 4" (the recommendation)

V3 with the count written **"3 OF 4"** ("3" in M, " OF 4" in S, MID), the words the count-in ("BAR 1 OF 2") and
the SONG page ("BAR 1 OF 8") already use. No confusion with DIV names.

![V3b beats](v3b-pips-of-beats.png)

*Real render, prototype V3b.*

![V3b states](v3b-pips-of-states.png)

*Real render, prototype V3b.*

![V3b whole screens](v3-screens.png)

*Real render, prototype V3b. HOME recording bar 3 of a 4-bar loop; the count-in screen with the header's pips
filling in the accent; the SONG page ("1 OF 8" replaces "BAR 1 OF 8"); the SONG timeline ("21 OF 56", the song);
NOTES (a 1-bar loop: pips only); HOME on an A-B chain ("5 OF 8").*

![Today vs V3b](v3-vs-today-screens.png)

*Real render: firmware today (left of each pair) and prototype V3b (right). HOME recording a 4-bar loop; the SONG
page playing.*

- Pros: as V3, plus a count that reads as words, consistent with the rest of the UI.
- Cons: about +17 px over V3 when the count shows (the BPM at +59 px with "3 OF 4"). With LOCK off and a long
  name, the title is cut short.
- Cost and risks: as V3.

### V4. PULSE: no number, the transport icon beats

The position is removed. On each beat's first 16th the transport icon turns to the accent; on the downbeat it is
drawn inverted in a box (in REC's red when recording, in the accent when counting in). The BPM moves left to x 24.

![V4 beats](v4-pulse-beats.png)

*Real render, prototype V4.*

![V4 states](v4-pulse-states.png)

*Real render, prototype V4.*

- Pros: frees 30 px; the simplest; the box on the one is strong; nothing that can be wrong.
- Cons: between flashes nothing says which beat it is (beat 2 and beat 4 look the same); no place, no song bar
  (the SONG page keeps "BAR 1 OF 8"); the icon also carries play/stop/REC, so its flash competes with its meaning.
- Cost: smallest. About 15 lines.
- Risk: a white box flashing at the screen's corner may feel nervous at high BPM.

### V5. GLOBAL BAR.BEAT + a rule flash

Keep a "bar.beat" number but make it the **clock's**: bars since PLAY (`launch_steps`), the same for every track.
On the downbeat the header's bottom 2 px light up across the whole width for one 16th.

![V5 beats](v5-global-rule-beats.png)

*Real render, prototype V5.*

![V5 states](v5-global-rule-states.png)

*Real render, prototype V5.*

- Pros: the smallest change in look; the number now matches the click; the full-width rule is a clear downbeat
  without covering anything.
- Cons: bars since PLAY grow without end ("37.2") and say nothing about the loop; the number still looks like a
  version number; no "of how many"; the rule uses the strip's rows (song strip conflict); the count-in still
  shows a frozen "1.1".
- Cost: small. About 20 lines.

### V6. WHOLE-HEADER FLASH (shown to be rejected)

Today's number, and the whole header's background in the accent for the downbeat's first 16th.

![V6 beats](v6-whole-flash-beats.png)

*Real render, prototype V6 (beats only).*

- Pros: impossible to miss.
- Cons: a 240 x 24 px block flashing about once every 2 s is loud and tiring, and it hides REC's red, a refusal's
  red rule and the BPM's own accent; every colour on the header needs a second "on accent" version (the render shows
  the grey "BPM" and the knob going muddy). Rejected; shown so the owner can see why.

### One state across all looks

![The downbeat in each look](compare-downbeat.png)

*Real render, prototype: the downbeat's first 16th, V0 (today) to V7 (= V3b).*

![A chain in each look](compare-chain.png)

*Real render, prototype: HOME on an A-B chain, step 71 of 128 (bar 5 of 8), clock beat 3.*

![The count-in in each look](compare-countin.png)

*Real render, prototype: count-in, beat 2 of 4.*

---

## 5. Comparison

| | Today | V1 pips | V2 loop | V3 pips+count | V3b pips+OF | V4 pulse | V5 global+rule | V6 whole flash |
|---|---|---|---|---|---|---|---|---|
| Beat at a glance | poor | **very good** | poor | **very good** | **very good** | fair (only on the beat) | poor | poor |
| Downbeat | none | **yes** (4 pips) | weak (icon) | **yes** | **yes** | **yes** (box) | yes (rule) | yes (loud) |
| Matches the click / BAR launch | no | **yes** | beat yes | **yes** | **yes** | **yes** | **yes** | no |
| Place in loop, "of how many" | no | no | **yes** | **yes** | **yes** | no | no | no |
| 1/8, 16T, odd lengths, chains right | no | **yes** | **yes** | **yes** | **yes** | **yes** | yes (no loop) | no |
| Song bar on every page | no | no | **yes** | **yes** | **yes** | no | no | no |
| Count-in counts in the header | no | **yes** | no | **yes** | **yes** | yes | no | no |
| BPM moves (px) | 0 | +11 | 0 (more for "21/56") | +11 / +42 with count | +11 / +59 with count | -30 | 0 | 0 |
| Header redraws per bar (1/16 loop) | 4 | 8 | up to 16 | 8-9 | 8-9 | 8 | 8 | 8 |
| Code | - | ~30 lines | ~50 | ~60 | ~60 | ~15 | ~20 | ~10 |
| Flicker risk | - | low | low | low | low | medium | low | **high** |

One header redraw is a 240 x 24 canvas, 11.5 KB to the LCD. Going from 4 to about 9 per bar is about 4-5 redraws a
second at 124 BPM, small next to a card or a lane being redrawn. The flash can start up to one UI frame (15-30 ms)
after the audio's beat: fine for the eye, not tight enough to play to (the click and LEDs stay the timing reference).

---

## 6. Recommendation: V3b, "pips + 3 OF 4"

**Meaning**
- **Beat pips = the clock.** `click_beat_now()`: the click's beat, internal or external clock, the count-in's beat
  while counting in. Never the selected track's step.
- **Count = the place.** While a song plays (`lists.song` and playing): the song's bar of the song's bars (as
  `song_at()`, `/192`). Else: the selected track's loop bar of loop bars, in real bars (steps x `DIV_48`, 192 a bar),
  a chain counted on through its parts (as NOTES: `step_off()` / `chain_off()`). Shown only when there is more than
  one bar to count. Bars are rounded up (12 steps: 1 bar, no count; 20 steps: "2 OF 2" on the last 4 steps).

**Look**
- Four pips from x 23: the first 7 x 12 px, the others 5 x 8 px, 3 px apart (34 px in all).
- Playing: pips up to the beat in TEXT, the rest in DIM. Stopped (and WAIT): all DIM. Counting in: filling in
  ACCENT.
- The flash: on each beat's first 16th that beat's pip in ACCENT; on the downbeat's first 16th all four in ACCENT.
- The count after the pips: "3" in M (TEXT playing, MID stopped), " OF 4" in S, MID.
- The BPM's pen follows the drawn width, not a fixed `HB_BPM_X`.
- The title on the right is shortened with an ellipsis when it does not fit (also fixes today's overlap).
- SONG page: drop "BAR n OF N" from `head_mark()` (the count says it on every page).

**Why**
- It fixes the meaning: no number ever disagrees with the click, a launch or the song.
- It gives the owner's flashing downbeat, in a small area, with a mark that also stays readable between flashes.
- The pips are the familiar groovebox idiom; the count uses words the UI already uses.
- It shows nothing extra when nothing needs saying (1-bar loops: pips only).
- The count-in and the header finally agree.

**Not chosen**: V1 loses the place in long loops (the owner's recording topic needs it). V2's beat is too weak and
its numbers collide with DIV names. V4 cannot tell beat 2 from beat 4 between flashes. V5 keeps an unbounded
number. V6 is too loud.

---

## 7. Open questions for the owner

1. **Fill-up or single pip?** The prototype fills pips up to the beat (shows how far to the next ONE). A single
   moving pip is calmer. Which one?
2. **Flash colour.** ACCENT (blue in SKIFF) is "the one active thing" (review P1). THEME, or REC's red while
   recording, are other choices.
3. **Flash on every beat, or only the downbeat?** The prototype flashes the beat's own pip on beats 2-4 and all four
   on the one.
4. **Count format.** "3 OF 4" (consistent words, wider) or "3/4" (compact, but reads like DIV's "1/8")? Or
   "BAR 3/4"?
5. **The count while stopped.** "1 OF 4" in MID (where PLAY starts) as prototyped, or nothing?
6. **Width.** With LOCK off on HOME, a long project name is cut ("MIDNIGH…", "MI…" with a count). Accept, or drop the
   word "BPM" when the count shows, or move the project name off the header?
7. **SONG page's "BAR 1 OF 8".** Remove it (the count says it), or keep it and show no count on SONG?
8. **The count-in screen counts down (4 3 2 1), the pips fill up (1 2 3 4).** Make the cells count up too?
9. **REC.** Pips in REC's red while recording? The prototype keeps them white; the REC ring says it.
10. **LEDs.** PLAY's green LED blinks on the count-in's beats but is steady while playing. Should it also blink on
    the downbeat (no screen cost, exact timing)? Not part of this screen design, but it answers the same need.
11. **NOTES / FEEL's "NOTES 7"** (the cursor's step) stays as the page title. With pips instead of "1.2", the header
    has only one number left on those pages, which also helps the review's "reads as a track number" note.

---

## 7b. The owner's idea: the count as a segmented line (V8, V9, V10)

The owner's note on V3 and V3b: "3/4" reads like a time signature, and both counts are wide. Idea: draw the count as
a dashed line, like the SONG timeline. A 4-bar loop is a line of 4 segments; on bar 3, three are filled.

Three ways to place it were prototyped (looks 8, 9, 10 in [prototype.patch](prototype.patch)), with the same states as
the other looks. The line uses the song timeline's colours: filled in THEME, empty in LINE, a 1 px gap at each bar.
While a song plays, the segments are the song's entries, with the strip's notches. If a bar gets less than 3 px, the
gaps are dropped and the line is a plain progress bar. Bars are rounded up, as for the count.

![The line next to V3b](line-overview.png)

*Real render, prototype. Rows: V3b, V8, V9, V10. Columns: the downbeat of a 1-bar loop, bar 3 of a 4-bar loop
(recording), bar 5 of an 8-bar chain, HOME's widest header.*

- **V8, pips + line.** V3b with the line in place of "3 OF 4" (28 x 4 px). It is about 20 px narrower than "3 OF 4"
  and does not grow with the numbers. It still pushes the BPM about 34 px when the loop is longer than a bar.
- **V9, the line alone.** No pips. A 40 x 6 px line; the bar playing fills beat by beat, and its new part flashes in
  the accent. A 1-bar loop is one segment filling in four steps. Width is fixed and never changes. But the beat is
  weak: in a 4-bar loop a beat is about 2 px of fill, and the downbeat's flash is a thin sliver.
- **V10, the line under the pips.** The pips get shorter (10 and 6 px tall) and a 2 px line runs under them, the
  pips' width (34 px). **No width beyond the pips**, in every state: the BPM sits where V1's does.

![V10 beats](v10-pips-over-line-beats.png)

*Real render, prototype V10.*

![V10 states](v10-pips-over-line-states.png)

*Real render, prototype V10.*

![V8 states](v8-pips-line-states.png)

*Real render, prototype V8.*

![V9 beats](v9-line-only-beats.png)

*Real render, prototype V9.*

**What the line does better than the number**
- Width: fixed and small; with V10 none at all. The long project name keeps more letters.
- Nothing reads like a time signature or a DIV.
- It looks like the song timeline and the song strip: one language for "where in the loop" and "where in the song".
- "How much is left" reads as a shape at a glance, without reading digits; "the last bar" is the full line.
- Redraws: the line changes once per bar, as the number does (8-9 header redraws per bar, as V3b).

**What it does worse**
- The exact bar is lost when there are many bars. Up to 8 the segments can be counted; 16 bars in 34 px are 2 px
  each, so the line turns into a plain progress bar. "Bar 11 of 16" cannot be read, only "about two thirds".
- A song is long (the timeline's example has 56 bars): its line shows entries and progress, not the bar. The SONG
  page's "BAR 1 OF 8" would have to stay where the number matters.
- V10's line is 2 px tall: it needs checking on the device's screen, at arm's length.
- Count-in: the line has nothing to say (V10 and V8 show the pips filling, as V3b).

**How it fits the rest of this document.** It is V2's idea (the loop as a line, a gap at each bar) made small and put
next to the beat, instead of along the whole header's bottom, where it fought the song strip. It keeps V3's split:
the pips are the clock, the line is the loop.

### V11. The line full width, on the song strip's rows (the owner's follow-up)

The owner asked: why not draw the loop's line across the whole header, as the song strip does? V11 does that: V1's
pips, and the selected track's loop as a 240 x 3 px line on the header's bottom rows (the strip's rows, colours and
1 px gaps), filled bar by bar. While a song plays, the song strip is drawn there instead, as today. A 1-bar loop
draws no line.

![V11 whole screens](v11-screens.png)

*Real render, prototype. V10 and V11 recording bar 3 of a 4-bar loop; V11 on an 8-bar chain; V11 on NOTES (a 1-bar
loop: no line).*

![V11 states](v11-full-line-states.png)

*Real render, prototype V11.*

This is V2's line again. Why V2 was not picked, and whether it still holds:
- *It fought the song strip for the same rows.* Now one rule settles it: a song playing shows the song, else the
  loop. One strip, one meaning: "where am I in what is playing".
- *It moved every 16th (up to 16 redraws a bar).* Now it fills a whole bar at a time: once per bar.
- *The track's colour looked like REC's red.* Now it is in THEME, as the song strip.
- *Its beat was weak.* The pips now give the beat.

**Better than V10**
- The exact bar can be read: 240 px give 60 px a bar for 4 bars and 15 px for 16 bars; even 64 bars keep their gaps.
- 3 px tall instead of 2, and the strip is a shape the user already knows from songs.
- No width at all beyond the pips; the pips keep their full size.
- The song strip is no longer special to HOME and SONG: the same strip on every page.

**Worse**
- A bright line under the header on every page while a long loop plays: more weight than a small mark. It can read as
  a divider.
- The line follows the selected track: selecting a 1-bar track makes it vanish, a 4-bar one brings it back.
- Loop and song look nearly the same (bar gaps or entry notches); only "is a song playing" tells them apart.
- The empty part is in LINE, very dark on BG: the loop's end is seen as the header's right edge, not as a drawn mark.

**Suggested pick: V11** (pips + the full-width line). It keeps everything V10 gives and fixes V10's main weakness,
the unreadable bar in long loops. V10 stays the fallback if the full-width line feels too heavy on the device.

---

## 8. Implementation sketch (V3b)

**Files and functions**
- `firmware/src/ui_blocks.c`
  - `draw_head_blocks()`: drop `pos[]` and its formatting; draw `head_pips()` and `head_count()` at `HB_POS_X`;
    the BPM's pen from the width drawn (`HB_BPM_X` as the minimum). Signature: add the clock's beat, the flash flag,
    the count's bar and bars; remove the position text.
  - New `head_pips(x, beat, hit)` and `head_count(x, ...)` (the prototype's `hv_pips`, `hv_count`).
  - Title fit: shorten the right-hand title with an ellipsis to the room left (the prototype's loop; better as a
    shared `fit_ellipsis()` in `gfx.c`).
  - `head_mark()`: GR_SONG no longer writes "BAR n OF N".
  - The header's comment block (top of the file): rewrite the position part.
- `firmware/src/seq.c`
  - `click_beat_now()` is already there (same translation unit). Add `beat_hit()`: `clk_step % 4 == 0` while
    playing, `cin_pos < click_beat_len() / 4` while counting in. Update the stale comments: `seq_at()` "(the header's
    bar.beat)", `click_beat_now()` "(the header's metronome, ui_draw.c)".
- `firmware/src/bank.c` (next to `chain_off()`): `loop_at48(k, *pos, *len)`: the track's loop in 48ths, a chain
  counted on.
- `firmware/src/ui_draw.c`: nothing new; the count-in already redraws the header (`ui.head_sig = ~0u`).

**Effort**: about one day: half a day code (60-80 lines), half a day tests, the library and the golden.

**Tests to update**
- `tests/ui_test.c`, "BLOCKS header: bar.beat left (1.1 in MID stopped, the track's step playing)" (around line
  8986): rewrite as pip checks: stopped all DIM; playing on beat k, k+1 pips TEXT; `clk_step % 4 == 0`: ACCENT; a
  64-step loop shows the count, a 16-step loop none; a chain counted on.
- New checks: the header's signature changes on the beat and at the flash's end, and not on other 16ths (redraw
  budget); count-in pips; the title never overlaps the knob (the box-over-knob case).
- `tests/ui_render.c`: `S_HEAD_DOWNBEAT` (`clk_step = 1`) and `S_HEAD_BEAT_2` (`clk_step = 5`) now differ (fixes the
  review's 16.2.13 = 16.2.14); set one to `clk_step = 0` to show the flash. Add scenes for a 4-bar loop, a chain,
  the count-in's header, the widest HOME header. Add their numbers to `tools/screens/numbers.tsv` (16.2.16 on).
- `tests/ui_golden.txt`: every playing screen's header changes; rewrite with `UI_GOLDEN_UPDATE=1` after review.
- `tests/click_test.c` checks `click_beat_now()` moving in each click's block: unchanged, and now it is what the
  header shows.
- Library: republish the screen library.

**Risks**
- Flash timing reads `clk_step` from the audio side (volatile); a frame can miss a short flash at very high BPM
  (300 BPM: 50 ms, 3 frames). Acceptable; or hold the flash for a fixed minimum of 2 frames.
- Width: verify with the lint (text overlaps) on every page with the longest titles.

---

## 9. Files in this folder and how to reproduce

| File | What |
|---|---|
| [README.md](README.md) | This document |
| [prototype.patch](prototype.patch) | The prototype: `hv` looks 0..7 in `ui_blocks.c`, the `DESIGN_DIR` states in `tests/ui_render.c` (`design_out()`) |
| [render.py](render.py) | Builds `tests/ui_render.c` and renders every look and state to `build/design/v<n>/ppm/` |
| [make_sheets.py](make_sheets.py) | Builds every PNG here from `build/screens/ppm` and `build/design` |
| [sheet.py](sheet.py) | Lays renders side by side with labels (a 5x7 font; PIL is not installed) |
| `now-*.png` | Today |
| `v1-*`..`v11-*`, `v3b-*`, `compare-*`, `line-overview.png`, `v3-*screens.png` | The looks (look 7 in the patch is V3b; 8, 9, 10, 11 the segmented line) |
| [drawing-what-it-counts.svg](drawing-what-it-counts.svg) | The drawing in 2.4 |

```
python3 tools/screens/library.py                      # today's renders: build/screens/ppm
git apply research/07-firmware/design/header-position/prototype.patch
python3 research/07-firmware/design/header-position/render.py
python3 research/07-firmware/design/header-position/make_sheets.py
git apply -R research/07-firmware/design/header-position/prototype.patch
```

`build/gen` needs the generated headers (`tools/build.py`'s `generate()`); the font, icon and keycap generators need
PIL. For this document they were copied from the main checkout's `build/gen`.

The prototype's states (`design_out()` in the patch): `stop`; `f0` `f1` `f4` `f5` `f8` `f9` `f12` `f13` (the 16ths
of a bar: each beat's first and second); `b2`; `bar2_b1`; `countin_b1` `countin_b2` `countin_b4`; `rec_b1`
`rec_b3` `rec_long` `rec_other`; `long_64`; `div_8`; `trip_16t`; `odd_12`; `chain`; `song_home` `song_page`
`song_page_b1` `song_tl`; `ext_usb`; `bpm_turn`; `msg`; `notes_page`; `oct_knob`; `worst`. In each, the selected
track's step and the clock (`clk_step`, `launch_steps`) are set to agree, as they would on the device.
