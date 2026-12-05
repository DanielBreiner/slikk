# DRUM (engine 10): EDIT graphics

Today both EDIT pages show the SKIFF sea (`img/current/drum.png`). This folder has a real prototype for both pages
(`hit.patch`, the pick) and one alternative for EDIT 1 (`lanes.patch`).

## 1. What the knobs do (from the DSP)

DRUM is a kit of 8 lanes (KICK SNARE CLAP CL HAT OP HAT TOM RIM BELL). **Every knob is per kit**: it moves every lane
from its designed sound (64 = as designed). Per-lane TUNE, DECAY and LEVEL live on EDIT > LANES (`P_LTUNE0..`,
`P_LDECAY0..`, `P_LN0..`). The lane on screen is the last one struck (`page_lane()`, `ui.lane`, followed by
`lane_follow()`), the same lane EDIT > LANES picks.

| Page | Knob | What it does (function) |
|---|---|---|
| KIT | KIT | Which pieces play: STD, a model kit (80 10 66 55 77 DEEP TIGHT PERC: each lane that kit's own voice, `DV_KIT`), or a user sample kit USR1..3 (`drum_gm`, `dv_setup_kit`, `drum_smp`). |
| KIT | PITCH | +-12 semitones on every lane (`k.tune`, `drum_render`). |
| KIT | TONE | Each drum's own colour: the kick's sweep depth, the snare's noise band, the hats' high-pass, the tom's stick... (`dv_setup_own` / `dv_setup_kit`, `tn`). |
| KIT | DECAY | The main decay time of every lane, exponential (`dv_tau_of`: tau0 x 2^(DECAY x span)). |
| HIT | SNAP | The "extra" of each drum: kick drive, snare noise, clap spread (6..14 ms between claps, 3 or 4 claps), hat sizzle, tom bend, rim drive, bell strike (`dv_setup_*`, `x`). |
| HIT | ACCENT | Level at full velocity: up to +4 dB, more click / spike on the transient (`k.accent`, `c->out`, `c->g[2]`). |
| HIT | KICK | PUNCH (2-stage sweep, 12 ms hold, sharp click) or ROUND (slow shallow sweep, strong harmonics). Only STD's kick. |
| HIT | DRIVE | A soft clip on every hit, x1..x4 in, level kept (`drum_render`). |

## 2. What a picture should tell the player

- EDIT 1: "this is the hit of the lane I just played": how long it rings (DECAY), how low it is (PITCH), what it looks
  like (TONE, KIT).
- EDIT 2: "this is what happens in the first moment of the hit": the transient, the click, the drive's flattening,
  the claps' spacing, and what SNAP means on *this* lane.

## 3. Candidates

### A. "The hit" (pick, both pages) - real render

The lane's hit is computed by the engine's own DSP (`dv_setup` + `dv_run`, then DRIVE and the knee as
`drum_render`) into a local voice, and drawn as min/max per column. Nothing is modelled: what you see is the sound.
A row of 8 lane tiles on top (the lit one is the lane shown).

![DRUM EDIT 1, the hit](drum_hit_kit.png)

*Real render (`hit.patch`, shots `drum_hit_kit.txt`).* Top row: the kick at the defaults, DECAY 87 (its fall
outlined in the accent), PITCH +6.8 (the pitch in the accent: 73 Hz), KIT 80 (the 80 kick swells in). Bottom: the
snare, TONE 94 (the wave lit), the clap, the open hat with DECAY 16. The kick's cycles get wider as its pitch
drops: you can see the sweep.

![DRUM EDIT 2, the hit's first 50 ms](drum_hit_hit.png)

*Real render (`hit.patch`, shots `drum_hit_hit.txt`).* The first 50 ms: the hit as played (line) over the plain
hit (grey: no accent, no drive, SNAP as designed). Top: kick at the defaults, DRIVE 87 (squared), KICK ROUND
(slower drop), SNAP 100 on the kick (its drive). Bottom: snare with ACCENT 0 (equal to the plain one), snare SNAP
100 (more noise), clap SNAP 100 (4 claps, wide) and SNAP 0 (3 close claps). The caption says what SNAP is on this
lane.

- Pros: truthful by construction (same code as the voice); every knob shows; works for every kit and lane.
- Cons: CPU on each change (see 5); TONE has no single "part" to light, so the whole wave lights.
- Cost: ~270 lines of C (shared with DRUM-X), ~2-3 KB flash, 1.3 KB static RAM (3 x 2 x 216 bytes), ~0.6 KB stack.

### B. "The kit's eight decays" - real render

Each lane a row: its loudness over one shared second. Shows that DECAY and KIT move all lanes.

![DRUM EDIT 1, the eight lanes](drum_lanes_kit.png)

*Real render (`lanes.patch`, shots `drum_lanes_kit.txt`).* Defaults; DECAY 87 (all rows longer, in the accent);
KIT 80.

- Pros: the kit at a glance; good for DECAY and KIT.
- Cons: PITCH and TONE barely show; 8 renders of 1 s each per change (~350k samples): too slow for the device as is.

### C. (not built) "The kick's pitch drop"

A frequency-over-time curve of the kick (PUNCH vs ROUND, TONE as the sweep depth). Clear for KICK and TONE, but says
nothing about the other 7 lanes. Candidate A already shows the drop as widening cycles.

## 4. Pick

**A on both pages.** It is the most truthful picture possible (the voice's own code), it follows the lane the player
just struck, and each knob visibly changes it. Page 2's 50 ms zoom shows exactly what SNAP / ACCENT / DRIVE / KICK
change (the transient), which a whole-hit view hides.

## 5. Effort, risks, open questions

- Effort: 1.5-2 days to finish (shared with DRUM-X): cache, user kit view, goldens, check on the device.
- Risk, CPU: one render is the window's samples through one voice: KICK 400 ms = 17.6k samples, OP HAT 600 ms =
  26.5k; EDIT 2 = 2 x 2.2k. At ~50-100 cycles a sample that is ~1-3 ms (EDIT 1) on the RP2350 at 320 MHz, only when a
  knob or the lane changes. Measure on the device; if needed shorten the windows or render every 2nd frame while
  turning.
- Risk: `lane_follow()` is called in `graph_signature()` in the prototype (a side effect in a hash). Move it to the card
  drawing, as EDIT > LANE MIX does.
- Simplified: the hit is drawn at full velocity, without the lane's LEVEL and without the re-strike declick.
- Open: a user kit (KIT USR1..3) shows only a line of text. Could draw the lane's sample (as SAMPLE's graph does).
- Open: the time windows are fixed per lane (KICK 400 ms ... BELL 600 ms) so DECAY visibly stretches the hit; a long
  DECAY runs past the right edge. OK?

## 6. Implementation notes

- Code: `firmware/src/ui_pgraph.c` `hit_drum`, `hit_block`, `hit_cols`, `hit_wave`, `hit_env`, `hit_edge`,
  `hit_tiles`, `graph_drum_kit`, `graph_drum_hit` (and the DRUM-X ones); `ui_graph.c` `graph_band` default branch
  (`ENGI_DRUM`: `pg->id[0] == P_E0` EDIT 1, else EDIT 2).
- Compute once a draw: only in the first band (`!cv_top`), into static `hit_lo/hit_hi`.
- `graph_signature()`: add the lane (`page_lane()`), the hot knob (`ui.hot_col`), and take these pages out of the
  sea's `ui.frame / 2` term, so the picture is still and redraws only on a change (cheaper than today's sea).
- `tests/ui_golden.txt`: with `hit.patch` one picture changes, `SKIFF_drum_kit_usr` (the user-kit EDIT page); no
  other golden shows a DRUM EDIT page. Add goldens for EDIT 1 and 2 (kick, snare). Lint and alignment: 0 findings.
- Renders: `proto-harness-lane.patch` replaces `tools/proto-harness.patch` (it adds `lane=N` to the shots lines, which
  sets `ui.lane` / `dx_ui_lane`). Apply it instead, then `git apply hit.patch` and run `tools/proto.py` with the
  `.txt` files here.
