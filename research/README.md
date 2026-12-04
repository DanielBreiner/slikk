# Skiff UX fork: research

The aim is to rethink Skiff's UI and UX on the FM-1 from the ground up: the interaction model, the way the
features are organised, every screen and every interaction. Nothing gets built until the research and the
specs say what to build.

## Decisions so far (2026-12-03)

- **A personal fork to start with.** Its owner is the main user, so the owner is the main research subject too.
- **The labels printed on the buttons** (FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY/STOP, REC):
  keep what they say wherever possible, and reassign a button only when that clearly helps.
- **How songs are built may change.** This is the top priority: today it has Skiff's worst UI and UX.
- **The engines and the sequencer core stay as they are** unless a UX decision needs a change. This keeps upstream
  fixes mergeable. `upstream` is fetch-only (its push URL is `no_push`).
- **(2026-12-04) No compatibility with Skiff's saved data.** This is a new firmware. Its projects, patterns and song
  lists may change format whenever a design is better for it: Skiff need not open ours, and ours need not open
  Skiff's (reading an old format is kept only while it costs nothing). Design the data for the UX, not the UX
  around the data. This replaces "the file formats stay as they are".

## Where the friction comes from

From the owner ([00-me/findings.md](00-me/findings.md), round 1):
1. **Composing a song** is the blocker. The last attempt ended with exporting MIDI and finishing in FL Studio.
2. **State you can't see:** whether work is saved, and what a TAKE will keep.
3. **Too much reading, too little relevance:** the SHIFT map, HOME and the "navbar".
4. **Inconsistency:** the same action should be the same gesture on every screen.
5. **FM sound design** feels too hard (lower priority).

**The success test:** the owner finishes a song on the FM-1 without leaving for FL Studio.

Claude's first guesses, which the owner rejected (don't assume them): controls with several meanings each (OCT+,
HOME, SAVE), page families with a different knob mapping on each page, too many ideas behind songs, and a design
built one request at a time.

## Phases

| # | Phase | Output | Status |
|---|---|---|---|
| 0 | **The owner:** an interview and a friction log kept while playing | [00-me](00-me/) | round 1 done; round 2 and the friction log ongoing |
| 1 | **Inventory:** every screen, every control in every context, how songs are built today | [01-inventory](01-inventory/) | done (from the code; not checked on the unit) |
| 2 | **Community:** what other users struggle with (Skiff, Felucca, other FM-1 firmwares, forums) | [02-community](02-community/) | done (Reddit, llllllll, ModWiggler and Gearspace not reached) |
| 3 | **Patterns:** how other grooveboxes build songs and map their controls | [03-patterns](03-patterns/) | done |
| 4 | **Interaction model:** what each control means everywhere, modifiers, confirm and cancel, the building blocks (track, pattern, song…) | `04-model/` | composing first: [04-composing](04-composing/), model C chosen, step 3 and mockups drafted |
| 5 | **Screen specs:** every screen at 240×240, with mockups, its knob, encoder, key and LED mapping, and its states | `05-screens/` | — |
| 6 | **Clickable prototype** of navigation and song building, on a drawn FM-1 | [06-prototype](06-prototype/) | composing (model C) runs in the browser: [06-prototype/composing](06-prototype/composing/); not yet tried by the owner |
| 7 | **Firmware:** the new UI layer, tested in the browser build (`web/emu`) before flashing | [07-firmware](07-firmware/) | model C stages 1 and 2 (SONG as a timeline; copy, paste, cut bar ranges) run in the emulator |

## The hardware

- A 240×240 colour screen in the centre.
- On the left: MASTER volume and three encoders (SELECT, PRESETS, ALGORITHM), with OCT− and OCT+ under them.
- Top right: K1–K4 in a row.
- Below the knobs, 12 buttons in two rows:
  - FX SEL ENV LFO EDIT GLO
  - HOME SAVE ARP SEQ PLAY/STOP REC
- 27 keys, F3–G5: 16 white and 11 black.

## What already exists

- **`DESIGN.md`:** upstream's design rules, plus a detailed account of how each feature behaves.
- **`firmware/src/ui*.c`:** the UI. About 20k of the 50k lines of C, called from only 7 files outside it.
- **`web/emu`:** the real firmware built for the browser ([try it](https://illuminus5.github.io/skiff/try/)).
- **`design/mock*.py`:** Python scripts that draw screen mockups at the screen's real size.
- **`web/learn`:** the Learn manual, a chapter per topic.

## Running the real firmware in the browser (this Mac)

The emulator needs only the generated headers and Emscripten, not the JieLi toolchain or Docker:

1. Once: `brew install emscripten fribidi`, and a Python with `Pillow` and `fonttools`.
2. Generate `build/gen` with the generators `tools/build.py` runs (`generate()`), e.g. with that Python:
   `DYLD_LIBRARY_PATH=/opt/homebrew/lib python tools/gen_aa_font.py build/gen/ui_fonts.h --preset barlow-condensed`, and
   the same for `gen_aa_icons`, `gen_aa_keycaps`, `gen_ui_palettes`, `gen_pixel_font`, `gen_sprites`, `gen_tables`,
   `gen_fm6_patches` and `gen_samples` (FriBidi is for Pillow's text layout).
3. `sh web/emu/build.sh`, then serve the repo (`python3 -m http.server 8765 --bind 127.0.0.1`) and open
   http://localhost:8765/build/emu/.
