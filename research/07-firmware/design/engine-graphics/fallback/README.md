# The shared fallback: "the note as the engine plays it"

A global option, tried so the bespoke pictures can be weighed against it: one function for every engine's EDIT pages,
no knowledge of the engine. It runs the engine's own `note_on` / `render` on a voice of the graph's own (the last
note played, full level, no modulation, no ADSR), draws the first 200 ms (min/max a column) above and three cycles
from 100 ms in below, and names the knob just turned in ACCENT top left.

![The fallback on every engine](fallback_scope_all.png)

*Real render (`fallback_scope.patch`), 2x. Row 1: PHASE (default; DCW turned to 87: the cycles barely change, because
ENV already opens DCW at the note's start), LOFI (DUTY turned), TRIO. Row 2: GRAIN, PHYS, DRUM: **silent**, NOISE.
Row 3: SLICE (the slice ends inside the window), DRUM-X: **silent**, VOICE, PHASE EDIT 2 (FOLD turned: the folds show).*

What it shows:
- It works for the oscillator engines (PHASE, LOFI, TRIO, NOISE, VOICE, and SLICE's start) with ~75 lines, and it is
  truthful by construction.
- It is **silent for GRAIN, PHYS, DRUM and DRUM-X** as a plain `note_on` + `render` call (also with a velocity and
  gate set: tried). They depend on something the real voice path (voice.c) sets up that this call lacks; the cause
  was not chased. Their own prototypes get sound by calling the voice code directly (DRUM: `dv_setup` / `dv_run`;
  DRUM-X: `dx_run`) or by computing the picture from the DSP's maths (GRAIN, PHYS). So a fallback that works for
  every engine would need engine-specific set-up after all.
- It says little about **which** knob did what: the DCW turn above is hard to see; a filter knob changes the wave a
  little; MOTION, TALK, RANDOM and DENSITY (things over time or between notes) do not show in 200 ms of one note.
- It costs: 8,820 samples of the engine per redraw (one knob change), 3-20 ms on the device for the heavy engines,
  and an engine's render called from the UI core while the audio core may run the same code (see the main README,
  risks).

Verdict: not a replacement for bespoke pictures. Useful as (a) a stopgap while the bespoke ones land, for the
oscillator engines only, and (b) a building block: LOFI, NOISE, DRUM, DRUM-X and SLICE's picks already render the
engine offline in their own way; one shared `eng_preview()` helper (scratch voice, render N samples into min/max
columns) would serve them all.

Files: `fallback_scope.patch` (firmware/src/ui_pgraph.c `graph_eng_scope`, ui_graph.c), `fallback_shots.txt`,
`fallback_scope_all.png`.
