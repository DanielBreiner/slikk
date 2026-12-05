# PHYS (engine 9): EDIT-page graphics

Today both pages (BODY, EXCITE) show the SKIFF sea ([../img/current/phys.png](../img/current/phys.png)).

## 1. What the knobs do (eng_phys.c `phys_render`, phys_dsp.c, phys_symp.c)

MODEL changes what some knobs are (`phys_desc`): MEMB calls STRUCT **HARM** and BOW **BEND**; SYMP calls STRUCT
**CHRD**, POS **SYMP** and BOW **BUZZ**.

| Page | Knob | What it does |
|---|---|---|
| BODY | MODEL | MODAL (12 band-pass modes of a bar), STRNG (Karplus-Strong string), MEMB (10 modes of a drum head), SYMP (a string + 3 sympathetic strings). |
| | STRUCT | MODAL: stretches the modes (`px_stiff`: below 0.25 compressed, ~harmonic at 0.25-0.3, above more and more inharmonic; `NthHarmonicCompensation(3)` keeps the 3rd mode near the note, so stiff settings put the first modes *below* the note). STRNG: below ~0.24 a curved bridge (buzz), above ~0.26 dispersion (stiff, piano-like) (`px_string_block`, `nl`). MEMB HARM: blends an ideal head's mode ratios into a loaded head's (`PX_MEMB_IDEAL/LOADED`). SYMP CHRD: the 3 strings' tuning (OCT 5TH … ROOT, `phys_symp_pitches`). |
| | BRIGHT | MODAL/MEMB: the strike's low-pass (`px_modal_exciter`: `2 × note × 2^(5 (b(2-b) - 0.5))`) and how long the high modes ring (each mode's Q × `b(2-b)·0.85 + 0.15`, `px_modal_q`). STRNG/SYMP: the burst's low-pass and the loop filter (+24 b semitones). Plus FLT modulation. |
| | DAMP | MODAL/MEMB: Q = `500 · 2^(13.3 d)` → T60 ≈ 2.2 Q / f (`px_modal_q`). STRNG: the loop's one-pole at `12 + 60 d² + 24 b` semitones above the note; from 95 % it rings forever. |
| EXCITE | POS | MODAL: mode amplitudes `cos(2π pos i)`, pos 0..1/4 (end … middle). STRNG: a comb on the burst, pos/2 of a period (the pluck point), 0 = no place. MEMB: centre (only round modes) → rim (`w[m]`). SYMP **SYMP**: how much the strings take from the main one. |
| | ACCENT | At full velocity (scaled by velocity): brighter and longer (b, d + acc/4 of the rest), louder strike (`(0.12 + 0.08 a)(1 - d/2)`). |
| | BOW | MODAL/STRNG: > 0 sustains by Dust (random hits), level BOW, density by BRIGHT (b⁴). MEMB **BEND**: pitch falls up to 12 st after the strike (×0.98 a 32-sample block, ~36 ms). SYMP **BUZZ**: the curved bridge (STRC 0.25 → 0). |
| | EXCITE | How much of the exciter itself (mallet, pick) is mixed into the output. |

## 2. What a picture should tell

- BODY: *what the body rings with: which partials (pitches), how loud, how long.* The four knobs are all about that.
- EXCITE: *how and where it is hit.*

## 3. Candidates

`px_ux` works out the partials as the DSP sets them up, at the last note and ACCENT at full velocity: the ratios
(MODAL's stretch and compensation, MEMB's blend, the string's harmonics), the level at the strike (MODAL: |cos| ×
the band-pass's gain, which grows with f, × the strike's low-pass; MEMB: `w(m) / ratio`; string: the burst's low-pass ×
the pluck's comb), the T60 (MODAL/MEMB from Q; string from the loop filter's loss at each harmonic; SYMP's strings:
`70 ms × 2^(8 lfd)`). It simplifies: the string's dispersion stretch is approximate, the curved bridge is a word
(BUZZ), levels are relative.

### BODY (EDIT 1)

**A. Ring times (pick).** Real render (`phys_pick.patch`).
Each partial a bar at its pitch (up: ¼ … 16 × the note, log) as long as it rings (across: T60, log time, 20 ms … 40 s),
as bright as it is loud at the strike; the last third fades. SYMP's three strings are grey bars. BOWED (sustained) bars
run to the edge. The knob just turned: STRUCT the pitch marks, BRIGHT the bars, DAMP the bar ends.

![PHYS BODY, candidate A](phys_decay_edit1.png)
*Real render. Row 1: BELL TREE (MODAL); STRUCT 91 % (MARIMBA-like: the modes spread out, two fall below the note);
BRIGHT 8 % (dark: the high modes quiet and short); DAMP 39 % (all short). Row 2: STRNG (MODEL turned); STRNG STRUCT 8 %
(BUZZ); MEMB (HAND DRUM, HARM 88 %); SYMP (DRONE STRING, CHRD ROOT: grey strings at C3, G3, C4).*

- Pros: shows all four knobs at once and how they differ (STRUCT moves the bars up and down, BRIGHT changes the top
  bars, DAMP every bar's length). Works for all four models.
- Cons: dense for STRNG (12 harmonics close at the top). Log time is new for a player ("10 S" is far right).
- Cost: `px_ux` ~150 lines (shared with B), the page ~50; ~12 64-bit divisions, ~30 rects. Static between turns.

**B. Spectrum: at the strike and 1 s later.** Real render (`phys_alt_spectrum.patch`).
Each partial a column at its pitch (across, ¼ … 16 × the note): the outline as loud as at the strike, the fill as loud
as 1 s later (`2^(-10 / T60 s)`).

![PHYS BODY, candidate B](phys_spectrum_edit1.png)
*Real render, the same 8 settings as A.*

- Pros: the classic spectrum look; levels are easier to compare than A's shades.
- Cons: decay is only one moment (1 s): short sounds (DAMP 39 %) look empty, long ones all full. DAMP's effect is
  less clear than in A.

### EXCITE (EDIT 2)

**A. The body, where it is hit, and the hit (pick).** Real render (same patch).
Top: the body (MODAL a bar, the mark from its end to its middle; STRNG a string pulled at the pluck point; MEMB a head
seen from above, centre to rim; SYMP the string with three under it, dimmer with less SYMP, BUZZ a curved bridge).
Bottom: the hit over 40 ms as the exciter makes it: the strike (an impulse through the low-pass: wider when darker,
taller with ACCENT), the pluck (a noise burst one period long, less its copy POS/2 periods later), bowed (Dust's random
hits, denser with BRIGHT); MEMB adds BEND's pitch fall. Top right: EXCITE %.

![PHYS EXCITE, candidate A](phys_hit_edit2.png)
*Real render. Row 1: BELL TREE; POS 98 % (the middle of the bar); BOW 71 % (random hits); STRNG POS 31 %. Row 2:
ACCENT 16 % (a small burst); MEMB BEND 31 % (pitch falls 3 st); MEMB at the rim, EXCITE 71 %; SYMP.*

- Pros: each model gets its own body; POS is a place you can see; BOW changes the hit from one click to a stream.
- Cons: the 40 ms strike is a thin spike (truthful: it is a click). EXCITE is only a number. The bar's "end … middle"
  is my reading of `cos(2π pos i)` (a free bar's modes), not stated in the code.
- Cost: ~110 lines; the bowed case draws up to ~1764 random tests and ~50 rects; the burst up to 1764 points (a line
  each, could be per column). Static.

**B. Where it is hit → which partials it lets through.** Drawing (`../tools/drawings_grain_phys_noise.py`, cards from a real render).
The body with the strike point, and under it 12 bars: what the place does to each partial (MODAL `|cos(2π pos i)|`,
the string's comb `|sin(π k pos / 2)|`).

![PHYS EXCITE, candidate B](phys_partials_edit2_drawing.png)
*Drawing (mockup, no text). MODAL POS 9 % and 98 % (every second mode gone); STRNG POS 31 % and 79 %.*

- Pros: shows the *effect* of POS exactly; easy to read.
- Cons: only POS moves it; ACCENT, BOW, EXCITE need words. It repeats what BODY A already shows as brightness.

## 4. Pick

- BODY: **A** (ring times). It is the one picture where all four knobs visibly do different things.
- EXCITE: **A** (body + hit). The page is about the hit; B explains POS better but leaves three knobs out. A good later
  step: add B's partial bars small under A's body.

## 5. Effort, risks, open questions

- Effort: ~1.5-2 days (tidy; check the level model; golden).
- Risks / to check:
  - The level model (band-pass gain ∝ f) is my reading of the SVF; it makes MODAL's high modes loud at the strike.
    Check against `tests/phys_ref.cpp` or a measured spectrum before landing.
  - The string's dispersion stretch is approximate (`k³ · nl · 33/65536`); the curved bridge is only a word.
  - `last_note` is in the signature: the panel redraws on every note played while the page is open (cheap; or
    quantize to the zone/octave).
- Open questions: show ACCENT at full velocity (as now) or at the last velocity? Show the SYMP strings' harmonics too?

## 6. Implementation notes

- `ui_graph.c`: `graph_band` `default:` → `ENGINES[...] == &ENG_PHYS` → `cv_oy = 0;` `graph_phys_body` (page 1) or
  `graph_phys_excite`.
- `graph_signature`: for PHYS add the hot knob and `last_note`.
- `ui_pgraph.c`: `px_ux_t`, `ux_log2q`, `ux_lp2`, `px_ux` (uses `px_stiff`, `px_modal_q`, `px_exp2`, `px_sin`,
  `px_isqrt64`, `PX_MEMB_*`, `PHYS_CHORDS`, `PHYS_DETUNE` from phys_dsp.c / eng_phys.c: same translation unit),
  `px_ux_y`, `px_ux_tx`, `graph_phys_body`, `pg_bump` (also in the GRAIN prototype: keep one), `graph_phys_excite`.
  No floats.
- Tests: `tests/ui_golden.txt` `SKIFF_edit_phys` changes (EDIT 1). `ui_render`'s page/value sweep: 0 lint findings
  with the pick; ASan/UBSan clean on the shots. A host test could compare `px_ux`'s ratios with `px_modal_block`'s
  mode frequencies (they are the same maths).

## Files

- `phys_pick.patch` (A + A), `phys_alt_spectrum.patch` (BODY B; EXCITE as A).
- Shots: `phys_decay_shots.txt`, `phys_hit_shots.txt`, `phys_spectrum_shots.txt`. Drawing: `../tools/drawings_grain_phys_noise.py`.
- Sheets: `phys_decay_edit1.png`, `phys_hit_edit2.png`, `phys_spectrum_edit1.png`, `phys_partials_edit2_drawing.png`.
