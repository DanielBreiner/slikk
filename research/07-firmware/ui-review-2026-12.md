# UI review of the screen library (2026-12-04)

Five reviewers each went through part of the screen library (tools/screens, 105 screens, 406 states) before the
relayout. Numbers are the library's (section.screen.state). Font height and the themes were left out, because the
relayout handles them. Some states may have moved since; the numbers are kept in tools/screens/numbers.tsv.

## Bugs (code, not taste)

| # | What | Where | States |
|---|---|---|---|
| B1 | The project badge's "changed" dot shows whenever the project is RAM-only. `if (id >> 8)` is true for bit 9 too; it should test `id & 0x100`. | ui_blocks.c, the project box | 16.5.3, 16.2.15 |
| B2 | A selected card with a gauge has a notch: the empty gauge track is drawn in BG across the white (HI-CON cyan) fill. Inverted header cells on the layers get the same notch. | ui_blocks.c, the knob card | 3.2.3, 4.1.4, 4.3.3, 5.2.3, 7.3.4, 9.2.3, 12.3.2, 12.4.3 ... |
| B3 | Refusals still on the note channel: `eng_refused()` ("PHYS: T1-T4 ONLY") and `page_none` ("NO CHORD ON DRUM") use `ui_say`, not `ui_no`. The CHORD page says "NO CHORDS ON KITS" for the same case. | ui.c | 12.4.6, 1.1.18 |
| B4 | DRUM-X SOUND's header names the previous lane ("SOUND SD" while CB is shown): `lane_follow` runs during the sheet draw, after the header took its title. | ui_dx.c:85 | 6.32.1 |
| B5 | SELECT TEMPO is drawn as the page's own job (bright) on every SHIFT map: `m[1]` is kind 1 whenever BPM LOCK is off. | ui_layer.c shift_map | 2.1.2, 4.x.2, 7.x.2 ... |
| B6 | Dialogs leave the page's footer hints visible, and the hints contradict the dialog ("OCT+: PLAY" under a CLEAR dialog). | ui_draw.c dialogs | 14.8.1, 14.9.1, 14.10.1, 14.12.1–14.14.1 |
| B7 | A track that is both recording and muted loses its M on the mixer: a strip shows one state only. | ui_graph.c mix_strip | 11.1.3 |
| B8 | GLIDE at 0 and VOICE TALK at 0 read "1.0 ms" although the graph says NO GLIDE. | params | 6.36.1, 6.5.1 |
| B9 | The FM6 operator chip "4 14x" overlaps (the lint finds it too). | ui_fm6.c | 6.29.1, 6.29.3 |

Library problems (the renders, not the firmware):
- 8.4.4 "project named" shows no names; the project-list cache (500 ms) is stale in the renderer.
- 15.1.6 and 16.2.12 fake their messages with `ui_message`; the firmware refuses with `ui_no`.
- 10.1.x: the piano roll is rendered before `pr_follow` settles, so notes off the C4 window are flattened to the edges.
- 16.2.5 = 16.2.11 (BPM LOCK on) and 16.2.13 = 16.2.14 (downbeat vs beat 2) are pixel-identical: either the scene
  doesn't set its state, or the state has no mark (see P5).

## Patterns (what to settle once, for every screen)

**P1. White means too many things in SKIFF.** ACCENT and THEME are both white, so the cursor, the knob just turned,
the playhead, accents, the range, the picked entry and the INSERT frame all look alike. HI-CON shows the split it
needs (cyan cursor). A SKIFF accent colour, used only for "the one active thing", would fix most of the SEQ findings.
(10.1.4, 10.1.9, 10.3.3, 10.5.24, 16.2.10)

**P2. One quantity, one format.** Units, signs, leading zeros and scales differ per engine and page:
- CUTOFF is kHz/Hz on ANALOG, TRIO and NOISE, but a bare 127 on SAMPLE and SLICE.
- PITCH is "0 st" in some places and "0.0 st" in others.
- Units are lowercase on cards but uppercase in the FM6 and DRUM-X sheets and SLICES.
- PAN is "-31 %" on the card and "L31" on the strip of the same screen.
- Frequencies are written ".95 Hz" and "2.2k Hz".
- SWING has two scales.

One formatter per quantity would fix all of these.

**P3. Bipolar values are drawn as one-sided gauges.** 0 shows as a half-full bar and -100 as a stub; enums get gauges
too. Draw bipolar values from a centre tick, always show the sign, and give enums no gauge. (3.3.3, 3.3.4, 4.2.3,
5.1.1, 6.7.1, 6.12.4, 11.1.3)

**P4. A value changes size as you turn it.** "KICK" is large and "SNARE" small; "1.00" large and "14.00" small. The
card span helpers (one face per knob over its whole range) are still in ui_draw.c and could do this for every card.
(6.31.x, 6.29.x, 2.1.1, 4.5.x, 7.3.x)

**P5. Missing state marks.**
- BPM LOCK, the armed track (when it isn't the selected one), learn mode and the beat have no mark.
- The SONG lock and END marks are 4 px corners.
- Clock wait ("124 USB" in red) reads as a unit.

(16.2.9, 16.2.11, 1.1.20, 1.1.24, 10.5.15)

**P6. Dim means four things.** It means inactive on CHORD and FOLLOW, fixed on MOD, and nothing on INSERT, DUCK,
SLICER and ARP when they are OFF. On VOICE 2, ALLOC and DETUNE don't dim, although their graph says they do nothing.
The rule to adopt: dim = has no effect right now. (4.3.1, 4.5.1, 9.1.1, 3.3.1, 6.37.x)

**P7. Names.** There is no glossary:
- "ENV 2" is a second envelope, but "LFO 2", "ARP 2" and "VOICE 2" are second pages.
- The send is called REVERB, DELAY or SEND.
- These pairs mix full words and abbreviations: DIST/DRIVE, FDBK/FEEDBACK, FLANG/FLANGER, CUT/CUTOFF, ANALOG/ANLG, DRUM-X/DRMX.
- One thing has two names: SET/SOURCE (the same sample list), KICK/BD, TAKE/FREE TAKE, ALGO/ALGORITHM.
- Page titles follow no rule (OSC, FLT, TONE, KIT, OPS).

(2.2.x, 4.6.1 vs 7.1.1, 6.x, 12.4.1)

**P8. Shared FX on different knobs.** Delay TIME is K2 on FX › DELAY and K1 on GLO › DELAY (reverb the same), and
FX › DELAY/REVERB edit global values with nothing saying so. (4.6.1, 7.1.1, 4.7.1, 7.2.1)

**P9. Key hints.**
- "OCT-: BACK" means exit, discard and undo-more on three screens.
- OCT- is CANCEL or HOME on the SAVE pages.
- The footer advertises keys that are dimmed or do nothing.
- Instructions show up as values ("OCT+" as SPLIT's value, as AUTOMATION's).
- The SHIFT map's cells are cryptic: "HOLD ONE / ITS LAYER", "OCT- +", "BUTTONS / PAGES".

(17.1.1, 16.3.3, 8.2.1, 8.4.1, 6.34.4, 10.4.5)

**P10. Destructive dialogs have no template.**
- Six verbs: CLEAR, EMPTY, ERASE, DELETE, INITIALIZE, NEW.
- Undo is said three ways: hold SAVE, can't be undone, or nothing at all. CLEAR ALL TRACKS (14.14.1) says nothing.
- LOAD doesn't warn about unsaved changes.

One template would fix this: VERB OBJECT? / loses: … / undo or no undo. (14.x)

**P11. One concept, many drawings (SEQ).**
- The playhead has 5 looks and the cursor 6.
- The lock mark has 3 looks, one of them the playhead's glyph.
- The repeat count is written 3 ways ("F x2", "2 x", "2x").
- The pattern tag has 3 colours, one of them REC red.

(10.1.18, 10.2.6, 10.3.3, 10.5.4)

**P12. Things off screen don't show.**
- The piano roll's octave and the SONG window don't follow the entry or the playhead (10.5.21, 10.5.23).
- The AUTOMATION list has no scroll mark.
- NOTES has no page indicator past 16 steps.

**P13. Two tiers of engine graphics.** ANALOG, WHEEL, FM6 and VOICE have their own graphics. PHASE, LOFI, TRIO,
GRAIN, PHYS, DRUM, NOISE, SLICE and DRUM-X show the SKIFF sea (or a raw scope in HI-CON), which says nothing about
the knob. (6.2.1 … 6.28.1)

**P14. Empty fourth cards** on DRIVE, DUCK, GLO › REVERB, FOLLOW, GLOBAL, SAMPLE EDIT 2, LANE MIX, VOICE 2 and ALL OPS
look like a missing value. Use a deliberate placeholder or none.

**P15. HI-CON.**
- It has two selection colours (cyan and yellow).
- Its colour roles swap with SKIFF's (5.3.3).
- Dim text on grey cards is the weakest contrast on the screen.
- Every track number is yellow.
- Off steps nearly vanish.

## Per section, beyond the patterns

**HOME, header, system (1, 16, 17)**
- The selected lane's step strip has inverted polarity: dark-on-orange reads as lit steps (1.1.x).
- Refusal and warning look the same (red text, red rule) and put their parts in opposite order (16.4.x).
- The undo box says "REDO LANE REVERSE" for a redo that already happened ("REDONE: …").
- The boxes cut through rows (16.3.x).
- "LOADED 07 A VERY LONG P…" spends its width on LOADED.
- The missing-sample icon is white as a message and red as a state.
- About: the back hint is cut to "● OCT-" with REC on (17.1.2).
- About: LICENSES and licences are both used (17.1.4).
- Calibration: "ANY KEY: CANCEL" on a screen that asks for keys (17.3.1).

**Sound pages (2–5, 7, 9, 11)**
- The PRESETS card is titled with the knob, not the setting ("PRESETS 100 % MIX").
- CHORUS captions are prose.
- Several graphs don't change with their setting: FLANG transfer, DELAY MODE, STRUM ALT, LFO UNI.
- "K1: DIA3: IN-KEY CHORDS" has a double colon.
- MOD's ROUTE number has no place in the grid.

**EDIT (6)**
- SAMPLE EDIT 2 has 2 of 4 cards.
- SLICE START counts from 0, SLICES from 1.
- SLICES breaks the family layout: its footer, its white wave, and USR1 drawn as slabs (6.34.x).
- FM6: "PAT" for the algorithm and "F1..F8" patches are unexplained.
- FM6: in ALG 32 a carrier at level 0 looks like a modulator.
- MOMENTARY's footer loses the track and sound (6.15.4).

**SEQ (10)**
- The NOTES / FEEL header number is the cursor's step and reads as a track number.
- SONG knobs hide actions in their value lists (COPY, CLEAR, NEW, CHAIN).
- The INSERT-blocked state hides the transport and still offers OCT+ (10.5.32).
- AUTOMATION's knob labels change (VALUE, AUTO, LOCK, DELETE).
- The SONG ruler labels collide (10.5.29).
- "BARS 3-3" should read "BAR 3".
- "16 STEP" should read "16 STEPS".

**SAVE, layers, MENU, dialogs, NAME (8, 12–15)**
- Project slots are named three ways: SLOT 2, row B and the badge's letter.
- SAVE header columns change meaning by state, and the armed cell is inverted on some pages only.
- Layer titles have no scheme: FX HOLD, GLO SET, SEQ TOOLS, PERFORM BAR. Lock wording varies too.
- FX and SEQ TOOLS repeat key letters with no octave cue.
- Light grey means muted on GLO but normal on NAME.
- NAME's placeholder "PROJECT_C" uses the empty-position mark.
- MENU: LEARN CLEAR has a submenu chevron but acts at once.
