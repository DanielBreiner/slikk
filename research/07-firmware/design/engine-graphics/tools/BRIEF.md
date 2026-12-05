# Brief for the engine prototypes (shared by the per-engine work)

Kept with the doc so the owner can see how the prototypes were made.

## Setup in a fresh worktree

1. The doc's branch is `ux/research` + this folder. If `tools/screens/` or this folder is missing in your worktree,
   reset your own (empty) worktree branch to the doc's commit: `git reset --hard <doc commit>`.
2. Generated headers: `cp -R <doc worktree>/build/gen build/` (fonts, icons and keycaps need PIL, which is not
   installed; the copies are current).
3. `git apply research/07-firmware/design/engine-graphics/tools/proto-harness.patch` (tests/ui_render.c: the
   PROTO_SHOTS mode). Keep it applied while you work; never commit it.
4. Render shots: `python3 research/07-firmware/design/engine-graphics/tools/proto.py SHOTS.txt build/design/<x> OUT.png COLS`
   (see its docstring: one line a render, the engine index, the page title, the knob just turned, knob values).

## Where a prototype goes

- `firmware/src/ui_graph.c` `graph_band`, `default:` branch: today the engines without a graphic fall to
  `graph_scope()` (the SKIFF sea). Add a branch before it, e.g.
  `else if (pg->scope == SC_ENGINE && t->eng_req % NENGINES == 2u) { cv_oy = 0; graph_phase(t, c); }`.
  Page 1 vs page 2: `pg->id[0] == P_E0` (page 1 holds E0..E3, page 2 E4..E7; check the engine's `.edit` order).
- Put the drawing in `firmware/src/ui_pgraph.c` (included by ui_graph.c; it has ANALOG's graph_osc / graph_flt,
  DRIVE's curve, DELAY, REVERB, CHORUS: read it first, it is the style to match).
- Canvas: the panel, 240 wide, `graph_h()` (~137) high, drawn from its top with `cv_oy = 0`; the usual drawing box is
  x 12..228, y ~8..126; a caption top left at `pg_text(12, 16, ..., T_MID)`; axis words at y 135 in T_DIM.
- Primitives (gfx.c): `cv_rect cv_frame cv_line cv_line_t(thick) cv_rrect cv_pset cv_text cv_text_r cv_text_in`;
  `pg_text pg_text_r pg_hline pg_under` (ui_pgraph.c / ui_graph.c); `sine_i(phase32)` Q15; `ux_mix(a, b, pct)`.
- Palette: `c` the track's colour (curves, bars), `T_TEXT` bright, `T_MID`, `T_DIM`, `T_LINE` (grid lines),
  `T_RAISE` (empty slots), `T_SURF` (the panel), `T_ACCENT` (the knob just turned: WHEEL lights its bars in it),
  `T_THEME`, `T_INK` (text on a filled colour). A fill under a curve: `ux_mix(c, T_SURF, 75)`.
- The knob just turned: `ui.hot_t` non-zero and `ui.hot_col` (0..3, the card). Highlight the part of the picture that
  knob changes (as WHEEL does: its bars in T_ACCENT), so a turn shows where it lands.
- Redraw budget: the panel redraws only when `graph_signature()` changes. All knob values are already in it; the
  hot knob is added for WHEEL / FM6 (`h ^= (ui.hot_t ? ui.hot_col + 1u : 0u) * 65537u`). A static picture costs
  nothing between turns (the sea redraws every other frame today, so a static one is cheaper). Anything animated
  (a moving playhead, a live level) must say how often it redraws. Keep per-draw work small (a few hundred
  `cv_line_t`s at most; no per-pixel loops over the whole panel with heavy maths; no floats in the firmware).

## Truthful

Read the engine's `eng_*.c` (and the DSP it calls: dsp.c, phys_dsp.c, drum_voice.c, drumx_voice.c, slicer.c,
grain code ...) so each picture shows what the knob really does (a ranges' ends, the shape's maths). A picture may
simplify, never invent. Say in the notes where it simplifies.

## Deliverables per engine (in research/07-firmware/design/engine-graphics/<engine>/)

- `README.md`: (1) what each knob of both pages does, short, from the DSP (cite the function); (2) what a picture
  should tell the player on each page; (3) 2-3 candidate pictures per page, each with its image(s) and a caption
  saying **real render** (prototype in the firmware) or **drawing** (mockup), pros/cons, cost (CPU, flash, code
  lines); (4) the pick and why; (5) effort estimate, risks, open questions; (6) implementation notes (functions,
  signature changes, golden/test impact).
- Images: PNG sheets from proto.py (2x), named `<engine>_<variant>_<what>.png`, each showing a few knob values /
  the hot knob so the reader sees the picture move. Keep each sheet small (<= 8 shots).
- One `.patch` per prototype variant: `git diff firmware > <engine>/<variant>.patch`, then `git checkout -- firmware`
  before the next variant. The patches must apply on the doc's commit with `git apply`.
- The shots files (`*.txt`) used, so renders can be redone.
- Never commit firmware/ or tests/ changes. Don't touch .claude/. Don't push.
