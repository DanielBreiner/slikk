# Engine graphics: a picture for every engine's EDIT pages

First version, 2026-12-05. The review's P13 ([ui-review-2026-12.md](../../ui-review-2026-12.md)) and
[to-rethink.md](../../to-rethink.md) ("Engine graphics"). For the owner to review; nothing here is in the firmware.

**In short.** Ten engines (not nine: VOICE has none either) show the SKIFF sea on their EDIT pages. For each one this
folder has: what its knobs really do (read from the DSP), two or more candidate pictures per page, **a working
prototype in the firmware for the pick of both pages** (a `.patch`, real renders from the host renderer), and a pick.
The picks follow one style (ANALOG's OSC and FLT), light the turned knob's part in ACCENT, and are drawn from the
engine's own maths or the engine's own code. Landing all ten is about **10-12 days**. Suggested order: the groundwork,
then the engines of the default project (DRUM, LOFI) and the cheap ones (PHASE, TRIO, VOICE), then DRUM-X, SLICE and
NOISE, then GRAIN and PHYS.

![All picks at a glance](img/overview.png)

*Real renders. Each row one engine: today's EDIT 1, the pick's EDIT 1, today's EDIT 2, the pick's EDIT 2 (the
prototypes' first shot; some at other knob values than today's). Rows: PHASE, LOFI, TRIO, GRAIN, PHYS, DRUM, NOISE,
SLICE, DRUM-X, VOICE. Made by `tools/overview.py`.*

Contents: [1 Problem](#1-the-problem) · [2 Motivation and principles](#2-motivation-and-principles) ·
[3 The engines](#3-the-engines) · [4 Global options](#4-global-options) · [5 Plan](#5-plan-priorities-effort-risks) ·
[6 Open questions](#6-open-questions-for-the-owner) · [7 Implementation sketch](#7-implementation-sketch) ·
[8 Files and how to redo the pictures](#8-files-and-how-to-redo-the-pictures)

---

## 1. The problem

The screen is 240 x 240: the header, four knob cards, and a panel below (~137 px high) that shows what the knobs do.
On an engine's EDIT pages (EDIT 1 and EDIT 2, four knobs each) four engines were said to draw their own picture:
ANALOG (the wave; the filter curve), WHEEL (the drawbars), FM6 (the operators and the algorithm), VOICE (a vowel).
The others fall through `graph_band`'s `default:` to `graph_scope()`, which draws **the SKIFF sea**: the logo's
sea of steps, each column lit to the tracks' levels, a skiff riding the swell. On a quiet page it is a grey grid.

![The engines without a picture, both EDIT pages each](img/current/bare.png)

*Real render (screen library, today). Pairs left to right, top to bottom: PHASE (6.2.1, 6.16.1), LOFI (6.3.1,
6.17.1), TRIO (6.6.1, 6.20.1), GRAIN (6.8.1, 6.22.1), PHYS (6.9.1, 6.23.1), DRUM (6.10.1, 6.24.1), NOISE (6.11.1,
6.25.1), SLICE (6.13.1, 6.27.1), DRUM-X (6.14.1, 6.28.1). The numbers are the review's (tools/screens/numbers.tsv).*

![The engines with a picture: the quality bar](img/current/good.png)

*Real render, today. ANALOG EDIT 1 and 2 (the wave with DETUNE's second one; the low-pass curve with the cutoff
named), WHEEL EDIT 1 and 2 (the nine drawbars), FM6 EDIT 1 and 2 (the algorithm's operators and routes), and
**VOICE EDIT 1 and 2: the sea**.*

**Finding: VOICE has no graphic.** P13 and to-rethink.md count VOICE among the four with one ("vowel"). In the
firmware `graph_voice` is GLO › VOICE (the polyphony and glide page), not the VOICE engine; the VOICE engine's pages
fall to the sea like the others (6.5.1, 6.19.1 above). So the task covers **ten engines**; VOICE is designed here too
([voice/](voice/)). (SAMPLE draws its waveform once it is decoded; it is out of scope.)

Per engine, today (EDIT 1, EDIT 2, HOME; real renders, 2x):
[phase](img/current/phase.png) · [lofi](img/current/lofi.png) · [trio](img/current/trio.png) ·
[grain](img/current/grain.png) · [phys](img/current/phys.png) · [drum](img/current/drum.png) ·
[noise](img/current/noise.png) · [slice](img/current/slice.png) · [drum_x](img/current/drum_x.png) ·
[voice](img/current/voice.png); the good ones: [analog](img/current/analog.png) · [wheel](img/current/wheel.png) ·
[fm6](img/current/fm6.png).

What is wrong with the sea on these pages:
- It says nothing about the knob turned. Turning DCW, DENSITY or DECAY changes nothing on the panel; the only feedback
  is the card's number.
- Two tiers: half the engines explain themselves, half don't. A player who learned ANALOG's filter from its curve
  gets nothing on NOISE's filter, which works the same way.
- It costs more than a picture. A page with the sea redraws the panel every other frame (`graph_signature` mixes in
  `ui.frame / 2`); a static picture redraws only when a knob, the hot knob or the note changes.
- The sea is the logo: on HOME (the scope) it belongs; as the filler of a page it reads as "nothing to see".

## 2. Motivation and principles

What a player should get from the panel when turning a knob: **where the turn lands in the sound**, at a glance,
without reading. The cards already give the number; the picture gives the shape behind it (how bright, how long, how
far apart, which way).

Principles (all picks follow them; the prototypes were made against [tools/BRIEF.md](tools/BRIEF.md)):

1. **One picture per page.** Each EDIT page gets one drawing in which all four of its knobs show. Not four little
   widgets. If a knob cannot be shown truthfully it gets words (a caption such as "LOW-PASS 1.5 KHZ"), not a fake
   shape.
2. **The turned knob is highlighted.** The part of the picture the knob just turned changes is drawn in ACCENT (the
   card's blue), as WHEEL lights its bars. When no knob is hot the picture is in the track's colour. This is the same
   rule on every engine (`ui.hot_t` / `ui.hot_col`).
3. **Truthful, not decorative.** Every curve comes from the engine's own maths (the same formulas and tables) or from
   running the engine's own code on a scratch voice. Each engine's README lists what is simplified (usually: the
   modulation, the ADSR, key tracking).
4. **Readable at a glance.** Few elements, big shapes, one caption top left (what is shown, or the hot knob's effect
   in words), axis words bottom in DIM. No legends to decode.
5. **The existing look.** ANALOG's OSC and FLT are the model: a thick line (3 px) in the track's colour over a fill
   `ux_mix(c, T_SURF, 75)`, the second / "where it goes" line thin in MID, grid lines in LINE, text in the S font,
   x 12..228. Only gfx.c's `cv_*` primitives and ui_pgraph.c's `pg_*` helpers; no new assets, no floats.
6. **Cheap.** A picture redraws on a change only. The work per redraw is bounded (a few hundred lines; offline
   renders of the engine bounded in samples, cached where they would be heavy).

## 3. The engines

One section each: the knobs in a line or two, the candidates (✓ = the pick), and a link to the engine's own README
with the details (the knobs from the DSP with the functions cited, every candidate's images with captions, pros and
cons, cost, risks, open questions, implementation notes). All images below are **real renders** of the prototypes
(the host renderer, `tests/ui_render.c`), 2x, unless marked **drawing**.

### 3.1 PHASE (phase distortion) — [phase/](phase/README.md)

Knobs. EDIT 1 PHASE: **WAVE** (8 shapes: 5 bent-phase cosines, 3 "resonance" waves), **WAVE2** (every other cycle),
**DCW** (how much the phase is bent; 0 = a cosine), **ENV** (adds the amp envelope to DCW). EDIT 2 LINE: **DETUNE**
(a second line, cents up), **LINE** (MIX or RING), **SUB** (a sine an octave down), **FOLD** (a sine wavefolder).

Candidates.
- ✓ **A1 EDIT 1: the bent phase + two cycles.** Left, the phase transfer (straight = no bend); right, two cycles
  (WAVE, then WAVE2) at DCW, a thin line at DCW + ENV (the envelope's peak). Shows *why* PHASE sounds the way it does.
- B1 EDIT 1: DCW over the note, the wave at four moments (the best picture of ENV).
- ✓ **A2 EDIT 2: FOLD's curve + the voice over two cycles** (line 2 mixed or ringed, the fold, SUB).
- B2 EDIT 2: the voice's parts in rows.

![PHASE A1](phase/phase_a_edit1.png)

*Real render, A1 (EDIT 1): default; DCW 0 (a plain cosine) and 79 turned; ENV turned; WAVE2 DSIN, WAVE PLS, the
RESO waves (core and window).*

![PHASE A2](phase/phase_a_edit2.png) ![PHASE B](phase/phase_b_edit12.png)

*Real renders: A2 (EDIT 2) at several DETUNE / LINE / SUB / FOLD values; B1 and B2 (the alternatives).*

Pick: A1 + A2. ~190 lines; **0.5-1 day**. Risk: the prototype shares the bend code with the audio (bit-identical
audio, ±3-5 % host instructions); land a UI-only copy instead.

### 3.2 LOFI (chip voices) — [lofi/](lofi/README.md)

Knobs. EDIT 1 CHIP: **CHIP** (4BIT, 4B/2, 8BIT, 1BIT, STEP: the rounding and the NES-like set), **WAVE** (PLS TRI
SAW NOIS WRAM), **DUTY** (12.5-50 %, or WRAM's table), **CRUSH** (sample hold; on STEP a stepped volume envelope).
EDIT 2 MOTION: **SWEEP** (the pitch falls from the note-on), **VIBRATO** (5.4 Hz, ±27 ct), **ARP** (OCT MAJ MIN,
~49 Hz), **TONE** (a one-pole low-pass).

Candidates.
- ✓ **A1 EDIT 1: two cycles out of the engine** (`lofi_render` on a scratch voice), the clean wave behind, the chip's
  levels as dotted guides; with STEP, the DCY volume steps under it.
- B1 EDIT 1: one cycle on the chip's grid of levels and holds.
- ✓ **A2 EDIT 2: a lane per knob over the note's first 0.5 s** (SWEEP's fall, VIBRATO's cents, ARP's steps) and a
  TONE lane (the wave before and after).
- B2 EDIT 2: the pitch as one line (shows that vibrato is invisible on a semitone scale: rejected).

![LOFI A1](lofi/lofi_a_edit1.png) ![LOFI A2](lofi/lofi_a_edit2.png) ![LOFI B](lofi/lofi_b_edit12.png)

*Real renders: A1 (EDIT 1) across CHIP, WAVE, DUTY, CRUSH; A2 (EDIT 2) across SWEEP, VIBRATO, ARP, TONE; B1 and B2.*

Pick: A1 + A2. ~235 lines; **~1 day**. Risk: calls the engine's render from the UI (read-only, no statics; check on
the device); ~1 KB stack.

### 3.3 TRIO (three oscillators) — [trio/](trio/README.md)

Knobs. EDIT 1 OSC: **WAVE** (16 sets of three waves with levels, SYNC and RING links), **PITCH2 / PITCH3** (±24 st),
**DETUNE** (osc 2 up, osc 3 down). EDIT 2 TONE: **MODE** (LP BP HP NOTCH), **CUTOFF**, **RES** (up to +12 dB, never
self-oscillating), **PW**.

Candidates.
- ✓ **A1 EDIT 1: the three oscillators in rows** over two cycles of osc 1, each at its real pitch ratio and level;
  SYNC's restarts dotted, RING drawn as osc 1 flipped.
- B1 EDIT 1: the summed wave + a pitch ladder.
- ✓ **A2 EDIT 2: the filter's true response** for the mode (ANALOG's FLT look), a small PW pulse top right (dim when
  the set has no pulse).
- B2 EDIT 2: what comes out (`trio_render` at C3 over the unfiltered sum).

![TRIO A1](trio/trio_a_edit1.png) ![TRIO A2](trio/trio_a_edit2.png) ![TRIO B](trio/trio_b_edit12.png)

*Real renders: A1, A2, and B1 + B2.*

Pick: A1 + A2. ~200 lines; **~1 day**. Risk: low (pure maths; 64-bit products).

### 3.4 GRAIN (granular) — [grain/](grain/README.md)

Knobs. EDIT 1 GRAIN: **SOURCE** (a sample set or user slot), **POS** (where grains start), **SIZE** (10-390 ms, Hann
window), **DENSITY** (1-98 grains a second, capped by the pool). EDIT 2 SPRAY: **PITCH** (±24 st), **SPREAD** (start
scatter, interval jitter), **RANDOM** (detune, share of reversed grains), **TONE** (a low-pass).

Candidates.
- ✓ **A EDIT 1: the sample's waveform** (SAMPLE's decoded cache) with POS as a line and one grain's window SIZE long,
  and under it one second of grains as the engine starts them (DENSITY, jitter and the caps at once).
- B EDIT 1: the same with a plain bar instead of the waveform (no decoding).
- ✓ **A EDIT 2: a cloud of 20 grains** placed by `gr_spawn`'s maths: across = where each reads, up = its pitch,
  reversed ones point left; TONE in words.
- B EDIT 2: rulers (**drawing**).

![GRAIN A EDIT 1](grain/grain_wave_edit1.png) ![GRAIN A EDIT 2](grain/grain_cloud_edit2.png)

*Real renders: A on EDIT 1 and EDIT 2.* Alternatives: [the bar (real render)](grain/grain_bar_edit1.png),
[the rulers (drawing)](grain/grain_ruler_edit2_drawing.png).

Pick: A + A. **~1 day**. Risks: up to ~700 thin lines at high DENSITY (thin it out); a golden hash changed on the
SAMPLES page in the prototype run (cause not found: check before landing).

### 3.5 PHYS (physical models) — [phys/](phys/README.md)

Knobs. EDIT 1 BODY: **MODEL** (MODAL bar, STRNG string, MEMB drum head, SYMP string + 3 sympathetic), **STRUCT**
(how the partials are spread; per model HARM / CHRD), **BRIGHT** (the strike's low-pass, how long the high partials
ring), **DAMP** (how long everything rings). EDIT 2 EXCITE: **POS** (where it is struck), **ACCENT**, **BOW** (sustain
by random hits; MEMB's BEND, SYMP's BUZZ), **EXCITE** (how much of the mallet itself is heard).

Candidates.
- ✓ **A BODY: ring times.** Each partial a bar at its pitch (¼ to 16 × the note), as long as it rings (log time), as
  bright as it is loud, from the DSP's maths for all four models. The one picture where all four knobs differ.
- B BODY: the spectrum at the strike and 1 s later.
- ✓ **A EXCITE: the body with the strike point** (bar, string, drum head, SYMP's strings) and the hit's first 40 ms.
- B EXCITE: which partials the strike position lets through (**drawing**).

![PHYS A BODY](phys/phys_decay_edit1.png) ![PHYS A EXCITE](phys/phys_hit_edit2.png)

*Real renders: A on BODY (MODAL with STRUCT, BRIGHT, DAMP turned; STRNG; MEMB; SYMP) and A on EXCITE.*
Alternatives: [the spectrum (real render)](phys/phys_spectrum_edit1.png),
[the partials by position (drawing)](phys/phys_partials_edit2_drawing.png).

Pick: A + A. **1.5-2 days**. Risk: the level model (MODAL's high partials loud at the strike) must be checked
against `tests/phys_ref.cpp`; the string's stiffness is approximate.

### 3.6 DRUM (the 8-lane kit) — [drum/](drum/README.md)

Every EDIT knob is per kit (it moves every lane); the panel shows the **lane last struck**, as EDIT › LANES.
Knobs. EDIT 1 KIT: **KIT** (STD, the model kits, user sample kits), **PITCH** (±12 st), **TONE** (each drum's own
colour), **DECAY**. EDIT 2 HIT: **SNAP** (each drum's "extra": the kick's drive, the snare's noise, the clap's spread
…), **ACCENT**, **KICK** (PUNCH or ROUND), **DRIVE**.

Candidates.
- ✓ **A: the hit** (both pages), rendered by the voice's own code (`dv_setup` / `dv_run`, then DRIVE as in
  `drum_render`), under a row of the 8 lane tiles, the pitch in Hz. EDIT 1 the whole hit; EDIT 2 its first 50 ms over
  the plain hit (no accent, no drive), with SNAP's meaning on this lane in words.
- B EDIT 1: the kit's eight decays (8 rows over 1 s).
- C: the kick's pitch drop (described, not built).

![DRUM A EDIT 1](drum/drum_hit_kit.png) ![DRUM A EDIT 2](drum/drum_hit_hit.png)

*Real renders: A on KIT (KICK at DECAY 87, PITCH +6.8, a model kit; SNARE with TONE turned; CLAP; OP HAT with DECAY
16) and on HIT.* Alternative: [eight decays (real render)](drum/drum_lanes_kit.png).

Pick: A on both pages. **1.5-2 days, shared with DRUM-X.** Risks: 1-3 ms a redraw on the device (estimate);
`lane_follow()` must move out of `graph_signature`; a user kit shows only text for now.

### 3.7 NOISE (noise source + filter) — [noise/](noise/README.md)

Knobs. EDIT 1 SOURCE: **MODE** (ANALOG, DUST, LFSR, META), **COLOR** (white → pink → brown), **CUTOFF**, **RES** (low-
pass morphing into a narrow band-pass). EDIT 2 MOVE: **KEYTRK**, **DENSITY** (impulses a second; LFSR / META: LEN),
**DRIFT** (a slow random wander of the cutoff), **CRUSH** (hold and bits; LFSR / META: CLK).

Candidates.
- ✓ **A SOURCE: the spectrum** on the CUTOFF knob's own axis: COLOR as a dotted tilt, the filled curve that colour
  through the engine's exact LP-to-BP mix; LFSR and META show their pitched lines.
- B SOURCE: the filter alone (**drawing**).
- ✓ **A MOVE: 50 ms of the engine's real output** (hits, crush, register steps) over the cutoff across 8 s with
  DRIFT's wander and KEYTRK's C2 / C6 lines.
- B MOVE: the cutoff across the keyboard.

![NOISE A SOURCE](noise/noise_spectrum_edit1.png) ![NOISE A MOVE](noise/noise_time_edit2.png)

*Real renders: A on SOURCE (all modes, COLOR, CUTOFF, RES turned) and on MOVE.* Alternatives:
[the keyboard (real render)](noise/noise_keys_edit2.png), [the filter alone (drawing)](noise/noise_filter_edit1_drawing.png).

Pick: A + A. **1-1.5 days**. Risk: MOVE runs `noise_render` from the UI core; `last_note` in the signature (a redraw
on every note while the page is open).

### 3.8 SLICE (a sliced break) — [slice/](slice/README.md)

Knobs. EDIT 1 SLICE: **SOURCE** (BREAK, PIANO, FUNK, user slots), **DIV** (4-32 equal, AUTO by onsets, MAN), **START**
(which slice the lowest key plays), **PITCH** (varispeed). EDIT 2 PLAYBACK: **MODE** (ONE, GATE, LOOP), **RVRS**,
**DECAY** (a fade per slice), **CUTOFF**.

Candidates.
- ✓ **A EDIT 1: the material and its cuts**, drawn with the SLICES page's decoder and cache: every slice start a line,
  the first key's slice tinted ("KEY 1"), "KEY 1 PLAYS x MS" at the PITCH.
- B EDIT 1: the keys and their slices.
- ✓ **C EDIT 2: the slice as it plays**: the last key's slice decoded and run through the voice's own low-pass,
  reverse and fade, a window of the slice + 25 % (3 x for LOOP); the DECAY curve, a direction arrow, "LOW-PASS x KHZ".
- D EDIT 2: an envelope diagram (not the sound).

![SLICE A](slice/slice_wave_slice.png) ![SLICE C](slice/slice_wave_play.png)

*Real renders: A on EDIT 1 (DIV, START, PITCH, SOURCE turned) and C on EDIT 2 (MODE, RVRS, DECAY, CUTOFF turned).*
Alternatives B and D: [real render](slice/slice_keysenv_both.png).

Pick: A + C. **~1 day**. Risks: decoding a long user slice per change (5-7 ms worst case); GATE drawn as ONE (the
key-up is unknown); which slice to show before any key.

### 3.9 DRUM-X (the two-patch kit) — [drum_x/](drum_x/README.md)

Per kit, the lane last struck (as DRUM). Each lane is a sound with patches A and B (EDIT › SOUND).
Knobs. EDIT 1 KIT: **MORPH** (A to B), **PITCH**, **COLOR** (FM index, noise filter), **DECAY**. EDIT 2 HIT: **NOISE**,
**FM** (8 ratio bands), **FOLD** (x1-5.9 into 3 folds), **DRIVE**.

Candidates.
- ✓ **A EDIT 1: the hit at MORPH** (`dx_run`) with patch A and patch B as outlines, a small A-B slider, the pitch.
- B EDIT 1: the kit's eight decays (shared with DRUM).
- ✓ **A EDIT 2: the first 50 ms** over the patch as it is, with the FM band and the FOLD gain in words.
- C: A and B as two bars a value (described, not built).

![DRUM-X A EDIT 1](drum_x/drum_x_hit_kit.png) ![DRUM-X A EDIT 2](drum_x/drum_x_hit_hit.png)

*Real renders: A on KIT and on HIT.* Alternative: [eight decays (real render)](drum_x/drum_x_lanes_kit.png).

Pick: A + A. **~0.5 day on top of DRUM.** Risk: EDIT 1 renders three hits (up to ~106 k samples) per change: 10-20 ms
on the device (estimate); cache A and B (MORPH does not change them).

### 3.10 VOICE (formants) — [voice/](voice/README.md)

Knobs. EDIT 1 VOWEL: **VOWEL** (on A-E-I-O-U), **VOWEL2** (where TALK goes), **TALK** (how long the move takes after
each note), **PITCH** (shifts the formants, not the note). EDIT 2 TONE: **BUZZ** (the glottal pulse: soft → buzzy),
**BREATH** (noise; a whisper at the top), **Q** (the formants' width), **RANDOM** (each note's vowel strays).

Candidates.
- ✓ **A: the vowel line + the formant curve** (both pages). EDIT 1: A E I O U with VOWEL (bright) and VOWEL2 (small)
  marks, TALK's way between them, the cascade's true response (from `vowel_at`, PITCH's ratio, Q's width) filled, and
  VOWEL2's thin. EDIT 2: one glottal cycle for BUZZ, the response with Q, BREATH's noise floor, RANDOM's band on the
  vowel line.
- B: the shared fallback ([4](#4-global-options)): a wave, says little about the vowel.
- C: a phoneticians' vowel chart (F1 across, F2 up): not drawn, too cryptic.

![VOICE A](voice/voice_formants_edit12.png)

*Real render (made for this doc): EDIT 1 default, VOWEL turned to A and to I, PITCH −12, TALK A → O, VOWEL2 to U;
EDIT 2 default, BUZZ 0 and 100, BREATH 71, Q 100, RANDOM 55.*

Pick: A. ~120 lines; **0.5 day**. Risk: low (pure maths).

## 4. Global options

**Option 1: bespoke pictures (the picks above).** One drawing per page, per engine. Truthful and specific; the cost
is the work (10-12 days) and ~2,000 lines of drawing code (~10-20 KB of flash, to be measured).

**Option 2: one shared fallback, "the note as the engine plays it" + the knob named.** Tried for real on every
engine ([fallback/](fallback/README.md)):

![The shared fallback on every engine](fallback/fallback_scope_all.png)

*Real render (`fallback/fallback_scope.patch`): the engine's `note_on` / `render` on a scratch voice, 200 ms above,
three cycles below, the hot knob in words. Rows: PHASE, PHASE with DCW turned, LOFI, TRIO / GRAIN, PHYS, DRUM, NOISE /
SLICE, DRUM-X, VOICE, PHASE EDIT 2.*

Result: ~75 lines, truthful by construction, fine for the oscillator engines; but **silent for GRAIN, PHYS, DRUM and
DRUM-X** as a plain call (they need set-up the call lacks), and a turned knob often barely shows (DCW above) or not
at all (anything over time or between notes: MOTION, TALK, RANDOM, DENSITY, DRIFT). It does not answer P13.

**Option 3: a hybrid.** Bespoke pictures everywhere, built on a few shared helpers: the engine-page hook and
signature rule, the hot-knob rule, ANALOG's curve-with-fill (`flt_curve`, `pg_under`), a log-frequency axis, and an
`eng_preview()` that renders N samples of an engine into min/max columns (LOFI, NOISE, DRUM, DRUM-X and SLICE's picks
each do this their own way today). **Recommended.** The fallback can serve as a stopgap for an engine whose picture
is late (oscillator engines only).

Not recommended: keep the sea and add the knob's name over it (decorative, still no shape); a live scope of the
output (moves with the playing, not with the knob; redraws every frame).

## 5. Plan: priorities, effort, risks

Order, and why:

| Step | What | Why now | Effort |
|---|---|---|---|
| 0 | **Groundwork**: the engine-page hook (a table, §7), the signature rule (no frame term on engine pages; hot knob; `last_note` where a picture needs it), the hot-knob colour rule, `eng_preview()`, scenes and goldens for every EDIT page | Every engine needs it; removes the patches' merge conflicts (they all touch the same lines) | 0.5-1 day |
| 1 | **DRUM** (+ the lane tiles) | Two of the six tracks of a new project are DRUM: the most-seen bare page | 1.5-2 days with DRUM-X |
| 1 | **LOFI** | Track 3 of a new project | ~1 day |
| 2 | **PHASE, TRIO, VOICE** | Pure maths, low risk, ready; they teach the most (phase distortion, sync / ring, vowels) | 0.5-1 + 1 + 0.5 days |
| 3 | **DRUM-X** | Shares DRUM's code; needs A / B caching first | ~0.5 day |
| 3 | **SLICE, NOISE** | Decode / render in the UI: measure on the device first | 1 + 1-1.5 days |
| 4 | **GRAIN, PHYS** | The most complex; PHYS's level model to verify against `tests/phys_ref.cpp`; GRAIN's line count | 1 + 1.5-2 days |

Total **~10-12 days**, about a day an engine plus the groundwork.

Risks (all engines):
- **The engine's code called from the UI.** LOFI, NOISE, DRUM, DRUM-X (and SLICE's decoder) run engine code on a
  scratch voice in the UI. Those engines read the track's parameters and keep their state in the voice (the
  prototypes checked this), but the audio runs on two cores (`FELUCCA_CPU2`), and an engine with shared state (e.g.
  VOICE's breath-noise generator, a static per track; GRAIN's and PHYS's per-track memory, not audited) must not be
  called this way. Audit each before landing; prefer the DSP's maths (as PHASE, TRIO, GRAIN, PHYS, VOICE do) where it
  is enough.
- **CPU per redraw** (only on a change): estimates from 20-30 µs (pure maths) to 1-3 ms (DRUM) and 10-20 ms (DRUM-X
  EDIT 1 uncached). Not measured on the device (no ARM toolchain in this environment). Measure with the firmware's
  frame timing; cache or coarsen where over ~2 ms.
- **Flash.** ~2,000 lines of drawing code. Not measured. The firmware is size-tracked (`tools/size_diff.py`); check per
  engine.
- **Stack.** Some prototypes keep ~1 KB of locals; make the buffers static (the panel draws in bands, once a band).
- **Goldens.** Only a few EDIT pages are in `tests/ui_golden.txt` today (`edit_grain`, `edit_phys`, a user drum kit):
  these change; the others need new scenes (`S_EDIT_<ENGINE>` x 2 pages) so the pictures are guarded.
- **Truth drift.** A picture that copies the DSP's formulas must follow when the DSP changes. Put the shared maths in
  one place (a function both the DSP and the picture call) where it costs the audio nothing; else a comment at both
  ends and a test that compares them.

## 6. Open questions for the owner

1. **Ten, not nine?** VOICE has no picture today (§1). Include it (the prototype is ready)?
2. **Bespoke for all (recommended) or the fallback as a stopgap** for some?
3. **Order**: by the default project (DRUM, LOFI first) as proposed, or the cheap ones first for momentum?
4. **Engine code in the UI** (LOFI, NOISE, DRUM, DRUM-X, SLICE): acceptable if audited and bounded, or maths only?
5. **Kits: the lane last struck** (as EDIT › LANES) on DRUM and DRUM-X, with a row of lane tiles — or the whole kit
   (the alternative "eight decays")?
6. **Moving pictures?** All picks are static (they change on a turn). A few would gain from motion (VOICE's TALK,
   GRAIN's POS scanned by the LFO, NOISE's DRIFT). Worth a redraw per frame on those pages?
7. **Words on the panel.** Several picks name the hot knob's effect in a caption ("LOW-PASS 1.5 KHZ", "KEY 1 PLAYS
   124 MS"). Keep, or pictures only?
8. **Per-engine details** each README lists (e.g. PHASE: DCW as % or as the bend; LOFI: C4 or the last note as the
   scratch note; SLICE: which slice before any key; PHYS: ACCENT at full or the last velocity).

## 7. Implementation sketch

Files:
- `firmware/src/ui_pgraph.c` (or a new `ui_egraph.c` included next to it, to keep the file's size sane): one
  `graph_<engine>(const track_t *t, uint16_t c)` a engine, drawing both pages (`cur_page()->id[0] == P_E0` is EDIT 1).
- `firmware/src/ui_graph.c`:
  - `graph_band`, `default:`: replace the chain of engine tests by a table
    `static void (*const ENG_GRAPH[NENGINES])(const track_t *, uint16_t)` (ANALOG's, WHEEL's, FM6's, SAMPLE's and the
    ten new ones; NULL = the sea, e.g. DIGITAL's reserved slot).
  - `graph_signature`: for an engine page with a picture, no `ui.frame / 2` term; the hot knob
    (`(ui.hot_t ? ui.hot_col + 1u : 0u)`) for all engines (today only WHEEL and FM6 have it); `last_note` (or the
    lane / slice it picks) for the engines whose picture follows the note (DRUM, DRUM-X, SLICE, PHYS, NOISE, GRAIN);
    `lane_follow()` called from the card drawing, not from the signature.
- Shared helpers (ui_pgraph.c): `pg_hot(col)` (ACCENT if that card is hot, else `c`); `pg_caption(...)`; a
  log-frequency axis (`pg_logf(x)` + the 100 HZ / 1 KHZ / 10 KHZ ticks, shared by TRIO, NOISE, VOICE and ANALOG's FLT);
  `eng_preview(t, note, n, lo, hi, cols)` (a scratch voice, N samples into min/max columns, static buffers).
- The DSP: where a picture needs an engine's inner formula (PHASE's bend, TRIO's `trio_inc`, NOISE's mix), expose it
  as a small `static inline` in the eng_*.c and call it from both sides, without touching the audio loop's code
  (PHASE's prototype shows what not to do: it split `pd_one`).

Tests and goldens:
- `tests/ui_render.c`: scenes `edit_<engine>_1`, `edit_<engine>_2` and one "knob just turned" scene an engine (the
  prototypes' shot files are the starting list); add them to `tests/ui_golden.txt` (`UI_GOLDEN`), refresh the changed
  ones (`edit_grain`, `edit_phys`, `drum_kit_usr`).
- The screen library: `tools/screens/numbers.tsv` keeps 6.x numbers; the new states get the next free numbers.
- A host test per engine that has copied maths: compare the picture's numbers (a peak's frequency, a ring time, a
  pitch) with the DSP's (e.g. PHYS against `tests/phys_ref.cpp`, TRIO's response against `tsvf`).
- Lint: the renderer's lint and alignment checks gave 0 findings on every pick patch.
- On the device: frame time on each page while turning a knob; the size diff.

## 8. Files and how to redo the pictures

```
README.md                  this document
img/current/               today's pages (real renders): <engine>.png (EDIT 1, EDIT 2, HOME), bare.png, good.png
img/overview.png           today vs the picks (tools/overview.py)
<engine>/README.md         per engine: knobs, candidates, pick, effort, risks, questions, implementation
<engine>/*.patch           one prototype each (git apply on this branch, firmware/ only)
<engine>/*.txt             the shots (tools/proto.py input)
<engine>/*.png             the sheets (real renders unless the name says _drawing)
fallback/                  the shared fallback (option 2)
tools/BRIEF.md             the brief the prototypes were made to
tools/proto-harness.patch  tests/ui_render.c: the PROTO_SHOTS mode (one render a line, knob values, the hot knob)
tools/proto.py             renders a shots file to PPMs and a sheet
tools/grid.py, current.py, overview.py   the sheets
tools/drawings_grain_phys_noise.py       the three drawings
```

Extra harness variants: `drum/proto-harness-lane.patch` (= the harness + `lane=N`, for DRUM and DRUM-X) and
`grain/proto-harness-sample-tick.patch` (decodes the sample before each shot, for GRAIN): apply one of them instead of
`tools/proto-harness.patch`.

To redo a sheet (from the repository root; fonts, icons and keycaps need PIL to generate, or copy `build/gen` from
a tree that has them):

```
python3 tools/screens/library.py                       # build/gen in place; today's renders in build/screens/ppm
git apply research/07-firmware/design/engine-graphics/tools/proto-harness.patch
git apply research/07-firmware/design/engine-graphics/phase/phase_a.patch
python3 research/07-firmware/design/engine-graphics/tools/proto.py \
    research/07-firmware/design/engine-graphics/phase/phase_a_edit1.txt build/design/phase out.png 4
git checkout -- firmware tests
```

The patches were made one engine at a time on this branch; applied together they conflict in `ui_graph.c`'s
`graph_band` and `graph_signature` (the same lines), and GRAIN's and PHYS's both add `pg_bump`. Step 0 of the plan
(the table) removes that.

What was not done: no device build (no ARM toolchain here), so flash, stack and CPU on the device are estimates; a
third candidate was built for few pages (most have two); HOME's per-engine cards were not in scope (they keep their
cards).
