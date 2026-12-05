# TRIO: EDIT page graphics

Engine index 6, `firmware/src/eng_trio.c`. Today both EDIT pages show the SKIFF sea. Two prototypes were built in the
firmware (A and B). Every picture below is a **real render** (the prototype in the firmware, rendered with
`tools/proto.py`); there are no drawings. Blue (T_ACCENT) is the knob just turned.

## 1. What the knobs do (from the DSP)

EDIT 1 (title OSC):

- **WAVE** (E0): one of 16 sets (`TRIO_SETS`): the three oscillators' waves (TRI, SAW, PLS, NOISE: a new random value
  16 times a cycle, S&T and P&S: two waves ANDed bit by bit), their levels, and two links: **SYNC** (osc 2 restarts when
  osc 1 starts a cycle, `trio_sync`) and **RING** (osc 1, a triangle, flips sign with osc 3's top phase bit,
  `trio_ring`; osc 3 may be silent and still ring).
- **PITCH2 / PITCH3** (E1, E2): osc 2 / osc 3, -24..+24 semitones from the note (`trio_inc`).
- **DETUNE** (E3): 0..50 cents, osc 2 up, osc 3 down.

EDIT 2 (title TONE), the filter in `trio_render`:

- **MODE** (E4): LP, BP, HP, NOT(ch) of a trapezoid SVF (`tsvf_coef_k`; `TRIO_MIX`: LP; 1.37 x band; HP = in - k x
  band - low; notch = in - k x band).
- **CUTOFF** (E5): 30 Hz..16 kHz (`SVF_G`), plus ENV / LFO -> FLT and a slow random drift (once a block).
- **RES** (E6): damping k from 2.0 to 0.25 (Q 0.5..4): a peak up to +12 dB, never self-oscillating. The input saturates
  above half scale and the band state is squeezed (loud resonance gets gritty).
- **PW** (E7): the pulse width, E7 / 128, kept within 2.3..97.7 %; LFO / ENV -> SHP move it. Only pulse and P&S waves
  use it.

## 2. What the pictures should tell

- EDIT 1: which three waves the set has, at which pitches and levels; what SYNC and RING do.
- EDIT 2: the filter's shape (mode, cutoff, peak), and the pulse width when the set has a pulse.

## 3. Candidates

### A1 (EDIT 1): the three oscillators in rows — real render, PICK

One row an oscillator over two cycles of osc 1 (C4): its wave (`trio_naive`), its pitch from `trio_inc` (so +12 shows
twice as many cycles), its level (`TRIO_SETS`; 14 px at level 14000, the loud single ones capped). Left: number, wave,
interval and cents. SYNC: dotted lines where osc 1 restarts osc 2. RING: osc 1 drawn flipped; a silent osc 3 drawn as its
top bit, labelled SILENT.

![TRIO A, EDIT 1](trio_a_edit1.png)

*Real render. Top row: FAT BASS (SAW3, osc 3 -12); PITCH2 +12 turned (row 2 lit); SST with PITCH3 +7 (row 3 lit);
DETUNE 50 turned (rows 2 and 3 lit). Bottom row: SYNC (osc 2 restarting); RING3 (osc 1 flipped by osc 3 at +18);
P+N (pulse and noise); R+S (sync and ring with a silent osc 3).*

- Pros: shows the set, the intervals and the links at once; each knob lights its own rows.
- Cons: DETUNE (<= 50 cents) cannot show in two cycles: only the words (`+9`, `-9`) say it. The starting phases
  (`trio_note_on`) are drawn as they are, so rows don't line up at x 0.
- Cost: ~90 lines; 153 px x 3 oscillators, a `trio_naive` each. Host redraw 24 us (ANALOG's OSC 22 us).

### B1 (EDIT 1): the summed wave + a pitch ladder — real render

The three mixed at their levels (before the filter) over two cycles of osc 1; at the right a ladder (+-24 semitones)
with a mark for each oscillator.

![TRIO B](trio_b_edit12.png)

*Real render. Top row (EDIT 1): FAT BASS; PITCH2 +12 with DETUNE 20 (mark 2 lit); SYNC; RING3 (PITCH3 +18 turned).
Bottom row is B2 (below).*

- Pros: the wave you hear (before the filter); the ladder is a clear picture of PITCH2 / PITCH3.
- Cons: you can't tell which part of the sum is which oscillator; SYNC and RING are hidden in the sum.
- Cost: ~50 lines.

### A2 (EDIT 2): the filter's response + PW — real render, PICK

The response across the CUTOFF knob's scale, in dB, from the SVF's own terms: `|H|^2 = num / ((1 - r^2)^2 + (k r)^2)`,
r = f / fc, k from RES, num by MODE (1, (1.37 r)^2, r^4, (1 - r^2)^2). Integer maths (an exp2 and a log2, no floats).
Fill under the curve and the cutoff's line with its value, as ANALOG's FLT. Top right: one pulse cycle at PW (dim with
`NO PW` when the set has no pulse).

![TRIO A, EDIT 2](trio_a_edit2.png)

*Real render. Top row: FAT BASS (LP 643 Hz); CUTOFF 132 Hz turned (its line lit); RES 100 % turned (the +12 dB peak);
BP. Bottom row: HP; NOTCH; PW 16 % on PLS3 (the pulse lit); RES 0 (no peak).*

- Pros: true to the SVF (the peak height is 1 / k: +12 dB at RES 127); MODE, CUTOFF, RES each change it clearly. Looks
  like ANALOG's FLT, so the two filters read the same.
- Cons: the analogue prototype's curve (the bilinear warp near 16 kHz, the input saturation and the drift are left
  out). PW is small.
- Cost: ~95 lines; 217 points, each two 64-bit products and two log2s (no loops). Host redraw 27 us.

### B2 (EDIT 2): what comes out — real render

Two cycles of C3 out of `trio_render` itself (a scratch voice, the track's knobs, after two cycles to settle) over the
unfiltered sum, dim.

*See the bottom row of the B sheet above: FAT BASS; CUTOFF 217 Hz with RES 79 %; BP; PW 16 % on PLS3.*

- Pros: shows the sound itself: the filter's ringing, the band pass's spikes, PW's narrow pulse.
- Cons: hard to read "where is the cutoff"; the shape depends on the note (C3 fixed); the random drift moves it a
  little between redraws of the same values. Costs ~1350 samples of `trio_render` a redraw.
- Cost: ~60 lines; host redraw 28 us.

## 4. The pick

**EDIT 1: A1** (rows). **EDIT 2: A2** (the response + PW). A1 is the only one that shows SYNC and RING, which is what makes
TRIO's sets different. A2 is exact for MODE / CUTOFF / RES and matches ANALOG's FLT. B2's "what comes out" is a good
idea for later (a scope that follows the knobs).

## 5. Effort, risks, open questions

- Effort: A (both pages) ~200 lines, working: **~1 day** to land with tests.
- Risks:
  - The dB maths uses 64-bit products and `__builtin_clzll` (fine on the RP2xxx; check the code size). The cutoff axis
    is 9.06 octaves wide (as `SVF_G`); above ~15 kHz the real filter differs from the curve (the warp).
  - A1's levels: 3-oscillator sets (11000) and single ones (24000) differ a lot; the picture caps the loud ones.
  - B2 (if used) calls `trio_render` from the UI on a scratch voice (read only; no statics): check beside the audio
    core.
- Open questions: should the filter curve show ENV / LFO -> FLT's range (as a shaded band)? Should A1 show the levels'
  numbers? Is C4 a good scratch note?

## 6. Implementation notes

- Code: `graph_trio1` / `graph_trio2` in `ui_pgraph.c` (helpers `tr_osc`, `tr_ratios`, `tr_pw`, `tr_exp2`, `tr_lg`,
  `tr_db`); `trio_page()` in `ui_graph.c`, dispatched in `graph_band`'s `default:`.
- Signature: `trio_page()` added to the GR_NONE exclusion (no sea redraw: static) and the hot knob term.
- No engine change (patch A and B touch only `ui_graph.c` and `ui_pgraph.c`). No floats. Locals < 300 bytes in A.
- Tests: `tests/ui_golden.txt` has no TRIO EDIT picture: **0 changed of 292**. Lint and alignment sweep: 0 findings.
  Add golden shots when landing. `-Wall -Wextra`: none in A; B has one unused helper (`tr_num`).

## Files

- `trio_a.patch` (pick, both pages), `trio_b.patch` (alternative, both pages).
- `trio_a_edit1.txt`, `trio_a_edit2.txt`, `trio_b.txt`: the shots.
- `trio_a_edit1.png`, `trio_a_edit2.png`, `trio_b_edit12.png`: the sheets (2x).
