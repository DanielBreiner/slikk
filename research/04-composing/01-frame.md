# Composing, step 1: the problem

## Goal

Make composing on the FM-1 work the way the owner thinks: one pattern per instrument, placed in time, as in FL
Studio's playlist, but simpler. Performing an arrangement live should feed straight into it.

**Success test:** the owner finishes a song like the chiptune soundtrack on the FM-1, without exporting to FL Studio.

## The reference song

The owner's chiptune soundtrack in FL Studio ([img/fl-reference.webp](img/fl-reference.webp)), as read from the
screenshot. The owner should confirm the bar numbers.

| Track | Section A (to bar 33) | Section B (bars 33–48) | From bar 49 |
|---|---|---|---|
| Square Bass | Square Bass A | Square Bass B | another clip |
| Triangle Melody | Triangle Melody A Variation 2 | Triangle Melody B Variation 1 | another clip |
| Drums | "Drums", a 4-bar pattern placed again every 4 bars | the same | the same |
| Triangle Harmony | Triangle Harmony A | Triangle Harmony B | another clip |

What this says about how the owner composes:
- **One row per instrument, one pattern per instrument per section.** Every track changes together at bar 33, so
  the sections are real even though FL has no section object.
- **Sections are long.** B is 16 bars. The bass, melody and harmony are each a single 16-bar pattern. Today a Skiff
  pattern holds 64 steps, so 4 bars at 1/16 (8 at 1/8); a 16-bar part would have to be a chain of four.
- **Short loops fill long sections.** The drums are one 4-bar pattern, repeated four times across a section.
- **Patterns have names.** Each name gives the instrument, the section and the variation ("Triangle Melody A
  Variation 2"). Skiff's patterns are numbers 01–64.
- **Variations are copies.** "Variation 2" implies copying a pattern and changing it.
- **The melody plays two voices at once** (parallel lines), so chords or two notes per step.

## Scope

**In:** how a song is organised; the song screen(s); building, editing and navigating an arrangement (insert,
delete, move, duplicate, repeat, length, names); playback (from here, looping a section, where am I); performing an
arrangement live and capturing it; long parts; the take preview (ghost notes) and save state where composing touches
them; the header and footer on these screens.

**Out, for now:** sound design and FM; the mixer and effects; MIDI; the SMK-37 keyboard version. The global
gesture rules (priority 3) only get drafted here as far as composing needs them.

## Constraints

- **Hardware:** a 240×240 screen; K1–K4; SELECT, PRESETS and ALGORITHM (encoders with no press); OCT− and OCT+;
  12 printed buttons; 27 keys. No arrow keys, pads or touch.
- **Firmware:** RAM, flash, pattern length, and how pattern switching works. These are being checked in
  [feasibility.md](feasibility.md).
- **Files:** existing projects should still load, converted if needed.
- **Upstream:** keep the sound engines untouched. The song code (bank.c, launch.c) will change.

## Yardstick tasks

Every candidate design gets measured on these. "Today" is the count from
[song-tasks.md](../01-inventory/song-tasks.md): one action is a press, a hold or one encoder click.

**The owner's tasks**

| # | Task | Today |
|---|---|---|
| O1 | Build the reference song's structure: 4 tracks, sections A and B of 16 bars, the drums a 4-bar loop | not counted; long parts need chains |
| O2 | Add a fourth instrument (the harmony) to an existing two-section song | not counted |
| O3 | Make "Melody A Variation 2" from Melody A and use it in the second A section | not counted |
| O4 | Perform a structure live (launch sections, mute parts), then keep it as the song | not possible: a performance can't be recorded |
| O5 | Loop section B while editing its melody; then play from bar 33 | not counted |
| O6 | Know at a glance whether the song is saved | not possible: nothing shows it |

**From the inventory**

| # | Task | Today |
|---|---|---|
| a | A 4-bar loop on 3 tracks, then intro → verse → chorus → verse → outro | 270 (113 of them arranging) |
| b | A chorus variation where only the drums change | 28–52 |
| c | Repeat the verse 4× | 13 |
| d | Swap two sections | 34 |
| e | Insert a section in the middle | 70 |
| f | Delete a section in the middle | 21 (or 12 with a silent gap) |
| g | See where you are, jump to the chorus | 0–5, then 4 |
| h | Perform the arrangement live | 39 to set up, 7 to play |
| i | Copy a song into a new project as a starting point | 7 (linked to the original) or 114 |
| j | Find unused patterns and clean up | 6 |

## Principles for this work (draft)

From [the owner's findings](../00-me/findings.md):
1. **Time is the shared axis.** Every track lines up on bars; changing the structure moves every track together.
2. **A pattern belongs to one instrument,** and has a name.
3. **What you see is what plays and what's saved:** the song position, what a take keeps, whether work is saved.
4. **One gesture per act,** the same on every screen. Nothing new that only works here.
5. **Less to read:** the screen shows the song, not instructions.
6. **Perform first, keep later:** playing an arrangement live is a way of writing it.
