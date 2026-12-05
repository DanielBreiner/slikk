# LOFI: EDIT page graphics

Engine index 3, `firmware/src/eng_lofi.c`. Today both EDIT pages show the SKIFF sea. Two prototypes were built in the
firmware (A and B). Every picture below is a **real render** (the prototype in the firmware, rendered with
`tools/proto.py`); there are no drawings. Blue (T_ACCENT) is the knob just turned.

## 1. What the knobs do (from the DSP)

EDIT 1 (title CHIP), all in `lofi_render` unless said:

- **CHIP** (E0): 4BIT (the wave rounded to 16 levels), 4B/2 (4 bit, each sample held one more), 8BIT (256 levels),
  1BIT (rounded to one bit: in fact 3 levels, -1 / 0 / +1, as the rounding makes them), STEP (a chip of the NES kind:
  the triangle a 32-step staircase, the pulse 12.5 / 25 / 50 / 75 %, and CRUSH becomes a stepped volume envelope,
  `lofi_amp`).
- **WAVE** (E1): PLS, TRI, SAW, NOIS (a 15-bit LFSR, a new bit once a cycle: pitched; every sample on 1BIT), WRAM
  (16 tables of 32 4-bit samples).
- **DUTY** (E2): the pulse width, 12.5 / 25 / 37.5 / 50 % (DUTY / 32). On WRAM it picks the table (DUTY / 8, shown as
  WAV# with its name, `lofi_desc`).
- **CRUSH** (E3): each sample held 1 + CRUSH / 8 samples (a lower sample rate); above 64 a 4-bit cut too (only shows on
  8BIT). On STEP it is the envelope DCY: CONST, D0..D15 (one 15-step fall, a step every period + 1 frames of 240 Hz),
  L1..L15 (falls and starts again).

EDIT 2 (title MOTION), per control tick (CTL = 32 samples, ~1378 a second):

- **SWEEP** (E4): the pitch falls SWEEP / 8 sixteenths of a semitone a tick from the note-on, until 256 semitones down.
  Below 8 it does nothing. It is fast: SWEEP 24 % is -129 semitones in 0.5 s.
- **VIBRATO** (E5): a 5.4 Hz sine on the pitch, up to +-27 cents at 127.
- **ARP** (E6): OFF, OCT (+0 +12 +0), MAJ (+0 +4 +7), MIN (+0 +3 +7), a step every 28 ticks (~49 Hz).
- **TONE** (E7): a one-pole low-pass (`lpk = 3000 + TONE x 256`): open at 127, ~670 Hz at 0. ENV / LFO -> FLT add to it.

## 2. What the pictures should tell

- EDIT 1: the chip's wave as it is made: the steps of the bits, the hold of CRUSH, the pulse width or the table; for
  STEP the volume staircase.
- EDIT 2: how each knob moves the pitch over the start of a note; how TONE rounds the wave.

## 3. Candidates

### A1 (EDIT 1): two cycles out of the engine — real render, PICK

Two cycles of C4 from `lofi_render` itself (a scratch voice, the track's knobs; SWEEP, VIBRATO and ARP held at their
start). The clean wave thin behind (no bits, no hold); the chip's levels as dotted guides; the picture fits the wave's
height. Caption: wave, duty, bits, hold. STEP: the volume over 1 s under it (DCY's name at the right).

![LOFI A, EDIT 1](lofi_a_edit1.png)

*Real render. Top row: PULSE LD (PLS 25 %); TRI 4 bits (WAVE turned); SAW with CRUSH 79 % (HOLD 13); SAW 8BIT (CHIP
turned). Bottom row: TRI 1BIT (three levels); PLS 12 % (DUTY turned); WRAM VOXA; STEP PLS 25 % with DCY D7 (the
volume staircase).*

- Pros: truthful by construction (the engine renders it); each knob changes what you see; looks like a chip.
- Cons: TONE (page 2) is in it, so a low TONE rounds the steps (the foot says `TONE 100 % IN`). The whole wave lights
  when any knob turns (no smaller part to light).
- Cost: ~130 lines; renders ~340 samples (two cycles + one to settle) through `lofi_render` each redraw, in 32-sample
  blocks. Host redraw 22 us (ANALOG's OSC 22 us). Stack: `int16_t y[400]` + a `voice_t` (~1 KB).

### B1 (EDIT 1): one cycle on the chip's grid — real render

One cycle, large: the levels as solid lines, CRUSH's holds as ticks along the foot, the clean wave behind.

![LOFI B](lofi_b_edit12.png)

*Real render. Top row (EDIT 1): PULSE LD; TRI with CRUSH 47 % (HOLD 8, ticks lit); SAW 4B/2 (CHIP turned: the 16
levels lit); WRAM SINE. Bottom row is B2 (below).*

- Pros: the grid explains "bits" and "hold" literally.
- Cons: one cycle hides the hold's link to the pitch; the grid is busy at 8 bits (none drawn); less "sound" than A1.
- Cost: ~70 lines; the same render call.

### A2 (EDIT 2): a lane a knob, then TONE — real render, PICK

SWEEP: the pitch fall over 0.5 s (the lane's height = the whole 256 semitones; the drop in semitones under the name).
VIBRATO: the sine (+-30 cents over the lane). ARP: its steps (+12 semitones over the lane). TONE: two cycles of C4 out of
`lofi_render` (TONE in) over the clean wave. A lane is dim when its knob is 0.

![LOFI A, EDIT 2](lofi_a_edit2.png)

*Real render. Top row: PULSE LD (VIBRATO 16 %); SWEEP 24 % (-129 ST); SWEEP 100 % (down to the floor, -256 ST, in
~0.2 s); VIBRATO 100 %. Bottom row: ARP MAJ; ARP OCT; TONE 0 (the pulse rounded); TONE 47 % on a SAW.*

- Pros: every knob has its own lane with a fitting scale, so even VIBRATO's +-27 cents shows.
- Cons: four small lanes; each lane has its own scale (the words say them). TONE's lane is a wave, not a time line.
- Cost: ~90 lines; ~690 ticks walked for SWEEP, 165 px x 3 lanes, and the same render as A1 for TONE.

### B2 (EDIT 2): the pitch as one line — real render

SWEEP + ARP + VIBRATO summed into one pitch line over 0.5 s (+12 .. -24 semitones), TONE in words.

*See the bottom row of the B sheet above: PULSE LD (flat); SWEEP 8 %; VIBRATO 100 % + ARP MAJ; all three.*

- Pros: one honest picture of the pitch, as you hear it.
- Cons: VIBRATO is invisible on a semitone scale (+-27 cents is under 1 px); TONE has no picture. This is why A2 has
  lanes.
- Cost: ~45 lines.

## 4. The pick

**EDIT 1: A1** (two cycles out of the engine). **EDIT 2: A2** (lanes + TONE). A1 is the chip's sound as it really is,
every EDIT 1 knob changes it, and it matches ANALOG's OSC. A2 gives each MOTION knob a picture at a scale where it shows.

## 5. Effort, risks, open questions

- Effort: A (both pages) ~235 lines, working: **~1 day** to land with tests and a look at the device's stack and time.
- Risks:
  - The UI calls `lofi_render` / `lofi_note_on` on a scratch voice with the live track (read only: `lofi_render` only
    reads `t->p`; no statics). Safe on the host; check it is safe beside the audio core on the device.
  - CPU on the device: ~340 samples of `lofi_render` per redraw (only when a knob or the page changes). Probably well
    under 1 ms; measure.
  - Stack: ~1 KB of locals in `graph_lofi1`/`graph_lofi2` (`int16_t y[400]`). If the UI stack is tight, draw from the
    32-sample blocks directly (two passes: find the height, then draw) or make the buffer static.
  - The pitch lanes are computed from the same formulas as `lofi_render` (not by running it); they must follow if the
    DSP changes. The track LFO's vibrato (through `m->pitch16`) is left out.
- Open questions: should EDIT 1 show the wave before TONE (it would need a `lofi_render` flag or a split of its sample
  step)? Is 0.5 s the right window for SWEEP (fast values are over in 0.1 s)? Should the scratch note be the last note
  played instead of C4?

## 6. Implementation notes

- Code: `graph_lofi1` / `graph_lofi2` in `ui_pgraph.c` (helpers `lf_render`, `lf_clean`, `lf_cyc`); `lofi_page()` in
  `ui_graph.c`, dispatched in `graph_band`'s `default:`.
- Signature: `lofi_page()` added to the GR_NONE exclusion (no sea redraw: static) and the hot knob term.
- No engine change (patch A and B touch only `ui_graph.c` and `ui_pgraph.c`). No floats.
- Tests: `tests/ui_golden.txt` has no LOFI EDIT picture: **0 changed of 292**. Lint and alignment sweep: 0 findings.
  Add golden shots when landing. `-Wall -Wextra`: no warnings in the new code.

## Files

- `lofi_a.patch` (pick, both pages), `lofi_b.patch` (alternative, both pages).
- `lofi_a_edit1.txt`, `lofi_a_edit2.txt`, `lofi_b.txt`: the shots.
- `lofi_a_edit1.png`, `lofi_a_edit2.png`, `lofi_b_edit12.png`: the sheets (2x).
