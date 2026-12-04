# Composing, step 2: three ways to organise a song

Sketches: [mockups/models.html](mockups/models.html) (open it in a browser). Each one shows the reference song from
[01-frame.md](01-frame.md) on a 240×240 screen in today's BLOCKS frame. The header and footer are placeholders; they
get their own design later.

## The three models

### A · A timeline of clips (FL's playlist)

- Each track holds **clips** placed on a bar grid. A clip plays one of the track's patterns, looping it to fill its
  length.
- **Sections** are only marks on the ruler. Inserting or deleting bars shifts every track.
- The cursor is a track (ALGORITHM) and a bar (PRESETS). K1 picks the clip's pattern, K2 moves it, K3 sets its length
  and K4 sets the zoom: how many bars a PRESETS click moves and how many fit on screen.
- **Closest to FL.** Most freedom: a fill in a section's last bar, or a part that crosses a section boundary, is just
  another clip.
- **Most to build and to learn:** the most moving parts (clips can overlap, leave gaps or sit off the grid), the
  most cursor travel, and the most new data in the firmware.

### B · A list of sections

- The song is **rows**. A row is a section: a letter (or name), a length in bars, repeats, and **one pattern per
  track**. A shorter pattern loops to fill the row (the drums' ×4).
- The cursor is a row (PRESETS) and a track (ALGORITHM). K1 picks the cell's pattern, K2 the row's bars, K3 its
  repeats, K4 loops the row.
- **Insert, delete, move and duplicate a row** are the natural edits, and every track stays aligned.
- **A row is a scene,** so performing live means launching rows, and capturing a performance means writing rows.
- **Simple and small** (Elektron, the M8 and Groove OS do something like it), but it doesn't look like FL. Anything that
  changes mid-section (a fill in the last bar) means splitting the section in two.

### C · Sections, drawn as a timeline

- **Stored and edited like B; drawn like A.** Sections are columns as wide as their bars, tracks are rows, and each
  cell is drawn as a clip. A looping pattern shows its repeats as notches (the drums).
- The cursor is a section (PRESETS) and a track (ALGORITHM). K1–K3 work as in B, and K4 zooms.
- **Looks like FL's playlist, but every edit is on whole sections,** so nothing can drift out of line.
- **Same gap as B:** a change in the middle of a section means splitting it. One way around that: let a cell hold a
  short sequence (DRUMS ×3, then FILL), so a fill doesn't need its own section.

## Rough action counts

The counts below use **a draft gesture set**, the same one in all three models wherever possible. It reuses today's
NOTES gestures, so composing adds no new dialect:
- ALGORITHM moves between tracks, and PRESETS moves through time.
- K1 picks the pattern from **this track's own patterns** (then NEW, and COPY for a variation).
- SHIFT + OCT− copies, SHIFT + OCT+ pastes (inserts), and SHIFT + EDIT deletes.
- SHIFT + PLAY plays from the cursor.
- SEQ opens the cell's pattern to edit its notes.
- Holding SAVE undoes.
- A section is as long as its longest pattern unless changed.

In A, PRESETS moves 4 bars per click at the default zoom.

**These are estimates, to compare the models with each other.** The real counts come from the prototype (step 5).
Writing notes (content passes) isn't counted, and neither are long patterns (see below).

| # | Task | Today | A · timeline | B · sections | C · sections as timeline |
|---|---|---|---|---|---|
| O1 | Build the reference song's structure | not counted (needs chains) | ~47 | ~38 | ~38 |
| O2 | Add the harmony to a two-section song | not counted | ~15 | ~12 | ~12 |
| O3 | Make Melody A Variation 2 for the second A | not counted | ~13 | ~7 | ~7 |
| O4 | Perform a structure live, then keep it | not possible | possible; tricky rules | ~5 + a key per section | ~5 + a key per section |
| O5 | Loop section B while editing its melody | not counted | ~10 | ~5 | ~5 |
| O6 | See whether it's saved | not possible | 0 | 0 | 0 |
| a | Intro → verse → chorus → verse → outro (arranging only) | 113 | ~60 | ~41 | ~41 |
| b | A chorus variation, only the drums change | 28–52 | ~16 | ~10 | ~10 |
| c | Repeat the verse 4× | 13 | ~12 | ~5 | ~5 |
| d | Swap two sections | 34 | ~16 | ~7 | ~7 |
| e | Insert a section in the middle | 70 | ~22 | ~14 | ~14 |
| f | Delete a section in the middle | 21 | ~9 | ~4 | ~4 |
| g | See where you are; jump to the chorus | 0–5, then 4 | 0, then ~6 | 0, then ~4 | 0, then ~4 |
| h | Perform the arrangement live | 39 + 7 | needs section marks as launch points | 0 + a key per section | 0 + a key per section |

Tasks i (copy a song into a new project) and j (clean up patterns) depend on where patterns are stored, not on the
model; see the open questions.

## How they compare

| | A · timeline | B · sections | C · sections as timeline |
|---|---|---|---|
| Matches how the owner thinks (FL playlist, a pattern per instrument) | best | partly: right building blocks, but rows instead of a picture of time | good |
| Fast to edit (insert, move, delete, repeat) | slowest | fastest | fastest |
| Tracks can't drift out of line | no | yes | yes |
| A fill or change mid-section | easy | split the section | split it, or a short sequence in the cell |
| Perform live and capture it | hard to define | natural: a row is a scene | natural |
| Readable at 240×240 | good at 16–32 bars; long songs need zoom | good: one row per section, any song length | good; long songs need zoom |
| Firmware work | most | least | B's data plus a harder drawing |

## What the firmware allows

From [feasibility.md](feasibility.md), read from the code; nothing was built or measured on the unit.

- **Song data:** a project record has about 1.5 KB to spare, and an undo copy can hold a song structure of up to
  832 B.
  - **B and C fit.** 32 sections × (a pattern per track, length, repeats, a short name) is roughly 0.5 KB.
  - **A doesn't.** 6 tracks × 64 clips plus sections is estimated at 1.8–2.8 KB: over both budgets.
- **Long patterns:** a pattern is 64 steps (`NSTEP`, core.h:46), and the pattern record size is fixed at 888 B by a
  check in bank.c:48.
  - Raising it doesn't pay: 128 steps costs about 15 KB of RAM and halves the pool to 32 patterns.
  - The realistic path is a **chain shown and edited as one clip**: a 16-bar melody is 4 patterns underneath, one
    "MEL A" on screen.
- **Capacity is a hard limit.** The unit holds 64 patterns in all, about 4,096 steps (256 track-bars at 1/16), shared
  by every project. The reference song's two sections already need about 26.
  - A long song with 16-bar parts could fill the unit.
  - Short loops repeated in a section (the drums) are cheap.
  - Flash has no free sectors to grow into.
- **Pattern names fit** (64 × 12 characters) in unused space in the pattern sectors (a guess about compatibility).
- **Code work, no hard barrier:** switching patterns on any bar, starting playback from any bar, a new song format
  with old projects still loading, and recording a performance. The recording stays in RAM until you stop, because
  flash can't be written while playing.

## My recommendation: C

C keeps what the owner liked in FL, a picture of time with a pattern per instrument, and gets B's simple edits for
free. Performing and capturing fit it naturally, because a section is also a scene. The cost compared with A is the
fill in a section's last bar. I'd handle that with a short sequence inside the cell, and test it in the prototype.

**Decision 1 (2026-12-03): the owner picked C.** The detailed design is in
[03-interactions.md](03-interactions.md).

**Decision 2 (2026-12-04): C is built first as a view over today's track lists**, not as a new song engine. The owner's
answers to the limits of a view:

1. **Song length** (16 entries a track, about 64 bars of distinct material): acceptable for now. Worth looking into:
   projects that span several slots, and why there isn't more memory. See [length.md](length.md).
2. **Whole bars only** (REPS is a whole number): the owner wants half bars possible and is open to a format change.
   See [half-bars.md](half-bars.md).
3. **The shared pool of 64 patterns:** acceptable. Naming is to be explored with examples, pros and cons (project
   letters W–Z, section letters, track numbers, e.g. "W-A2", or plain numbers 1–64). See [naming.md](naming.md).
4. **Tracks fall out of step if something else edits the lists:** acceptable; the view hides or replaces those paths.
5. **PERFORM capture:** wanted, but after the view.

## Open questions for the owner

1. **The reference song:** does section A start at bar 17, so it's 16 bars like B? What comes from bar 49? Are
   there fills or changes in the middle of a section?
2. **Patterns per track:** should each track keep its own patterns, named like "BASS A" and "A2"? Today all 64 sit in
   one numbered pool shared by every project, where editing a pattern in one project changes it in the others.
3. **Long patterns and capacity:** 16-bar parts would be chains shown as one clip. With 64 patterns on the whole unit,
   is one song with long parts at a time acceptable, or do several songs need to live on the unit together?
