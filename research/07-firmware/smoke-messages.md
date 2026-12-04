# Smoke check: messages (refusals and states)

Only the behaviours that changed. Emulator: http://localhost:8765/build/emu/?sample=average, Switch on.
SHIFT means HOME held. SONG means SEQ pressed until the footer reads 5/5.
"Before" is what 2.7.2 did.

## Refusals: one bar, held until you act

1. **Mid-pattern cut: the reason and the way out together, held.**
   SONG, PRESETS one notch right (cursor on bar 2), SHIFT + EDIT.
   - The top bar reads `T2: BAR 2 MID-PATTERN` in red, `USE BAR 1 OR 5` beside it, with a red rule under it.
   - Wait 5 s: it is still there. Turn any knob: it is gone at once.
   - Before: `T2: CAN'T CUT BAR 2`, then `MID-PATTERN` alone, both gone after about 3 s.

2. **Paste with nothing copied.**
   SONG after Switch on, SHIFT + OCT+.
   - `NOTHING COPIED` red, `SHIFT + OCT-: COPY` beside it.
   - Before: the two parts one after the other.

3. **A cut that worked, minus the copy.**
   SONG, PRESETS one notch right (bar 2), then SHIFT + PRESETS two notches right (range bars 2-4), SHIFT + EDIT.
   - The bars are cut (the footer reads BARS 2-9 after it). The top bar reads `CUT BARS 2-4` in the text
     colour, then `NOT COPIED: MID-PATTERN` in red.
   - Before: `CUT BARS 2-4`, then `NOT COPIED` alone, looking like a second note.

4. **Stop to edit.**
   SONG, PLAY, SHIFT + EDIT.
   - `STOP TO EDIT` in red over the whole bar while it plays (the position and BPM are hidden under it). It stays
     until you touch something, not 1.5 s.

5. **INSERT open.**
   SONG, hold OCT+ (INSERT opens), then hold SAVE.
   - `INSERT OPEN` red, `OCT+ PUT IN  OCT- CANCEL` beside it. OCT- cancels as before.
   - Before: `INSERT OPEN` as a 1.5 s note, no keys.

6. **TAKE too early.**
   After Switch on, stopped: SHIFT + SAVE.
   - `PLAY ONE LOOP FIRST` in red, held. Before: the same words as a 1.5 s note.

7. **Any other refusal** is the same red, held bar now (STOP TO SAVE, NOTHING TO CLEAR, EMPTY SLOT, NO NOTES ...).
   Not tried in the emulator; the ones below are the ones whose text changed:
   - SAVE > PATTERNS, a pattern the song uses, KNOB 4 on CLEAR, OCT+: `USED BY n ENTRIES` (it was `IN USE` from
     one of the two paths).
   - A layer open (SEQ held), another layer button: `ONE LAYER AT A TIME`, red.

## States: a mark that stays

8. **No sample.**
   HOME, ALGORITHM three notches right (T5 PIANO, SAMPLE), KNOB 1 (SET) far right to USR3.
   - T5's lane reads `NO SAMPLE` under its name (in red on an unselected lane's name line; ink on the selected
     band). A red no-file icon sits at the header's right.
   - Go to FX: the red icon is still in the header. Before: `NO SAMPLE` once, 1.5 s, then nothing anywhere.
   - KNOB 1 back to a built-in set: the marks go.

9. **External clock.**
   Hold HOME and let go (MENU), ALGORITHM to the MIDI tab, CLOCK, OCT+ (USB). HOME to close.
   - The header's `BPM` reads `USB` (TRS for TRS).
   - PLAY: after half a second it stops; `WAITING FOR USB CLOCK` red, `MENU > MIDI > CLOCK` beside it.
   - Touch anything: the bar goes, and `USB` stays red till a pulse comes or CLOCK is INT again.
   - Before: the two parts one after the other, then a plain BPM and silence.
   - Put CLOCK back to INT (MENU, MIDI, CLOCK, OCT-): `BPM` again.

10. **Saved only until power off.** Not on the emulator or a working unit: it needs the flash to be missing.
    The project letter box in the header is red, and SAVE says `SAVED` then `UNTIL POWER OFF` in red.
    Checked only in the renderer (scene state_ram).

## Not changed

Notes (PASTED BAR 4-7, LOADED, ZOOM ...), hints (HOLD SEQ: SHORTCUTS) and a note's hint after it
(COOKED 3, then HOLD SAVE: UNDO) work as before.
