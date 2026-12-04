# Naming parts in a shared pool

The owner's question (decision 2, point 3): the 64 patterns stay one pool shared by every project. How should a part be
named on screen, so a song reads like FL's playlist ("BASS A", "MEL B")? **Options with examples, pros and cons; no
choice yet.**

## What a name has to do

- **Fit in a cell.** On the SONG timeline a 64-bar song is about 3.4 px a bar: a 4-bar cell is 13 px wide, a 16-bar
  cell 54 px. At the 11 px label size a character is 5–6 px, so **2–3 characters show in a 4-bar cell, 8–9 in a
  16-bar one**. The track is already shown by the row (its number and colour), so the name doesn't need it.
- **Tell parts of one track apart** in a song: BASS A vs BASS B, MEL A vs its variation MEL A2.
- **Survive the shared pool.** A part is a chain of 1–4 pool patterns. Another project can use the same patterns, and
  editing them changes both. The name should make that visible, or at least not lie about it.
- **Cost nothing to make.** Typing on the FM-1 is slow (the NAME screen, `ui_name.c`: phone-style multi-tap on the
  white keys). A good name has to appear without typing; renaming is optional.
- **Storage.** Today patterns have no names. A table of 64 entries fits in the project record or the pool's spare
  bytes (feasibility.md §4: 64 × 12 characters fit; a 3-byte code is 192 B).

Example song for every option: INTRO, A, B, A, OUTRO in the project in slot 1, with BASS A/B, MEL A, MEL B1, MEL A2,
DRUMS, FILL, HARM A/B (the prototype's example). Slots are A–D today; to keep letters for sections, the examples call
the slots **W X Y Z** as the owner suggested.

---

## Option 1 · Pool numbers, as today

The part shows its first pattern's number; a chain shows its range.

| Cell | INTRO | A | B | A | OUTRO |
|---|---|---|---|---|---|
| 1 BASS | — | **05–08** | **09–12** | 05–08 | 05 |
| 2 MEL | — | **13–16** | **17–20** | **21–24** | — |
| 3 DRUMS | 01 / 02 | 01 | 01 / 02 | 01 | — |

- **Pros:** nothing stored or invented; unique across the unit; what you see is exactly what is shared; matches today's
  SEQ › SONG and the web editor.
- **Cons:** numbers carry no meaning ("was 13 the verse melody?"); a range is wide (5 characters); a copy gets an
  unrelated number, so a variation doesn't look related to its original.

## Option 2 · Letters per track, in the project ("A", "B", "A2")

Each track's parts get letters in the order they're made; a copy adds a number. The row gives the track, so the cell
shows only the letter: BASS row "A", "B"; MEL row "A", "B1", "A2". The full name ("BASS A") shows in the cards and in
SEQ.

| Cell | INTRO | A | B | A | OUTRO |
|---|---|---|---|---|---|
| 1 BASS | — | **A** | **B** | A | A |
| 2 MEL | — | **A** | **B** | **A2** | — |
| 3 DRUMS | A / F | A | A / F | A | — |

- **Pros:** short (1–2 characters fit any cell); reads like FL ("bass A, bass B"); a variation looks like one (A2);
  automatic, no typing.
- **Cons:** the letter means nothing outside its project. Another project using the same pool patterns would name
  them its own way, or not at all, so sharing is invisible. Letters can look like section names (MEL "A" in section
  "B" may confuse: "is this section A's melody?"). Needs a name table per project (64 × 2–3 bytes).

## Option 3 · Born-in codes: section + track ("A2" = section A, track 2)

A new part is named after where it was made: the section's letter and the track's number. The owner's example: in
project W, the melody made in section A is **W-A2**; inside W it shows as **A2**. A copy adds a mark: A2', A2''.

| Cell | INTRO | A | B | A | OUTRO |
|---|---|---|---|---|---|
| 1 BASS | — | **A1** | **B1** | A1 | A1 |
| 2 MEL | — | **A2** | **B2** | **A2'** | — |
| 3 DRUMS | **I3** / **I3'** | I3 | I3 / I3' | I3 | — |

(The drums were made in the INTRO, so they are I3 everywhere; the fill is a copy, I3'.)

- **Pros:** automatic and short (2–3 characters); unique on the unit with the project prefix (W-A2 vs X-A2), so a part
  borrowed from another project says so (a cell in X showing **W-A2** tells you it's shared with W); tells you where an
  idea came from.
- **Cons:** the code goes stale: a part reused in another section keeps its birth name (A1 played in OUTRO), and a
  renamed or deleted section leaves codes that point nowhere. The track number repeats what the row already shows, so
  in a cell it's one wasted character. Project letters W–Z differ from the slot letters A–D on screen today, unless
  slots are renamed too. Copies of copies get hard to read (A2''').

## Option 4 · Letters per track, unique on the unit

Like option 2, but the name belongs to the pattern, not the project: the pool keeps one name table, so "BASS A" is
the same patterns everywhere. A new part takes the first free letter for its track **across the whole unit**.

- **Pros:** short, meaningful, and honest about sharing (the same name means the same notes in every project); one
  table for the unit (in the pool's spare bytes, feasibility.md §4).
- **Cons:** letters run out faster (26 per track for the whole unit, more with A2-style variants); a new project's
  first bass part may be "BASS F", not "BASS A"; the name table lives with the pool, so a project exported alone loses
  its names unless it carries a copy.

## Option 5 · Free names, with any of the above as the default

Any option, plus renaming a part on the NAME screen (`ui_name.c`, 12 characters, already used for projects and user
presets): EDIT on a cell, or on the part page in SEQ.

- **Pros:** "VERSE", "HOOK", "DROP FILL" when it matters; costs nothing when you don't bother.
- **Cons:** 12 characters don't fit a cell; the cell would show the first 2–3 and the card the rest. Typing is slow.
  The name table has to grow to 12 bytes a part (768 B for 64).

---

## How they compare

| | Short in a cell | Means something | Shows sharing | Stays true when you move things | Storage |
|---|---|---|---|---|---|
| 1 Numbers | ✗ (2–5) | ✗ | ✓ | ✓ | none |
| 2 Letters per project | ✓ (1–2) | ✓ | ✗ | ✓ | small, per project |
| 3 Born-in codes | ✓ (2–3) | ~ (where it began) | ✓ (with prefix) | ✗ | small |
| 4 Letters per unit | ✓ (1–2) | ✓ | ✓ | ✓ | small, one table |
| 5 Free names | ~ (cut) | ✓✓ | depends | ✓ | 768 B |

**My lean (not decided):** option 4 for the default, because it is short, meaningful, and honest about the shared
pool, with option 5's renaming for the parts that deserve a word. The pool number stays visible in SEQ for anyone who
thinks in numbers. To test in the emulator once the view runs: do 1–2 letters per cell read at a glance, and does a
part shared with another project need a mark (for example a small dot)?

## Questions for the owner

1. Does seeing "this part is also used in project X" matter to you, or do you treat projects as separate?
2. When you copy a part to vary it, should the copy look related (A → A2) or be its own letter (A → C)?
3. Would you ever type a name on the device, or only on the computer (the web editor)?
