# NOISE (engine 11): EDIT-page graphics

Today both pages (SOURCE, MOVE) show the SKIFF sea ([../img/current/noise.png](../img/current/noise.png)).

## 1. What the knobs do (eng_noise.c `noise_render`)

MODE changes two knobs' meaning (`noise_desc`): for LFSR and META, DENSITY is **LEN** and CRUSH is **CLK**.

| Page | Knob | What it does |
|---|---|---|
| SOURCE | MODE | ANALOG (white noise + random impulses), DUST (the impulses only), LFSR (a shift register clocked above the key), META (one cycle of a short register sequence per period of the key: a metallic tone). |
| | COLOR | Tilts the source: white (0) → pink (64, −3 dB/oct, Kellet's three poles) → brown (127, −6 dB/oct, a leaky integrator). Plus SHP modulation. |
| | CUTOFF | The SVF's cutoff, 30 Hz … 16 kHz (`SVF_G`, the same axis as the knob). Plus FLT, KEYTRK, DRIFT. |
| | RES | Morphs the SVF from low-pass (0) to a narrow band-pass (127): damping 2.0 → 0.1, the band-pass at `1.5 √damping` so its level holds. |
| MOVE | KEYTRK | The cutoff follows the key around C4; 127 = one semitone a semitone. |
| | DENSITY / LEN | ANALOG, DUST: impulses 1 … 2000 a second (`2^(DENS·11/127)`). LFSR: the register's length (23 … 7 bits). META: which sequence (127 … 7 steps). |
| | DRIFT | A slow random wander of the cutoff (and the clock): a new target every 0.7 … 3 s, followed with a 0.7 s lag, up to ±16 st × DRIFT²; the level dips up to −6 dB with it. |
| | CRUSH / CLK | ANALOG, DUST: after the filter, hold 1 … 16 samples and 16 … 5 bits. LFSR, META: the clock, semitones above the key. |

## 2. What a picture should tell

- SOURCE: *what the noise sounds like: its colour and the filter's shape over it, as a spectrum.*
- MOVE: *what happens over time: the hits, the crush, the register's steps; and how the cutoff moves (drift, keys).*

## 3. Candidates

### SOURCE (EDIT 1)

**A. The sound's spectrum (pick).** Real render (`noise_pick.patch`).
Across: 30 Hz … 16 kHz (the CUTOFF knob's own axis). The colour alone is a dotted line (white flat, pink −3 dB/oct,
brown −6 dB/oct; between them blended in dB). The filled curve is the colour through the SVF (`|LP + mix (1.5 √k BP −
LP)|`, exactly the engine's mix, analog response), its peak at the top (the engine makes up the level), 60 dB to the
foot. LFSR: the held steps' sinc at the clock, and lines where the register repeats (a short register at a high clock
is pitched: ARCADE's lines fall on the note's harmonics). META: the key's harmonics under the steps' sinc. Caption:
the colour / mode in words, and LOW-PASS / LP INTO BP / BAND-PASS; the cutoff's line and value.

![NOISE SOURCE, candidate A](noise_spectrum_edit1.png)
*Real render. Row 1: white, RES 0; COLOR 50 % (pink, turned: the dotted line blue); COLOR 100 % (brown); CUTOFF 217
Hz. Row 2: RES 100 % (band-pass, turned: the curve blue); DUST (RAIN); LFSR L7 at CLK 84 (ARCADE: pitched lines);
META 93 steps (METAL).*

- Pros: all four knobs visibly do what you hear; same look as ANALOG's FLT (the house style); LFSR/META show why
  they sound pitched.
- Cons: DUST looks like white noise (its spectrum *is* flat; only the caption says "random hits"; the hits are on
  MOVE). Absolute level is not shown (made up, as in the engine).
- Cost: ~130 lines; per column one `pow2_q16` and three `ux_log2u` (217 columns), plus a sine for LFSR/META. Static.

**B. The filter alone (ANALOG's FLT look).** Drawing (`../tools/drawings_grain_phys_noise.py`, cards from a real render).
Only the SVF's curve (the same response as A), the colour and MODE as words.

![NOISE SOURCE, candidate B](noise_filter_edit1_drawing.png)
*Drawing (mockup, no text). Left: COLOR just turned and nothing in the picture moves (B's weakness). Right: RES 100 %.*

- Pros: simplest; could reuse `flt_curve` almost as is.
- Cons: COLOR and MODE (half the page) do not move the picture.

### MOVE (EDIT 2)

**A. 50 ms of the output, and the cutoff over 8 s (pick).** Real render (same patch).
Top: 50 ms of the engine's own output: the graph runs `noise_render` on a voice of its own (2205 samples, min/max per
column), so the hits (DENSITY), CRUSH's hold and bits, the register's steps (LFSR) and META's pattern are the real
signal. Bottom: the cutoff over 8 s at the note, with DRIFT's wander simulated by the engine's rule (its own seed), and
KEYTRK as two dotted lines: where the cutoff sits for C2 and C6 (they meet at KEYTRK 0).

![NOISE MOVE, candidate A](noise_time_edit2.png)
*Real render. Row 1: WIND; KEYTRK 0 (turned: C2 and C6 on the note's line); DENSITY 55 % (65 hits a second); DRIFT 100
% (the wander). Row 2: CRUSH 71 % (hold 12, 8 bits); DENSITY 83 % (524 hits, filtered); LFSR CLK 84 (ARCADE); META.*

- Pros: truthful by construction (the real DSP draws the top); DENSITY and CRUSH look like they sound.
- Cons: 50 ms hides slow hits (DENSITY low: "2 hits a second" may show none; the caption gives the number). The drift
  lane is small (±31 st in 46 px), so DRIFT under ~50 % barely moves.
- Cost: ~120 lines. One redraw runs the engine for 2205 samples (~70 blocks of 32): about one block's cost × 70,
  well under a millisecond on the device, only when a value changes; the drift simulation is ~11 000 integer steps.

**B. The cutoff across the keyboard.** Real render (`noise_alt_keys.patch`).
Across: C1 … C7; up: the cutoff (30 Hz … 16 kHz). KEYTRK is the line's slope, DRIFT's reach a band around it, the
last note a dot; DENSITY / CRUSH (LEN / CLK) in words.

![NOISE MOVE, candidate B](noise_keys_edit2.png)
*Real render, the same 8 settings as A.*

- Pros: KEYTRK and DRIFT are crystal clear; cheap; no engine run.
- Cons: DENSITY and CRUSH are only words.

## 4. Pick

- SOURCE: **A** (the spectrum). Every knob moves it, and it matches ANALOG's filter picture.
- MOVE: **A** (output + cutoff over time). It is the only one where all four knobs show. B is a good fallback if the
  engine run in the UI is not wanted.

## 5. Effort, risks, open questions

- Effort: ~1-1.5 days.
- Risks:
  - MOVE runs `noise_render` from the UI on a local voice. It only reads the track's parameters, but check it is fine
    to call an engine's render from the UI core (two cores: the audio may run it at the same time on another voice;
    no shared state is touched).
  - The spectrum is the analog response (no `SVF_G` pre-warp near the top) and colours blended in dB: simplified.
  - `last_note` is in the signature (KEYTRK, LFSR/META pitch): a redraw on every note while the page is open.
- Open questions: show the level dip of DRIFT? A longer window (or a "hits a second" ruler) for slow DENSITY?

## 6. Implementation notes

- `ui_graph.c`: `graph_band` `default:` → `ENGINES[...] == &ENG_NOISE` → `cv_oy = 0;` `graph_noise_src` (page 1) or
  `graph_noise_move`.
- `graph_signature`: for NOISE add the hot knob and `last_note`.
- `ui_pgraph.c`: `ux_log2u`, `nz_ux_hz16`, `nz_ux_cut`, `nz_ux_sinc`, `graph_noise_src`, `graph_noise_move` (uses
  `noise_note_on`, `noise_render`, `noise_steps`, `isqrt32`, `NOISE_SEQ`, `N_NOISE_LONG` from eng_noise.c, same
  translation unit; `__builtin_clzll`). No floats. Stack: two `int16_t[217]` + `uint32_t[218]` on SOURCE, two
  `int16_t[216]` and a voice on MOVE (~1.7 KB / ~1.1 KB): check the UI stack.
- Tests: no golden picture shows a NOISE EDIT page today, so `tests/ui_golden.txt` does not change; add
  `S_EDIT_NOISE` (both pages) to `ui_render.c`. `ui_render`'s page/value sweep: 0 lint findings with the pick;
  ASan/UBSan clean on the shots (only the engine's own known left-shift warnings).

## Files

- `noise_pick.patch` (A + A), `noise_alt_keys.patch` (MOVE B; SOURCE as A).
- Shots: `noise_spectrum_shots.txt`, `noise_time_shots.txt`, `noise_keys_shots.txt`. Drawing: `../tools/drawings_grain_phys_noise.py`.
- Sheets: `noise_spectrum_edit1.png`, `noise_time_edit2.png`, `noise_keys_edit2.png`, `noise_filter_edit1_drawing.png`.
