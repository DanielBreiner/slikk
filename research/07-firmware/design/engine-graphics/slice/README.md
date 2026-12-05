# SLICE (engine 13): EDIT graphics

Today EDIT 1 (SLICE) and EDIT 2 (PLAYBACK) show the SKIFF sea (`img/current/slice.png`). The SLICES page (3/5)
already draws the material with its markers (`graph_slices`, `ui_slice.c slice_env`); the pick reuses that. This
folder has a real prototype for both pages (`wave.patch`, the pick) and a real-render alternative for both
(`keys_env.patch`).

## 1. What the knobs do (from the DSP, `eng_slice.c`)

| Page | Knob | What it does |
|---|---|---|
| SLICE | SOURCE | The material: BREAK, USR1..3 (a user slot, its zones one after another), PIANO, FUNK (`slc_get`). No material: a sine plays. |
| SLICE | DIV | 4 / 8 / 16 / 32 equal slices, AUTO (one per onset, `slc_scan`), MAN (set on the SLICES page) (`slc_bounds`). |
| SLICE | START | Which slice the lowest key plays: note - C4 - ROOT + START, mod the count (`slc_note_slice`). |
| SLICE | PITCH | Varispeed, +-24 semitones: faster is higher and shorter (`slice_render` stepq). |
| PLAYBACK | MODE | ONE: the whole slice; GATE: until key up (then the ADSR release) or the slice end; LOOP: again from the slice start while held (`slice_amp`, `slc_fwd`). |
| PLAYBACK | RVRS | Plays the slice backwards (`slc_rev`). |
| PLAYBACK | DECAY | An exponential fade per slice, a step every 32-sample block (`slice_amp`, `ENV_EXP`); 127 = none. It goes on across LOOP's repeats. |
| PLAYBACK | CUTOFF | A one-pole low-pass, `lp = 4000 + CUTOFF x ~225` (Q15); 100 % is open (`slice_render`). |

## 2. What a picture should tell the player

- EDIT 1: the material, where it is cut (DIV), which slice my first key plays (START), how long a slice lasts at
  PITCH.
- EDIT 2: the slice I just played, as it will sound: its direction, its fade, its tone, and whether it stops, waits
  for my key or repeats.

## 3. Candidates

### A. "The material and its cuts" (pick, EDIT 1) - real render

The whole material from `slice_env(0, len)` (the SLICES page's decoder and cache), a line at every slice start
(`slice_mark`), the first key's slice tinted with "KEY 1" under it; the caption names the source and the count; bottom
right the first key's slice length at PITCH.

![SLICE EDIT 1](slice_wave_slice.png)

*Real render (`wave.patch`, shots `slice_wave_slice.txt`).* Top: BREAK 16 slices; DIV 4; DIV 32; DIV AUTO (12 uneven
slices on the hits). Bottom: START 5 (the 6th slice tinted, in the accent); PITCH +7 ("KEY 1 PLAYS 83 MS" in the
accent, was 124 ms); SOURCE FUNK; FUNK AUTO with START 3.

- Pros: reuses the SLICES page's code and look; DIV and START are obvious; AUTO's onsets are visible on the hits.
- Cons: PITCH is only a number (the picture does not stretch).
- Cost: ~70 lines; the decode is the SLICES page's (cached per source, `sp`).

### B. "The keys and their slices" - real render

The slices as blocks (as tall as their loudest sample) and the 27 keys under them, a line from each key to the slice
it plays (`kb_map`, `slc_note_slice`).

![SLICE alternatives](slice_keysenv_both.png)

*Real render (`keys_env.patch`, shots `slice_keysenv_both.txt`).* Top row is candidate B: 16 slices; START 5; DIV 4
(the keys wrap round the 4 slices); AUTO. Bottom row is candidate D (below).

- Pros: says exactly "which key plays what", START's rotation is visible. Cons: the lines get busy; no waveform.

### C. "The slice as it plays" (pick, EDIT 2) - real render

The slice the last key played (`slc_note_slice(last_note)`), decoded and put through the voice's path: the CUTOFF
low-pass, read backwards when RVRS, times DECAY's fall a block at a time, over its length at PITCH and a quarter more
(ONE, GATE: the slice end is a line) or three times (LOOP: the repeats' lines). DECAY's curve over it; an arrow for the
direction; "LOW-PASS 2.7 KHZ" (the one-pole's corner) at the bottom.

![SLICE EDIT 2](slice_wave_play.png)

*Real render (`wave.patch`, shots `slice_wave_play.txt`).* Top: slice 1, ONE; RVRS ON (the wave mirrored, the arrow
back); DECAY 78 ms (cut short, the fall in the accent); CUTOFF 24 % (LOW-PASS 2.7 KHZ: this slice has little top, so
it barely changes). Bottom: LOOP with DECAY 1.41 s (three passes, still fading); GATE with DIV 4 (slice 2, longer);
slice 5 (mostly quiet: true for BREAK); slice 5 at PITCH -12 (twice as long: 312 ms).

- Pros: truthful (the voice's own decode, filter and fade); every knob shows.
- Cons: GATE looks like ONE (the key-up time is unknown); CUTOFF shows only where the slice has highs.
- Cost: ~110 lines; decodes the slice once a change (BREAK 16ths: 2.7k samples; a 7 s user slot at DIV 4: ~77k).

### D. "The envelope diagram" (EDIT 2) - real render

No wave: the level over the slice (ONE / GATE with an example key up and release / LOOP), the direction arrow, a
low-pass curve for CUTOFF. Bottom row of the sheet above: ONE; GATE with DECAY 683 ms; LOOP + RVRS; CUTOFF 31.

- Pros: cheap, each knob has its own place. Cons: a schematic, not the sound; GATE's key up is an invented example;
  the cutoff curve is drawn, not computed.

## 4. Pick

**EDIT 1: A. EDIT 2: C.** Both show the real material, so the player sees *their* break being cut and played. A
continues the SLICES page's look. C makes RVRS, DECAY and LOOP unmistakable; D's separate places per knob are nicer to
read but it is not the sound.

## 5. Effort, risks, open questions

- Effort: ~1 day for both pages (goldens, the empty-slot case, a check on the device).
- Risk, CPU: EDIT 2 decodes one slice per change (ADPCM, ~20-30 cycles a sample): BREAK at 16: <0.3 ms; a full user
  slot at DIV 4: ~5-7 ms. EDIT 1 decodes the whole material only when the source changes (cached in `sp`).
- Risk: EDIT 1 and the SLICES page share the `sp` cache: switching pages re-decodes (as now on SLICES).
- Simplified (C): the low-pass runs forwards also for RVRS; a column's gain is its first block's; the 1-block fade in
  and the ~1.5 ms fade at the slice end are not drawn; GATE is drawn as the whole slice.
- Open: which slice should EDIT 2 show before any key was played? (Now: the slice of `last_note`, whatever it was.)
- Open: should EDIT 1 stretch the picture with PITCH (like EDIT 2) instead of the number?
- No material (empty slot): both pages show the SLICES page's "SAMPLE NOT FOUND" panel.

## 6. Implementation notes

- Code: `ui_pgraph.c` `graph_slice_src`, `graph_slice_play`, `slice_len_txt`, `slc_hz_txt` (inside `#if FELUCCA_SLICE`);
  `ui_graph.c` `graph_band` default branch (`ENGI_SLICE`: `pg->id[0] == P_E0` EDIT 1, else EDIT 2; the other SLICE
  pages have their own graphs).
- `graph_signature()`: the hot knob, `last_note` (EDIT 2's slice), `smp_user_gen` (an upload); these pages leave the
  sea's `ui.frame / 2` term (still pictures).
- `tests/ui_golden.txt`: no picture changes with `wave.patch` (no golden shows a SLICE EDIT page). Add goldens for EDIT
  1 and 2. Lint and alignment: 0 findings.
- Renders: `tools/proto-harness.patch` is enough (EDIT 2's slice comes from `note=`); `git apply wave.patch`, then
  `tools/proto.py` with the `.txt` files here.
