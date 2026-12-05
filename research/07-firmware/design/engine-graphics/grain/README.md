# GRAIN (engine 8): EDIT-page graphics

Today both pages show the SKIFF sea ([../img/current/grain.png](../img/current/grain.png)). The sea says nothing about
grains.

## 1. What the knobs do (eng_grain.c)

| Page | Knob | What it does in the DSP |
|---|---|---|
| EDIT 1 GRAIN | SOURCE | The SAMPLE set or user slot the grains read. The note picks its zone (`gr_find`). No data: a plain sine (`smp_sine`). |
| | POS | Where grains start: 0..100 % of the zone, plus the track's SHP modulation (`gr_spawn`). A forward grain reads from there onwards. |
| | SIZE | Grain length 10..390 ms: `441 * 2^(SIZE/24)` samples. Hann window (`GR_HANN`). Shortened if the zone is short (`gr_spawn`). |
| | DENSITY | Grains a second, 1..98: interval `44100 * 2^(-DENS*10/192)` (`grain_render`). Capped by the pool (12 a part, a voice's share) and the load (8 source samples an output sample, `gr_spawn`). |
| EDIT 2 SPRAY | PITCH | ±24 semitones on the grain rate (`gr_spawn`, `d16`). Pitch up = the grain reads more source. |
| | SPREAD | Random spread of the start around POS (`SPREAD/127` of the zone), and a jitter of the interval of ±SPREAD/2 (`grain_render`). |
| | RANDOM | Random detune, quadratic, up to ±12 st, and the share of reversed grains, up to 50 % (`gr_spawn`). |
| | TONE | A one-pole low-pass, coefficient 4000..32767 (+ FLT modulation): a corner from ~0.9 kHz to open (`grain_render`). |

## 2. What a picture should tell

- EDIT 1: *what part of the sample a grain plays, how long it is, and how many sound at once.*
- EDIT 2: *where the grains come from, at what pitch, which way they play, and how dark they are.*

## 3. Candidates

### EDIT 1 (GRAIN)

**A. The waveform with one grain, and a second of grains (pick).** Real render (prototype `grain_pick.patch`).
Top: the zone's waveform (SAMPLE's `sample_wave` columns). At POS a white line, from it one grain's Hann window SIZE
long; the wave inside the window is drawn times the window, in the track colour (that is what one grain plays).
SPREAD's range is a grey bar under the wave. Bottom: one second of the voice's grains as `grain_render` starts them
(DENSITY's interval, SPREAD's jitter, the pool and load caps), each a Hann bump SIZE wide. Caption: grains a second,
the length, how many at once.

![GRAIN EDIT 1, candidate A](grain_wave_edit1.png)
*Real render. Row 1: CLOUD PAD; POS turned (16 %); SIZE small (24 %: 1 at once); SIZE 100 % (9 at once). Row 2:
DENSITY 16 % (2 a second); DENSITY 100 % (98 a second); SOURCE turned to PIANO (its zone is a loud attack, then quiet);
SAX, PITCH +12. The knob just turned is blue (T_ACCENT).*

- Pros: shows the real sample; POS and SIZE land exactly where the sound comes from; the lane makes DENSITY and the
  overlap visible (the pool cap is visible too: SIZE 100 % stops at 9 at once).
- Cons: a sample that decays (PIANO) looks almost empty (the wave is scaled to its peak). Needs the waveform decode.
- Cost: ~200 lines (shared with EDIT 2). Decode: SAMPLE's, 512 samples a frame until ready, only while the page is
  open. Draw: up to ~100 bumps; worst ~700 thin `cv_line_t` (DENSITY high, SIZE ~60 ms). Static between turns.

**B. A bar instead of the waveform (no decode).** Real render (`grain_alt_bar.patch`).
The zone as a grey bar, SPREAD's range dim, the grain's span lit, POS a white line, and the same lane of grains.

![GRAIN EDIT 1, candidate B](grain_bar_edit1.png)
*Real render, the same values as A (six of them).*

- Pros: cheaper (no decode, no shared cache), never empty.
- Cons: you do not see the sound, only proportions. (The prototype still takes the zone from `sample_wave`; a real
  one would look it up with `gr_find`.)

(C. "The Hann envelope alone, big" was dropped: SIZE is the only knob it shows.)

### EDIT 2 (SPRAY)

**A. The cloud (pick).** Real render (same patch).
20 grains, from a fixed pick of the engine's own random numbers, run through `gr_spawn`'s maths: across = where the
grain reads in the zone (POS, SPREAD, fitted into the zone like the engine does), up = its pitch (PITCH + RANDOM's
detune, ±36 st, dotted octave lines), the dash's length = the source it reads (a grain pitched up reads more), the
arrow = its direction (reversed grains point left). The dim waveform is behind. SPREAD's range is a bracket at the
bottom with POS in it. TONE is one line of words (its corner in Hz, or OPEN).

![GRAIN EDIT 2, candidate A](grain_cloud_edit2.png)
*Real render. Row 1: CLOUD PAD; PITCH +12 (turned: its line blue); SPREAD 0 (all grains start in one place);
SPREAD 100 %. Row 2: RANDOM 55 % (some reversed); RANDOM 100 % (±12 st, half reversed); TONE 16 % (2.1 kHz); GLITCH.*

- Pros: every knob except TONE moves the grains themselves; reversed grains are visible; truthful positions and
  lengths.
- Cons: grains at the same pitch would sit on one line; they are drawn 3 px apart (a small lie, said in the code).
  TONE is only words.
- Cost: in the same ~200 lines; 20 grains, ~60 rects and lines. Static.

**B. Where and how, as rulers.** Drawing (`../tools/drawings_grain_phys_noise.py`, cards from a real render).
Top: the zone as a bar with SPREAD's range and POS. Middle: a pitch ruler (±36 st, ticks every octave) with RANDOM's
detune range as a box around PITCH (the detune is uniform over ±RAND² 12 st). Bottom: a split bar: forward grains
(colour) and reversed (grey), RANDOM/256.

![GRAIN EDIT 2, candidate B](grain_ruler_edit2_drawing.png)
*Drawing (mockup, no text drawn). RANDOM 55 % and 100 % (turned, blue).*

- Pros: exact ranges, easy to read; cheap.
- Cons: abstract; does not look like grains; two knobs show as bars that look the same.

## 4. Pick

- EDIT 1: **A** (waveform + window + lane). It is the only one that shows the sound, and the lane answers "how
  thick is the cloud" better than any number.
- EDIT 2: **A** (the cloud). It is the picture of what granular synthesis *is*, and it reacts to PITCH, SPREAD and
  RANDOM in the way you hear them.

## 5. Effort, risks, open questions

- Effort: ~1 day to land (tidy the prototype, a unit test, the golden).
- Risks:
  - Draw cost of the lane at DENSITY high + SIZE mid: ~700 thin lines. Fix if needed: fewer points a bump (2-3
    segments when it is under 16 px wide).
  - `sample_wave` is one shared cache (SAMPLE, SAMPLES, now GRAIN). Fine while only the selected track's page uses it.
  - A source with a missing set (`smp_set_missing`): the prototype only handles "no zone" (shows "NO SAMPLE IN THIS
    SOURCE: A SINE"); check that `sample_wave_zone` returns no zone for a missing set.
  - In my full `ui_render` run with the pick, `SKIFF_samples` (the SAMPLES page) also changed its golden hash. The
    pictures look the same by eye. Likely the shared `sample_wave` state the harness carries from `S_EDIT_GRAIN` into
    the next screens (a memset before the SAMPLES screen did not fix it, so the cause is not found yet). Check
    before landing.
- Open questions:
  - Should POS show the SHP modulation (the LFO scanning) live? That would need a redraw per frame: not done.
  - Show the note's zone name/number? (A multi-zone set shows only the zone of the last note.)
  - TONE as words only, or a small curve?

## 6. Implementation notes

- `ui_graph.c`: `graph_band` `default:` branch: `ENGINES[...] == &ENG_GRAIN` → `cv_oy = 0;` `graph_grain` (page 1,
  `pg->id[0] == P_E0`) or `graph_spray`.
- `draw_graph`: call `sample_wave_tick(t)` for GRAIN's engine pages too (it already reads SRC as `p[P_E0]`, the same
  as SAMPLE's SET).
- `graph_signature`: for GRAIN add `sample_wave.pos * 13u + sample_wave.key` (as SAMPLE) and the hot knob
  `(ui.hot_t ? ui.hot_col + 1u : 0u) * 65537u`. (`last_note` is in `sample_wave.key`.)
- `ui_pgraph.c`: `gr_ux` (len, interval, step at the note), `gr_ux_span`, `gr_ux_pos` (gr_spawn's position maths),
  `gr_ux_wave`, `pg_bump` (a Hann bump from `GR_HANN`; the PHYS prototype has a copy: keep one), `GR_TONE_HZ` (17
  corners), `graph_grain`, `graph_spray`. No floats; uses `pow2_q16`, `gr_scale`, `GR_HANN` from eng_grain.c /
  eng_sample.c (same translation unit).
- Tests: `tests/ui_golden.txt` `SKIFF_edit_grain` changes (that screen is EDIT 2); see the `SKIFF_samples` note
  above. `ui_render`'s page/value sweep: 0 lint findings with the pick. Add a `ui_test` check like SAMPLE's (the
  decode stays ≤ 512 samples a frame and does not touch the voices) for GRAIN.
- The proto renders need the harness to decode the waveform before a shot: `proto-harness-sample-tick.patch` is
  `proto-harness.patch` + that loop (apply it instead).

## Files

- `grain_pick.patch` (A + A), `grain_alt_bar.patch` (EDIT 1 B; EDIT 2 as A).
- Shots: `grain_wave_shots.txt`, `grain_cloud_shots.txt`, `grain_bar_shots.txt`. Drawing: `../tools/drawings_grain_phys_noise.py`.
- Sheets: `grain_wave_edit1.png`, `grain_cloud_edit2.png`, `grain_bar_edit1.png`, `grain_ruler_edit2_drawing.png`.
