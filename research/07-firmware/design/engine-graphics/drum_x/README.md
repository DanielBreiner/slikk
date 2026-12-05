# DRUM-X (engine 14): EDIT graphics

Today both EDIT pages show the SKIFF sea (`img/current/drum_x.png`). This folder has a real prototype for both
pages (`hit.patch`, the pick; the same code as DRUM's, the patch holds both engines) and one alternative for EDIT 1
(`lanes.patch`, also shared with DRUM).

## 1. What the knobs do (from the DSP)

DRUM-X is a kit of 8 lanes; each lane is a sound with two patches A and B (PITCH, P MOD, DECAY, NOISE, COLOR, plus a
mode: wave, noise filter, snap, pitch-mod shape), edited on EDIT > SOUND (`ui_dx.c`, the project's `dx_kit`).
**The EDIT knobs are per kit**: they move every lane. The lane on screen is the last one struck (`dx_ui_lane`,
`lane_follow()`), the same as the SOUND page's.

| Page | Knob | What it does (`drumx_voice.c dx_run`) |
|---|---|---|
| KIT | MORPH | Mixes patch A (0) and B (127) value by value, read every block. |
| KIT | PITCH | +-12 semitones (`tune16`). |
| KIT | COLOR | Offset on COLOR: the oscillator's FM index (SINE: its drive) and the noise filter's cutoff. |
| KIT | DECAY | Offset on DECAY: the amplitude tau, 3 ms .. 1.5 s (`dx_tau`); the pitch envelope's tau follows it. |
| HIT | NOISE | Offset on the oscillator / noise mix. |
| HIT | FM | Harmonic FM on every wave: 8 ratio bands (x0.5 1 1.5 2 3 4 5 7), the index rising inside a band. |
| HIT | FOLD | A wavefolder after the envelope, x1..x5.9 into 3 folds: the loud start folds, the tail unfolds. |
| HIT | DRIVE | Soft clip on every hit, x1..x4, level kept (`drumx_render`). |

## 2. What a picture should tell the player

- EDIT 1: the hit of the lane just played, and where MORPH sits between its two patches.
- EDIT 2: the shape of the wave in the first moment, where NOISE, FM, FOLD and DRIVE act.

## 3. Candidates

### A. "The hit, A and B" (pick, EDIT 1) and "the first 50 ms" (pick, EDIT 2) - real render

The hit is computed by `dx_run` itself into a local voice (then DRIVE and the knee as `drumx_render`), drawn as
min/max per column. EDIT 1 adds the hit at MORPH 0 (A, grey outline) and at MORPH 127 (B, white outline), and a small
A-B slider with MORPH's place.

![DRUM-X EDIT 1](drum_x_hit_kit.png)

*Real render (`hit.patch`, shots `drum_x_hit_kit.txt`).* Top: the kick at the defaults; MORPH 0 (the fill sits on
A); MORPH 100 (on B, longer and higher: 59 Hz); DECAY 24 (short, its fall outlined in the accent). Bottom: snare,
snare COLOR 100, open hat, tom PITCH +6.8 (201 Hz in the accent).

![DRUM-X EDIT 2](drum_x_hit_hit.png)

*Real render (`hit.patch`, shots `drum_x_hit_hit.txt`).* The first 50 ms over the patch as it is (grey: NOISE 50 %,
no FM, FOLD, DRIVE). Top: kick at the defaults; FOLD 71 (x4.5: the loud start folds into fast partials, the tail
unfolds); FM 31 (ratio x1.5); FM 94 (ratio x7). Bottom: kick DRIVE 100 (squared); snare; snare NOISE 0 (the
oscillator alone); tom FOLD 100.

- Pros: truthful by construction; FOLD and FM are seen as they really bend the wave; MORPH shows as "between A and B".
- Cons: EDIT 1 renders three hits (A, B, now) per change.
- Cost: shared with DRUM: ~270 lines of C, ~2-3 KB flash, 1.3 KB static RAM.

### B. "The kit's eight decays" (EDIT 1) - real render

![DRUM-X EDIT 1, the eight lanes](drum_x_lanes_kit.png)

*Real render (`lanes.patch`, shots `drum_x_lanes_kit.txt`).* Defaults; MORPH 0; MORPH 100 (every lane moves: the kick
gets much longer).

- Pros: MORPH and DECAY across the whole kit. Cons: PITCH, COLOR hardly show; 8 x 1 s renders per change (too slow).

### C. (not built) "A and B as two bars per value"

The SOUND page already shows A and B as bars (`graph_dx`); repeating it here would show MORPH as a needle between the
bars. Cheap, but it shows numbers, not the sound; the SOUND page does it better.

## 4. Pick

**A on both pages**: the hit as the voice makes it. MORPH shown as a picture between A and B is what a player needs on
this page; EDIT 2's zoom makes FM / FOLD / DRIVE (and NOISE) visible as wave shapes, which is what they are.

## 5. Effort, risks, open questions

- Effort: with DRUM's (shared code): 1.5-2 days for both engines. DRUM-X alone on top: ~0.5 day.
- Risk, CPU: EDIT 1 renders A, B and the hit: 3 x up to 800 ms = up to ~106k samples a change; `dx_run` is
  ~368 target instructions in its loops (`tests/target_budget.txt`) per block of 32: ~10-20 ms on the device, too much
  while a knob turns. Fix: cache A and B (they change with the lane, the kit, PITCH, COLOR, DECAY, NOISE, FM, FOLD,
  DRIVE, but not with MORPH), or draw A and B at a coarser step (every 4th block). EDIT 2: 2 x 2.2k samples, fine.
- The window per lane is fixed (KICK 700 ms ... BELL 800 ms) so DECAY stretches the hit; long hits run off the right.
- Simplified: drawn at full velocity, without the lane's LEVEL; the GM note's own offset (`st`) is 0.
- Open: should EDIT 1 also light A or B when the SOUND page's value under it changed? (The kit is hashed into the
  signature, so the picture follows SOUND edits already.)

## 6. Implementation notes

- Code: `ui_pgraph.c` `hit_drumx`, `graph_drumx_kit`, `graph_drumx_hit` (+ the shared `hit_*` of DRUM);
  `ui_graph.c` `graph_band` default branch (`ENGI_DRUMX`).
- `graph_signature()`: the lane, the hot knob, and a hash of `dx_kit` (all 8 lanes' mode and A/B values); these pages
  leave the sea's `ui.frame / 2` term (a still picture).
- `tests/ui_golden.txt`: no picture changes (no golden shows a DRUM-X EDIT page). Add goldens for EDIT 1 and 2.
  Lint and alignment: 0 findings.
- Renders: apply `proto-harness-lane.patch` instead of `tools/proto-harness.patch` (adds `lane=N`), then
  `git apply hit.patch`, then `tools/proto.py` with the `.txt` files here.
