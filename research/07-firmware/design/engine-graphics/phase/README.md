# PHASE: EDIT page graphics

Engine index 2, `firmware/src/eng_phase.c`. Today both EDIT pages show the SKIFF sea. Two prototypes were built in the
firmware (A and B). Every picture below is a **real render** (the prototype in the firmware, rendered with
`tools/proto.py`); there are no drawings. Blue (T_ACCENT) is the knob just turned.

## 1. What the knobs do (from the DSP)

EDIT 1 (title PHASE):

- **WAVE** (E0): one of 8 shapes. SAW, SQR, PLS, DSIN, SPLS read a -cos table through a *bent phase* (`pd_setup`,
  `pd_one`). RSAW, RTRI, RTRP are the "resonance" waves: a cos core that runs faster than the note, cut by a saw,
  triangle or trapezoid window.
- **WAVE2** (E1): `-` = WAVE every cycle. Else every other cycle plays WAVE2 (`phase_loop` flips `tg0` at each wrap).
- **DCW** (E2): how much the phase is bent (`pd_bends`: 0..127 to a bend of 0..56000). 0 = a plain cosine. More =
  brighter, sharper. On the RESO waves DCW is the core's speed (up to ~5.7 times the note).
- **ENV** (E3): adds ENV x the track's amp envelope to DCW (`pd_bends`: `mulq15(m->envq15, ENV * 256)`). At the
  envelope's peak the bend is DCW + ENV (capped at 127).

EDIT 2 (title LINE):

- **DETUNE** (E4): a second line, the same waves, 0..127 cents up (`phase_loop`, `inc2`).
- **LINE** (E5): MIX = the two lines halved and added; RING = multiplied. Line 2 runs when DETUNE > 0 or LINE = RING.
- **SUB** (E6): a sine one octave down, added after the fold (level SUB x 200 / 32768, at most 0.78).
- **FOLD** (E7): a sine wave-folder: `sin(s x gain)` with the gain 0.64x at 1 up to ~8x at 127 (`pd_fold_gain`), and a
  DC blocker. 0 = off. Above A4 the extra gain falls with the pitch (1/f).

## 2. What the pictures should tell

- EDIT 1: the shape of one cycle and how DCW bends it; that WAVE2 is the *next* cycle; how far ENV pushes the bend.
- EDIT 2: what the voice looks like with line 2, ring, SUB and FOLD; how hard FOLD folds.

## 3. Candidates

### A1 (EDIT 1): the bent phase + two cycles — real render, PICK

Left: the bent phase (phase in across, the phase read up; the straight line dim = no bend). For RESO: the core's phase
(its teeth = how many times it rings) and the window (dotted). Right: cycle 1 = WAVE, cycle 2 = WAVE2, at DCW. Thin line
= the same at DCW + ENV (the envelope's peak). Top: `DCW 24 %` and `ENV TO 94 %`.

![PHASE A, EDIT 1](phase_a_edit1.png)

*Real render. Top row: PD BRASS; DCW 0 (pure cosine, straight bend); DCW 100 (sharp saw); ENV turned (the thin
"peak" wave and bend lit). Bottom row: SQR + DSIN (WAVE2 turned: its cycle lit); PLS; RSAW (the core's teeth, the
window dotted); RTRI + SPLS.*

- Pros: shows the real maths of PD (the bend) and the sound (the wave). WAVE, WAVE2, DCW, ENV each have their own part.
- Cons: the bend box is abstract for players who don't know PD; RESO's teeth are busy.
- Cost: ~85 lines; ~85 + 2 x 120 short lines a draw (as ANALOG's OSC). Host redraw 21 us (ANALOG's OSC 22 us).

### B1 (EDIT 1): DCW over the note + the wave at four moments — real render

Top: DCW over time (DCW + ENV x the envelope, on the ADSR page's time axis: ATK, DEC, SUS, REL as there). The straight
line = DCW alone. Bottom: one WAVE + one WAVE2 cycle at four moments (ON, PEAK, HELD, RELEASE), lines from the curve.

![PHASE B](phase_b_edit12.png)

*Real render. Top row (EDIT 1): PD BRASS; ENV turned (the curve lit); DCW 55 with no ENV (flat); DSIN + SPLS (WAVE2
turned). Bottom row is B2 (below).*

- Pros: explains ENV best (the brightness moving over the note).
- Cons: the small cycles (24 px) change little to the eye; WAVE/DCW are less clear than in A. Draws the envelope's
  shape again (the ADSR page has it).
- Cost: ~110 lines; the envelope is walked per px (up to ~60 steps each): ~30 us on the host.

### A2 (EDIT 2): FOLD's curve + the voice over two cycles — real render, PICK

Left: FOLD's transfer (input across, output up; the straight line dim; `FOLD OFF` = straight). Right: two cycles of the
voice as `phase_loop` makes it (line 1 at DCW, WAVE/WAVE2 in turn, line 2, MIX or RING, the fold, SUB). Turning
DETUNE or LINE shows line 2 thin; turning SUB shows the sub sine thin.

![PHASE A, EDIT 2](phase_a_edit2.png)

*Real render. Top row: PD BRASS (one line); DETUNE 40 (line 2 lit, almost on top of line 1); RING (the product, line 2
lit); SUB 71 % (the sub lit). Bottom row: FOLD 24 % and 87 % (the curve lit, the folded wave); all together;
PD STRINGS' DETUNE 12.*

- Pros: FOLD's curve shows how hard it folds; the wave shows ring and SUB clearly.
- Cons: DETUNE barely shows (127 cents is a slow drift: over two cycles line 2 moves < 0.1 cycle). The caption says the
  cents. Strong FOLD makes a busy wave.
- Cost: ~75 lines; 120 px x 3 waves computed (`pd_one` x 2, a sine, a fold each).

### B2 (EDIT 2): the voice's parts in rows — real render

Rows: LINE 1, LINE 2 (or OFF), SUB, and what comes out (`1 + 2` / `1 X 2`, folded). The turned knob's row lit.

*See the bottom row of the B sheet above: PD BRASS; DETUNE 40 + SUB; RING + SUB (LINE turned); FOLD 39 %.*

- Pros: each knob has its own row: easy to read.
- Cons: small rows; no picture of FOLD's curve; the out row clips at strong fold.
- Cost: ~70 lines, 168 px x 4 values.

Other ideas, not built: a spectrum (harmonic bars) for DCW (needs an FFT or a table: too heavy).

## 4. The pick

**EDIT 1: A1** (bend + two cycles). **EDIT 2: A2** (fold curve + voice). They match ANALOG's OSC look, each knob has a
visible part, and the bend is the one thing that makes PHASE different from ANALOG. B1's "DCW over the note" is the best
picture of ENV; it could replace A1's thin "peak" line later if players find ENV unclear.

## 5. Effort, risks, open questions

- Effort: A (both pages) ~190 lines, already working: **0.5-1 day** to land with tests.
- Risks:
  - Patch A splits `pd_one` into `pd_bent`, `pd_rez_ph`, `pd_win` (all `always_inline`). The 176 golden audio renders
    are bit-identical (`tests/regress.c`: 0 changed), but host instruction counts moved (PD BRASS 788 -> 813 / sample,
    PD BELL 1007 -> 959). Measure on the device, or land the safe way: keep `pd_one` as it is and give the UI its own
    copy of the bend switch (~30 more lines, no audio change).
  - ENV's "peak" is DCW + ENV; LFO / ENV -> FLT and SHP also move DCW (`m->cutoff`, `m->shape`); the picture leaves
    them out (the knobs only).
  - FOLD drawn at or below A4 (higher notes fold less); its DC blocker left out.
- Open questions: should DCW 0..127 be shown as % (as the card) or as the bend? Is "BENT PHASE" the right word for
  players?

## 6. Implementation notes

- Code: `graph_phase1` / `graph_phase2` in `ui_pgraph.c` (helpers `ph_dcw`, `ph_bend`, `ph_cycle`, `ph_voice`);
  `phase_page()` in `ui_graph.c`, dispatched in `graph_band`'s `default:` (EDIT 1 vs 2 by `pg->id[0] == P_E0`).
- Signature: `phase_page()` added to the GR_NONE exclusion (the sea's every-other-frame redraw stops: the picture is
  static) and the hot knob term `h ^= (ui.hot_t ? ui.hot_col + 1u : 0u) * 65537u`. All knob values are already in it.
- No signature change of any engine function. No floats. No new RAM (locals: two or four `pd_t`, < 200 bytes).
- Tests: `tests/ui_golden.txt` has no PHASE EDIT picture: **0 changed of 292** with patch A or B. The layout lint and
  alignment sweep (every page, engine and value) pass: 0 findings. Suggest adding golden shots of both pages (a few
  values and a hot knob) when landing. The screen library's `page_phase_edit_1/2` change.
- `-Wall -Wextra`: no warnings in the new code.

## Files

- `phase_a.patch` (pick, both pages), `phase_b.patch` (alternative, both pages): `git apply` on the doc's commit.
- `phase_a_edit1.txt`, `phase_a_edit2.txt`, `phase_b.txt`: the shots (`tools/proto.py`).
- `phase_a_edit1.png`, `phase_a_edit2.png`, `phase_b_edit12.png`: the sheets (2x).
