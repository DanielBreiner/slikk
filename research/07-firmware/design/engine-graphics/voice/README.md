# VOICE (engine 5): EDIT-page graphics

The review (P13) and to-rethink.md count VOICE among the engines with a graphic of their own. **It has none**: both
its EDIT pages show the SKIFF sea (see `../img/current/voice.png`). The "vowel" graphic the review had in mind does
not exist; `graph_voice` in ui_pgraph.c is GLO › VOICE (polyphony and glide), a different page. So the engines without
a picture are **ten**, not nine. This folder adds VOICE with one prototype.

## 1. What the knobs do (eng_formant.c `formant_render`)

A Klatt-style formant voice: a glottal pulse into three resonators in cascade (F1 → F2 → F3, a fixed F4 at 3.3 kHz).

| Page | Knob | What it does |
|---|---|---|
| VOWEL | VOWEL | Where on the line A–E–I–O–U the formants sit (`vowel_at`: Hillenbrand's means, blended between neighbours). |
| | VOWEL2 | The vowel TALK moves to. |
| | TALK | How long the move from VOWEL to VOWEL2 takes after each note-on (eased out); OFF: no move. |
| | PITCH | Shifts all formants by ± 12 semitones (a smaller or bigger "head"), not the note. |
| TONE | BUZZ | The glottal pulse's open time (0.90 → 0.35 of the cycle) and its tilt: soft and dark → bright and buzzy. |
| | BREATH | Noise mixed in before the resonators; near the top the voicing fades out (a whisper). |
| | Q | The formants' bandwidth, × 2.5 (wide, dull) to × 0.4 (narrow, ringing). |
| | RANDOM | Each note's vowel moves towards a random vowel by this much. |

## 2. What the picture should tell

EDIT 1: "which vowel, and where it goes": the vowel line with VOWEL and VOWEL2 on it, and the spectrum's formant peaks
moving as you turn. EDIT 2: "how the throat sounds": the pulse's shape for BUZZ, the peaks' sharpness for Q, the noise
floor for BREATH, the spread for RANDOM.

## 3. Candidates

### A. The vowel line + the formant curve (pick, both pages) — real render

![VOICE prototype, 12 shots](voice_formants_edit12.png)

*Real render (`voice_formants.patch`), 2x. Row 1 and the first two of row 2: EDIT 1. Default (VOWEL 0 = A); VOWEL 0
turned (the curve in ACCENT); VOWEL 64 = I (F1 low, F2 high: the classic "ee"); PITCH −12 (all peaks lower); TALK
78 ms from A to O (the thin line is where TALK goes, the bar on the line its way); VOWEL2 turned to U. Then EDIT 2:
default; BUZZ 0 (a long, soft pulse) and 100 (a short, sharp one); BREATH 71 (the noise floor rises over the
peaks); Q 100 (narrow, tall peaks); RANDOM 55 (the band on the vowel line: how far a note's vowel may stray).*

- The curve is the cascade's real response (each resonator's analog prototype, |H| = F² / √((F² − f²)² + (fB)²),
  the same F and B `formant_render` computes from VOWEL, PITCH and Q), on a log axis 100 Hz – 5.6 kHz, −30…+42 dB.
  Integer maths (a 64-bit product and a `clz` log2), 216 columns × 3 resonators a draw.
- Simplified: key tracking (FOLOW, fixed 30/127 around C4) and F4 left out; BREATH's floor is a flat line at a height
  proportional to the knob (the real noise is shaped by the same resonators); the voicing's fade at high BREATH is not
  drawn.
- Pros: one look on both pages (matches ANALOG's FLT); every knob moves something; teaches what a vowel is.
- Cons: the 1 kHz point is not marked (add a tick); "A E I O U" letters are small.

### B. The shared fallback (the engine's own output) — real render

See [../fallback/](../fallback/): it shows the voice's wave, which says little about the vowel.

### C. A vowel chart (F1 across, F2 up) — not drawn

The phoneticians' picture: the five vowels as points, VOWEL and VOWEL2 as marks, TALK as an arrow. Clear for one who
knows it, cryptic for most players. Kept as an idea.

## 4. Pick

**A** on both pages.

## 5. Effort, risks, open questions

- Effort: ~120 lines, working: **0.5 day** to land (an axis tick, the golden).
- Risk: small. Static picture; redraws on a knob or hot-knob change only. `fmt_ratio` and `vowel_at` are the engine's
  own (unity build).
- Open: should EDIT 1 animate TALK (the peaks sliding from VOWEL to VOWEL2 after each note)? It would need a redraw per
  frame for TALK's time only.

## 6. Implementation notes

- `graph_vowel(t, c)` in ui_pgraph.c (helpers `vx_formants`, `vx_db8`, `vx_curve`, `vx_strip`); a branch in
  `graph_band`'s default before the sea; in `graph_signature` VOICE's engine pages leave the frame term and take the
  hot knob (as WHEEL and FM6).
- Golden: no golden shows a VOICE EDIT page today; add `S_EDIT_VOICE` when landing.

## Files

- `voice_formants.patch` — the prototype (firmware/src/ui_pgraph.c, ui_graph.c).
- `voice_shots.txt` — the shots (`../tools/proto.py`).
- `voice_formants_edit12.png` — the sheet above.
