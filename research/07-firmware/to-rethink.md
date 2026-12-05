# To rethink later

Things the UI review (ui-review-2026-12.md) turned up that a small fix won't settle. Each needs its own design pass.
They are noted here so the review's batches don't patch them piecemeal.

## The SHIFT map: an overhaul (the owner, 2026-12-05; higher priority)

Design document (first version, 2026-12-05): [design/shift-map/README.md](design/shift-map/README.md).

HOME held shows SHIFT's map over the page: a grid of cells, each a control and its job ("PRESETS / SOUND",
"+ SAVE / TAKE"). The review's P9 found its cells cryptic ("BUTTONS / PAGES", "HOLD ONE / ITS LAYER",
"OCT- + / OCTAVE"). The owner plans to overhaul the whole map instead of rewording cells, so P9's rewording was
reverted. This one comes before the others on this list. (The findings round 1 named the SHIFT map among the
screens with too much reading and too little relevance.)

## Action cards (the owner, 2026-12-05)

Design document (first version, 2026-12-05): [design/action-cards/README.md](design/action-cards/README.md).

On action pages (SAVE > USER, SLICES, AUTOMATION…) a card's value is the key that runs it: "OCT+" as SAVE's, SPLIT's,
CLEAR's value (the review's P9: instructions shown as values). A redesign could name what the action works on
instead ("AT 0.631 S" for SPLIT: it cuts at the slice's middle, see the design document), the key only in the footer. Decide it as one design for every action page.

## Recording (the owner, 2026-12-05)

Design document (first version, 2026-12-05): [design/recording/README.md](design/recording/README.md).

A thorough rethink of recording's UI and UX is planned. Start from these:
- **Several armed tracks.** Since 1.4.1 several tracks can be armed at once (so MIDI IN records each on its channel),
  and REC on an armed track disarms all of them. The owner finds this confusing and unintuitive.
- **Which track is armed.** The header's REC ring is filled when the selected track is armed and outlined when another
  one is, without saying which. The review's P5a puts a REC circle in place of an armed track's number on its HOME
  lane as a stopgap.
- Arming while stopped starts the transport (live recording), except on NOTES' piano roll, where it arms step
  recording.

## The position in the header (the owner, 2026-12-05)

Design document (first version, 2026-12-05): [design/header-position/README.md](design/header-position/README.md).

**Done (2026-12-05): V11**, the owner's pick: four beat pips (the clock's beat, the downbeat flashing) in place of
"1.2", and the strip on the header's bottom rows showing the selected track's loop when no song plays, as it shows
the song (commit e7bcd88).

- **"1.2" (bar.beat) isn't intuitive.** It is the selected track's position, 16 steps a bar and 4 a beat. Its meaning
  and its look need a rethink.
- **A visible beat.** The owner would like the downbeat to flash (the review's P5, "the beat has no mark"). Decide it
  together with the position's new look.

## SEQ's marks (the review's P11, 2026-12-05)

Design document (first version, 2026-12-05): [design/seq-marks/README.md](design/seq-marks/README.md).

SEQ draws one concept several ways, and a fix means picking one visual language for all its views (the piano roll,
the drum grid, the step tiles, PATTERN's graph, the SONG timeline):
- **The playhead** has 5 looks (an ACCENT line on the roll, a TEXT bar over the grid, a white tile, a dash under
  PATTERN's steps, a line on the timeline), **the cursor** 6.
- **The lock mark** has 3 looks (a tile's corner square, a dash over a grid column, a mark on the roll), one of them
  the playhead's glyph.
- **The pattern tag** has 3 colours, one of them REC red.

Done in the review: the repeat count is written one way, X2 (the SONG LENGTH card said "2 X").

## Engine graphics (the review's P13, 2026-12-05)

Design document (first version, 2026-12-05): [design/engine-graphics/README.md](design/engine-graphics/README.md).

ANALOG, WHEEL, FM6 and VOICE have graphics of their own. PHASE, LOFI, TRIO, GRAIN, PHYS, DRUM, NOISE, SLICE and
DRUM-X show the SKIFF sea, which says nothing about the knob turned. Each needs a drawing of what its knobs do (9
engines): a design task of its own, not a fix.

## The keys as buttons (the owner, 2026-12-05)

Design document (first version, 2026-12-05): [design/key-actions/README.md](design/key-actions/README.md).

Where the piano keys act as buttons (NAME, the layers, the DRUM grid), the screen names them by a letter ("C", "F") or
not at all, and the player has to find the key. NAME's keyboard is the worst case. A new pattern draws the keys as
keys (black over white, in place), with fixed home positions; the SHIFT map is likely to be built on it (D2's panel
plus the keys).
