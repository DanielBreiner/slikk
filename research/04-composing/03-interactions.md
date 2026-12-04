# Composing, step 3: the interactions (model C)

Model C, as the owner chose in [02-models.md](02-models.md): a song is a list of sections, drawn as a timeline.
Mockups of the key screens are in [mockups/screens.html](mockups/screens.html).

Where this needs an answer the owner hasn't given yet, it takes a default and lists it under **Assumptions**.

## 1. The building blocks

| Thing | What it is | Limits (from [feasibility.md](feasibility.md)) |
|---|---|---|
| **Song** | An ordered list of sections. One per project. | up to 32 sections |
| **Section** | A letter (A, B, C…) and an optional short name; a length in bars; repeats; one **cell** per track | 1–64 bars, ×1–×16 |
| **Cell** | What one track plays in one section: nothing, or one **part**, looped to fill the section. Optionally an **ending**: another part for the last bars (a fill) | |
| **Part** | A track's own named musical idea: "BASS A", "MEL B1", "DRUMS". Up to 16 bars; a part longer than 4 bars at 1/16 is a chain of patterns underneath, shown and edited as one | 64 patterns on the unit in all |

What goes away from today's model: the per-track lists A–P, REPS per entry, CHAIN, REST, scenes as a separate thing,
SONG OFF/ON/ONCE, and the shared numbered pool as something the user sees.
- **A section is the scene**, so PERFORM launches sections.
- **An empty cell is the rest.**
- **A part replaces both the pattern and the chain.**

Parts belong to a track. K1 on a cell only offers that track's parts, so the list stays short ("BASS A, BASS B, NEW,
COPY") instead of walking all 64 patterns on the unit.

## 2. Where composing lives: HOME becomes the song

**Proposal: HOME is the SONG screen.** HOME is already the all-tracks overview: one lane per track. A song timeline
is that same overview stretched across time. This fixes "composing" and "HOME needs love" in one place.

SELECT turns between two zoom levels, as it turns pages everywhere else:
- **SONG:** the whole song. Sections are columns as wide as their bars, tracks are rows, each cell a clip
  (mockup 1).
- **SECTION:** the section under the cursor. Each track's notes across that section's bars, like today's HOME lanes
  but for the whole section (mockup 2).

HOME tapped from anywhere comes back here, as today.

## 3. Controls on the SONG screen

The same jobs as everywhere ([DESIGN.md](../../DESIGN.md) rule 3), so nothing new to learn:

| Control | On SONG |
|---|---|
| **ALGORITHM** | Track: the row |
| **PRESETS** | Section: the column. Past the last section: **+ NEW** |
| **SELECT** | Zoom: SONG ⇄ SECTION |
| **K1 PART** | The cell's part: — (empty), the track's parts, then **NEW** (an empty part) and **COPY** (a variation of the cell's part, named A2, A3…) |
| **K2 BARS** | The section's length. **AUTO** by default: the longest part in it |
| **K3 REPEAT** | ×1–×16 |
| **K4 LOOP** | OFF / ON: play this section round and round (for editing it) |
| **PLAY** | Stopped: play from the start of the cursor's section (*what you see is what plays*). Playing: stop |
| **SHIFT + PLAY** | Jump to the cursor's section on the next bar while playing (today's FROM HERE) |
| **GLO + PLAY** | Play the song from the top (as today) |
| **SEQ** | Open the cursor cell's part to edit its notes (NOTES, FEEL, PATTERN as today). HOME comes back |
| **REC** | Record into the cursor cell's part. On an empty cell, makes a NEW part first |
| **SHIFT + PRESETS** | Stretch the selection over several sections (as on NOTES) |
| **SHIFT + OCT−** | Copy the selected sections (as on NOTES) |
| **SHIFT + OCT+** | Paste them **after** the cursor; everything after moves along. Copy then paste = duplicate |
| **SHIFT + EDIT** | Delete the selected sections; the gap closes (as on NOTES). One undo |
| **SAVE held** | Undo, as everywhere |
| **Keys, OCT− / OCT+** | Play the selected track and change its octave, as everywhere: you can always jam |
| **ENV, LFO, FX, EDIT, GLO, SEL** | Their pages for the selected track, as today |

**Moving a section** is copy, delete, then paste somewhere else (6 actions plus the cursor travel). The prototype
should test a quicker alternative: **hold EDIT and turn PRESETS** to drag the selected sections.

**Naming:** sections get letters automatically, and parts get names automatically ("MEL A", then "MEL A2" for a
copy). Typing a name ("INTRO", "CHORUS") uses today's NAME screen. **How to reach it is open:** every SHIFT + button
combo is taken already (SHIFT + a layer's button locks that layer), so it may come from a menu on the section
instead. Decide with the global gesture work.

## 4. A fill: the cell's ending

On the **SECTION** zoom, the cards change to the cell's details:
- **K1 PART**
- **K2 ENDING:** — or another of the track's parts
- **K3 END BARS:** 1–4, how many bars at the section's end the ending takes
- **K4 LOOP**

"DRUMS for 12 bars, then FILL for the last 4" stays one section. On SONG, the ending shows as a differently-shaded
tail on the clip.

## 5. Playing and finding your place

- **The header** (draft, until the header gets its own design) shows the play state, the section and the bar within
  it, the BPM, and whether the work is saved: `▶ B 3/16 · 124 · ■`.
- **The timeline** shows a playhead, and the playing section's tab on the ruler is lit.
- **Following:** while playing, the view keeps the playhead on screen. The cursor stays where you put it, so you can
  set up the next edit while it plays.
- **Jumping:** while playing, put the cursor on a section and press SHIFT + PLAY. The jump lands on the next bar, not
  mid-beat.
- **The footer** is empty in normal use: the panel takes its height. It speaks only when something waits on you (a
  capture to keep, a delete to confirm).

## 6. Performing, and keeping what you performed

- **PERFORM** (ARP held, or locked open as today):
  - **White keys** launch sections A–P. The section comes in at the end of the current one, or on the next bar (the
    LAUNCH setting, as today).
  - **Black keys 1–6** mute and unmute tracks, as today.
  - The screen shows the song's sections on one row, with the playing one lit and the queued one outlined.
- **Capture:** press REC while in PERFORM. Everything you launch and mute is logged from then on, with its bar.
- **At stop:** the SONG screen shows what you played as **outlined (not yet kept) sections**.
  - Playing the same section twice in a row became ×2.
  - A mute in the middle of a section split it, giving a copy with that track's cell empty (B', no new parts needed).
  - The footer says `OCT+ KEEP · OCT− DISCARD`.
  - KEEP replaces the song with what you played. Undo brings the old song back.

The log stays in RAM until stop, because flash can't be written while playing (about 256 events: launches and
mutes).

## 7. Takes: seeing what you'd keep

The same look as the capture. While you jam on a track that's playing (REC off), the notes you play show as
**outlined ghost notes** on the SECTION zoom, laid over the part as it would be after a TAKE. SHIFT + SAVE keeps them,
as today. This is the Groove OS behaviour the owner likes. It belongs to the take work, but composing uses the same
visual rule.

## 8. Saving, as far as composing goes

- **The header always shows the state:** saved to the project, changed since the last save, or being written.
- Writes still happen as today (the autosave on a quiet stop, SAVE › PROJECT by hand). What changes is that you can
  see them.
- **Open:** whether a project should save itself as well, not just the session. Part of the saving work, not decided
  here.

## 9. Draft rules for every screen

What composing needed, written as rules so the other screens can follow them later:

1. **ALGORITHM is the track, PRESETS the cursor along the screen's main axis, SELECT the page or zoom.** (today's
   rule 3)
2. **SHIFT + PRESETS selects a range; SHIFT + OCT− copies, SHIFT + OCT+ pastes after the cursor, SHIFT + EDIT
   deletes,** wherever something can be selected.
3. **Destructive edits are undoable instead of asking** (SAVE held), so there's no dialog in the way.
4. **Something not yet kept is drawn outlined;** OCT+ keeps it, OCT− throws it away (captures, takes, other pending
   choices).
5. **PLAY plays what you're looking at.**
6. **SEQ opens the selected thing's notes; HOME comes back.**
7. **The footer is silent unless something waits on you.**

## Assumptions (to check with the owner)

1. Section A in the reference song starts at bar 17, so it is 16 bars like B.
2. Each track keeps its own named parts. The shared pool stays underneath, because the 64-pattern limit is hard. Whether
   a part edited in one project changes in another is still open (02-models.md, question 2).
3. One song with long parts at a time is acceptable, since 64 patterns is the unit's total.
4. HOME can become the SONG screen. If not, SONG becomes a page in SEQ's family as today, and everything else here
   still holds.

## Open questions

1. **A sound per cell** (from stage 1's feedback, 2026-12-04). Today an entry can carry a sound: when the song reaches
   it, the track loads that sound (SONG's K2 › SOUND; DESIGN.md "An entry's sound"). In model C that would belong to a
   section's cell: "in B, track 2 plays MEL B with STRINGS". To decide in stage 3: does the part picker offer it (a
   second turn of K1, or K2 in the SECTION zoom), does it show in the cell (the timeline marks it with a cut corner at
   the entry's start), and does a copied section keep its cells' sounds (yes, as COPY+ keeps an entry's).
