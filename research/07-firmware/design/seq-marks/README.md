# One visual language for SEQ's marks (design doc, first version)

Topic: the review's P11 ([ui-review-2026-12.md](../../ui-review-2026-12.md)), noted in
[to-rethink.md](../../to-rethink.md) under "SEQ's marks". Written 2026-12-05 for the owner's review. Nothing here is in
the firmware: the three languages are prototype patches, rendered with the screen library's renderer.

Every picture below is a **real render** of the firmware (with a prototype patch applied where it says A, B or C),
except the three "rules" cards, which are **drawings**. Each caption says which.

Contents: 1 the problem, 2 what the marks mean to a player, 3 three languages (A colour, B shape, C place),
4 recommendation and open questions, 5 implementation sketch, 6 how to rebuild the pictures.

---

## 1. The problem

SEQ draws four ideas, and each view draws them its own way:

| Mark | What it says | Looks today |
|---|---|---|
| **Playhead** | "this step sounds now" | 6 looks |
| **Cursor** | "my knobs and keys act here" | 6 looks |
| **Lock** | "this step has its own value for some parameter" | 4 looks (one is the playhead's glyph) |
| **Pattern tag** | "you are editing this pattern / entry" | the selected track's colour: 6 colours, T1's vermilion all but REC red |

### 1.1 Inventory (from the code)

Colours (SKIFF, `tools/gen_ui_palettes.py`): TEXT = THEME = white, ACCENT = sky blue (61,155,255), MID = 70 % grey,
DIM = 42 % grey, REC = red (255,72,72), INK = the background (text on a fill). Track colours T1 vermilion (255,90,54),
T2 teal, T3 amber, T4 violet (149,128,255), T5 pink, T6 lime. Sizes are in panel pixels (the screen is 240 x 240).

| View (function) | Playhead | Cursor | Lock | Pattern tag / other |
|---|---|---|---|---|
| NOTES, piano roll (`ui_graph.c` `graph_roll`) | 1 px ACCENT line through the column's middle (x+6), under the notes | 1 px TEXT frame round the column; the cursor's notes ACCENT; the range the same frame | 7 x 2 THEME (white) dash under the step | accents are TEXT white bars (full row height); held keys ACCENT on the key strip |
| NOTES on a drum track, grid (`graph_grid`) | 10 x 3 TEXT bar on the top rail over the step | 1 px TEXT frame round the cell in the selected lane; the lane band RAISE; the lane's name ACCENT | 8 x 2 THEME dash on the same top rail (1 px above the playhead's bar) | accented hits THEME white, the same white as the cursor frame |
| FEEL, step tiles (`graph_tiles`) | the step number in **REC red** | the whole tile filled white (TEXT) | 4 x 4 INK square in the tile's top-right corner (MID on an empty tile) | chance / condition: the same 4 x 4 square, top-left |
| FEEL on a drum track | as the grid | as the grid | as the grid | |
| PATTERN, step bars (`graph_steps`) | 9 x 2 TEXT dash under the bar | 9 x 2 **ACCENT** dash under the bar, the same place | none | accents THEME white |
| SONG, timeline (`graph_song_tl`; `graph_song` is compiled out by `SKIFF_TL`) | 1 px TEXT line from the ruler down; a TEXT tick on the scroll bar | 1 px TEXT frame round the picked clip, plus the bar cursor: a TEXT tab on the ruler and a dotted TEXT line | none | the range a THEME bar on the ruler and dotted lines; an entry with its own sound a cut corner (TL_MARK) |
| AUTOMATION list (`graph_events`) | none | the list's THEME (white) bar | the word LOCK in THEME, AUTO in MID | no scroll mark (P12) |
| HOME lanes (`ui_home.c` `graph_tracks`) | 1 px TEXT line before the cell (INK on the selected band) | none (the selected track is the band) | none | the REC circle replaces an armed track's number |
| Header (`ui_blocks.c` `head_mark`, `draw_head_blocks`) | bar.beat in TEXT while playing | | | the tag ("2ND · B", "A-B · 02", on SONG "BAR 1 OF 8") in **the selected track's colour**, `T_TRK(song.sel)`, beside the REC circle in REC red |

The playhead's six looks: an ACCENT line, a TEXT bar, a red number, a TEXT dash, a TEXT line, a TEXT line before.
The cursor's six: a column frame, a cell frame, a white tile, an ACCENT dash, a clip frame with a ruler tab, a list bar.
The lock's four: a white dash under, a white dash over, a corner square, a word.

![Today's marks, view by view](img/now-marks-matrix.png)

*Real renders (current firmware), zoomed. Each view's playhead, cursor and lock, cut out of the scenes below.*

### 1.2 What goes wrong

Seen in the renders (the `mk_*` scenes put every mark on screen at once: playing, the cursor on another step, locks
on the cursor's step, the playhead's step and two others, the pattern tag in the header):

1. **Same glyph, two meanings.** On the grid the lock (a white dash) and the playhead (a white bar) sit on the same top
   rail, 1 px apart. When the playhead reaches a locked step they merge into one white blob.
2. **Same place, two meanings.** On PATTERN the cursor and the playhead are both a 9 x 2 dash under the bar; only the
   colour (ACCENT vs white) tells them apart.
3. **White means five things.** Cursor frame, accent notes, accent hits, lock dashes, the playhead on four views. The
   grid's cursor frame is **invisible on an accented hit** (a white frame round a white square, see the GRID: CURSOR
   cell above).
4. **REC red used for "playing".** The FEEL tiles mark the step playing with a red number. Red is reserved for
   recording and problems (DESIGN.md: REC; header refusals).
5. **The tag looks like REC.** On T1 the tag is vermilion, 17 dE from REC red (and 5 dE for a tritanope), right next
   to the red REC circle. On every other track it changes colour, so it never reads as "the tag".
6. **Lock vs chance.** On the tiles both are a 4 x 4 square, only the corner differs.
7. **ACCENT vs track colour.** ACCENT sky blue and T4 violet are 30 dE apart for normal vision, **9 for a protanope and
   3 for a deuteranope** (`tools/colours.py`). On a T4 drum grid an ACCENT mark is the colour of the hits.

![Every mark at once, today](img/full-now.png)

*Real renders, current firmware: the `mk_*` scenes and the library states each language changes.*

| pair (dE76, CIELAB) | why | normal | protan | deutan | tritan |
|---|---|---|---|---|---|
| REC / T1 vermilion | the tag on T1 vs REC | 17 | 14 | 13 | 5 |
| REC / T5 pink | the tag on T5 vs REC | 47 | 50 | 48 | 31 |
| ACCENT / T2 teal | an ACCENT mark on a T2 note | 73 | 55 | 58 | 19 |
| ACCENT / T4 violet | an ACCENT mark on a T4 hit | 30 | 9 | 3 | 25 |
| ACCENT / TEXT | cursor vs playhead today | 70 | 63 | 74 | 50 |

(Contrast on BG: TEXT 20, ACCENT 6.8, REC 6.0, MID 9.7, DIM 4.2. Simulation: Machado 2009, severity 1.)

![Colour blindness, today](img/cvd-now.png)

*Real renders, current firmware, run through a colour-blindness simulation (`tools/colours.py --cvd`): the T4 grid
and the armed T1 roll. Under PROTAN and DEUTAN the violet hits turn sky blue; the vermilion tag and the REC circle are
the same red.*

### 1.3 What each mark has to live with

- **Track colours** fill notes, hits, tiles, clips and the selected band. A mark drawn *on* them must work on all six
  (amber and lime are light, vermilion and violet mid).
- **The selection**: the cursor grows into a range (SHIFT + PRESETS) on NOTES and FEEL; picked notes are lit inside it.
  The cursor's language must stretch to a range.
- **Accents** are drawn white today (roll, grid, PATTERN). If white is the cursor, accents need another cue.
- **Dim = no effect.** DIM means "this does nothing". A lock on an empty step **does** act: `motion_step` applies a
  step's locks when the step plays, notes or not (`seq.c` `seq_fire` passes `play` unless chance or a condition skips
  it). So a lock on an empty step is MID, never DIM. (This also means: a lock on a step that chance skips does nothing
  on that pass; the mark can't show that, and shouldn't try.)
- **REC red** is for recording and problems only.
- **The knob just turned** is a whole ACCENT card. ACCENT is "the one active thing" (P1); the playhead and the cursor
  both claimed it.
- **Room**: rows are 5 px on the roll, cells 12 px on the grid, 6 px cells on HOME. A mark must fit in 2-4 px.

---

## 2. What the marks mean to a player

- **Playhead: time.** It moves by itself, many times a second. It answers "where are we?" while listening, from arm's
  length. It must be the easiest thing to find, and must never be mistaken for something you can edit. It is there
  only while playing.
- **Cursor: you.** It moves only when you move it. It answers "what will this knob change?". You look at it when you
  are about to turn something, close up. One per screen (or one range).
- **Lock: data.** A property of a step, like its notes. It answers "does this step do something special?". Secondary:
  you scan for it when you hunt a sound that changes, not all the time. Quiet but findable.
- **Pattern tag: where you are in the song.** A label, read once when you arrive. It belongs to the header, and should
  read as text, not as a state.

**Together.** Playing with the cursor parked and locks around is the normal case. The worst cases are the overlaps:
the playhead on the cursor's step, the playhead on a locked step, the cursor on a locked or accented step. Each pair
must still read as two things. And at a glance (a second, at arm's length) only the playhead has to pop out; the
cursor next; the locks only when looked for.

So a good language ranks them: **playhead loudest, cursor clear, lock quiet, tag plain text**, and keeps the three
step marks apart by more than colour.

---

## 3. Three visual languages

All three share four changes, because each one fixes a problem whatever the language:

1. **The playhead never uses REC red** (the tiles' number goes back to MID or TEXT).
2. **The pattern tag is never in the track's colour.**
3. **Accented notes on the roll are the taller bar in their own colour** (the full 5 px row, where a plain note is
   3 px), not white. White then means the selection (the cursor's and the picked notes). The grid's and PATTERN's
   accents stay white for now (they are big shapes and don't collide), see the open questions.
4. **The cursor's notes on the roll are white, not ACCENT**, so ACCENT is free for "now".

![Accents and picked notes, all languages](img/pairs-accents.png)

*Real renders: `roll_ties` (accented notes) and `notes_pick` (picked notes) today and in A, B, C. Accents are now
the taller bar in the track's colour; the selection is white.*

The languages differ in **what tells the marks apart**: A by colour, B by shape, C by place.

![All views, all languages](img/closeups-all.png)

*Real renders, zoomed: each view's marks today and with each prototype patch. Rows: the roll, the drum grid, the FEEL
tiles, PATTERN's bars, the SONG timeline, the AUTOMATION list, HOME's lanes, the header. Scenes `mk_*` from
`patches/00-scenes.patch`.*

### A. Colour roles: one colour, one meaning

![A's rules](img/legend-a.png)

*Drawing: A's three marks on a note.*

**Rules**
- **Playhead = ACCENT, and nothing else is ACCENT** among the marks (held keys too: they also mean "sounding now").
  In a column view (roll, grid, HOME, timeline) a 2 px ACCENT line at the step's start, through the view; in a tile
  view (FEEL, PATTERN) a 2 px ACCENT bar under the step, and the step's number in ACCENT.
- **Cursor = a 1 px TEXT frame** round the step's box in every view (the roll's column, the grid's cell, the tile 2 px
  out, the PATTERN bar, the timeline's clip). A range is the same frame, longer. Lists keep their white bar (the list
  idiom of the whole UI).
- **Lock = a 3 x 3 square**: INK in the top-right corner of a note's tile or bar (FEEL, PATTERN), MID under the
  column (roll) or over it (grid).
- **Tag = TEXT.**
- AUTOMATION: the rows of the step playing get a 3 px ACCENT bar at their left. HOME: the line is ACCENT (INK on the
  selected band).

**Mockups**

![A next to today](img/closeups-a.png)

*Real renders: today (left), A (right). `patches/A-colour-roles.patch`.*

![A, every affected state](img/full-a.png)

*Real renders, A: every view and the library states it changes.*

**Pros**
- The smallest change: most views keep their shapes; it recolours and moves a few pixels. About 35 lines added, 25 removed.
- Easy to say and teach: "blue is now, white is you, grey is data".
- Fixes the merged glyphs on the grid and PATTERN, and the REC-red number.

**Cons and conflicts**
- **Colour carries the meaning**, so colour blindness bites: under protan/deutan the ACCENT line is the blue of T4's
  hits (`cvd-a.png` below). It is saved only because the line sits in a gap between hits.
- The playhead still has two shapes (a line in column views, a bar in tile views).
- The cursor frame is still white on white on an accented grid hit, and white next to the lock dashes and accents.
- Lock and chance on the tiles are still two squares in two corners.
- ACCENT on HOME's selected band is not readable, so the band needs INK: one more exception.

![A under colour blindness](img/cvd-a.png)

*Real renders, A, the T4 grid through the simulation: under PROTAN and DEUTAN the playhead and the hits are one blue.*

**Cost**: small (half a day of code, then the golden). **Risk**: low technically; the CVD issue stays.

### B. Glyphs: one shape, one meaning

![B's rules](img/legend-b.png)

*Drawing: B's three marks on a note.*

**Rules**
- Marks are monochrome (TEXT; INK on a fill; MID for locks). Colour stays the tracks'; ACCENT is left to the knob just
  turned.
- **Playhead = a caret ▼ (5 x 3 px) pointing at the step**, above it, in every view; in the roll and the grid its
  column is also lifted (SURF 14 % toward TEXT), so it is found from afar. The timeline: the caret on the ruler and the
  1 px line under it. AUTOMATION: a ▶ caret at the left of the rows on the step playing. HOME: the caret over the cell.
- **Cursor = its four corners** (L-shaped, 3-4 px arms) round the step's box: the column, the cell, the tile, the bar,
  the clip. A range: the corners round the whole range.
- **Lock = a round dot** (4 x 4 with the corners off): INK on a note's tile or bar, MID under the roll's column, over
  the grid's.
- **Tag = TEXT in a MID outlined box** (a chip).

**Mockups**

![B next to today](img/closeups-b.png)

*Real renders: today (left), B (right). `patches/B-glyphs.patch`.*

![B, every affected state](img/full-b.png)

*Real renders, B: every view and the library states it changes.*

**Pros**
- **Works with no colour vision at all**: every mark is told apart by shape (`cvd-b.png`).
- One playhead and one cursor, the same in every view.
- The lifted column is the most "at a glance" playhead of the three on the roll and the grid.
- The dot and the chance square differ by shape.

**Cons and conflicts**
- A 5 x 3 caret is small at arm's length; on HOME it nearly vanishes, and INK on the selected band is hard to see.
- Corners read less firmly than a frame, and on the roll they are only at the column's ends (no sides).
- The tag's box looks like the header's project box (a letter in a MID frame): two boxes, two meanings.
- The most pixels to place by hand (carets, corners, dots in each view): every one needs its own spacing.

![B under colour blindness](img/cvd-b.png)

*Real renders, B, the T4 grid through the simulation: the caret, the lifted column, the corners and the dots read in
all four.*

**Cost**: medium (a day, helpers `mk_caret`, `mk_corners`, `mk_dot`; +80 -30 lines). **Risk**: legibility of the
small glyphs on the real panel; needs a hardware look.

### C. The rail: one place, one meaning (the timeline's ruler everywhere)

![C's rules](img/legend-c.png)

*Drawing: C's three marks on a note; the grey strip on top is the rail.*

The SONG timeline is the view that reads best today: a ruler on top, the cursor a tab on it, the playhead a line down
from it. C gives every step view the same **rail**: a 4 px strip over the steps (the roll's and grid's top margin,
over each row of tiles and each row of PATTERN's bars), a cell per step. A step's marks live in its cell on the rail;
the notes, hits and tiles underneath stay clean.

**Rules**
- **Playhead = an ACCENT block filling the step's rail cell**, plus, in a column view (roll, grid, timeline), a 1 px
  ACCENT line down from it (under the hits). AUTOMATION: the block in the row's left gutter. HOME: a 2 px block over
  the cell (INK on the band).
- **Cursor = a TEXT tab filling the rail cell**, plus the 1 px TEXT frame round the step (as today on the roll and the
  grid). Playhead and cursor on the same step: the cell split, TEXT over ACCENT.
- **Lock = a 2 px notch at the cell's right end**: MID on the empty rail, INK on a tab or a block.
- **Tag = TEXT, after the track's number in its colour** ("1 2ND · B"): the colour never alone (DESIGN.md's rule for
  track colours), and a numeral, not a red word.

**Mockups**

![C next to today](img/closeups-c.png)

*Real renders: today (left), C (right). `patches/C-rail.patch`.*

![C, every affected state](img/full-c.png)

*Real renders, C: every view and the library states it changes.*

**Pros**
- **No collisions by construction**: the marks share no pixels with notes, hits or tiles. The cursor no longer
  disappears on an accented hit; the lock is not confused with chance (different place); the playhead can't merge
  with a lock (block vs notch in one cell).
- **Coded twice**: by place (the rail) and colour (ACCENT block, TEXT tab), and by form (block, tab, notch). Under
  CVD the playhead block is still "the filled cell that moves" (`cvd-c.png`).
- It is the timeline's existing language, so SONG barely changes and the step views learn from it: one model for the
  whole of SEQ.
- Scanning for locks is easy: one row of notches.
- Ranges stretch naturally (a run of tabs), as the timeline's range already is.

**Cons and conflicts**
- Costs height: 4 px over the roll and the grid (they fit in today's margins), 7 px over each row of tiles and of
  PATTERN's bars (they fit, but the tiles' block is less centred).
- One more strip on screen; on the tiles it is busy.
- The ACCENT line in the grid still meets T4's blue under CVD (the block saves it). See the recommendation.
- The tag's extra number needs the header's shortening (`head_mark_short`) to count it: the prototype collides with
  the BPM on SONG ("124 BPM2 BAR 1 OF 8").

![C under colour blindness](img/cvd-c.png)

*Real renders, C, the T4 grid through the simulation.*

**Cost**: medium (a day; helpers `mk_rail`, `mk_cell`; +60 -26 lines). **Risk**: low; the rail's ground colour and
height want a hardware look.

### Side by side

| | A colour | B shape | C place |
|---|---|---|---|
| playhead looks | 2 (line, bar) | 1 (caret, + lifted column) | 1 (block, + line in columns) |
| cursor looks | 1 frame (+ list bar) | 1 corners (+ list bar) | 1 tab + frame (+ list bar) |
| lock looks | 1 square, 2 colours | 1 dot | 1 notch |
| tag | TEXT | TEXT in a box | number + TEXT |
| safe without colour | no | yes | mostly (place + form) |
| collisions left | cursor on a white hit; lock vs chance | tag box vs project box | none in the step views |
| at a glance (playhead) | good | best on roll/grid, weak on HOME | good |
| states changed | 104 | 120 | 107 (of 421, 8 of them new) |
| code (patch) | +33 -24 | +80 -30 | +60 -26 |

---

## 4. Recommendation

**C, the rail**, with one piece of B: in the roll and the grid, the playhead's column is **lifted** (as in B) instead
of the 1 px ACCENT line. Reasons:

1. **It removes the collisions instead of recolouring them.** Every problem in 1.2 except the tag comes from marks
   drawn on or next to the content in the same white. The rail gives them a place of their own.
2. **It does not rely on colour alone.** Place, form and colour all differ. The lifted column replaces the only part
   of C that leaned on ACCENT against track colours (the line through T4's hits).
3. **It extends what already works.** The timeline is SEQ's clearest view and the newest; C makes the step views
   speak its language rather than inventing a fourth.
4. **It ranks the marks right**: the moving filled block (and lifted column) is the loudest, the white tab and frame
   next, the notches quietest, the tag plain text.

A is the fallback if the owner wants the smallest change now; it fixes the worst offenders (merged glyphs, REC-red
number, tag) in half a day, and C can follow later because A's colour roles are C's.

### Open questions for the owner

1. **The 7 px over the tiles and PATTERN's rows**: acceptable, or should the tiles shrink (44 to 40 px tall)?
2. **Accents**: is "the taller bar in its own colour" enough for the roll? And should the grid's and PATTERN's white
   accents follow (a lighter tint of the track colour), so white means only "you" everywhere?
3. **The selected band on HOME**: the playhead there must be INK, not ACCENT. Fine, or should HOME's playhead be a
   lifted column too?
4. **The tag**: "1 2ND · B" (C), plain TEXT (A), or no tag at all when the footer already names the track?
5. **The AUTOMATION list**: should the rows of the step playing be marked at all (a list is not a timeline)? And
   should its cursor stay the white list bar (the UI's list idiom) or become a frame?
6. **The knob just turned** is a whole ACCENT card. With ACCENT = "now" for the playhead, keep both (they are never
   in the same place), or move the turned knob to TEXT?
7. **Locks on steps that chance may skip**: a lock acts only when its step plays. Mark nothing (as all three do), or
   draw such a lock's notch hollow?
8. **PATTERN and HOME show no locks today.** A, B and C add them to PATTERN; none to HOME. Agreed?
9. **The LEDs** (SCALE LEDS, step keys) also show a playhead and a cursor. Out of this doc's scope; should they follow?

---

## 5. Implementation sketch (for C + the lifted column)

**Files and functions**
- `firmware/src/ui_graph.c`
  - new helpers near `bar_x`: `mk_rail(x, y, w)`, `mk_cell(x, y, w, cur, play, lock)`, `mk_col(x, y, w, h)` (the
    lifted column), with the colours in one place (rail ground `ux_mix(T_SURF, T_TEXT, 8)`, lift 14 %).
  - `graph_roll`: the rail at `PR_Y0 - 7`; the cells in the marks loop; the lock dash under the step goes; the cursor's
    and picked notes TEXT; `pr_bars`: an accent the full row in its own colour.
  - `graph_grid`: the rail at y 1; the lock dashes and the playhead bar go; the lane name TEXT (not ACCENT).
  - `graph_tiles`: the rail per row of 8; no white tile (a frame); the number MID always (no `T_REC`); the corner
    lock square goes (chance keeps its corner).
  - `graph_steps` (PATTERN, the FREE TAKE picker, MENU's strip): the rail per row (not on the small strip, `sm`); the
    two dashes go.
  - `graph_song_tl`: the position line and scroll tick ACCENT, a block on the ruler.
  - `graph_events`: the block in the gutter of rows on the step playing.
  - `graph_signature`: hash the locks for GR_STEPS too (today only the roll and the grid), and `seq_idx` for
    GR_EVENTS while playing, so PATTERN and the list redraw when a lock or the playhead changes.
- `firmware/src/ui_home.c` `graph_tracks`: the block over the cell (INK on the band). `home_sig` already hashes
  `seq_idx`.
- `firmware/src/ui_blocks.c`: the tag in TEXT after the track's number; `head_mark_short` and the room check in
  `draw_head_blocks` must count the number's width (the prototype overlaps the BPM on SONG).
- `DESIGN.md`: the palette table (ACCENT is sky blue now, not white), the HOME table's Playhead row, a short "SEQ's
  marks" section with the rules above. `tools/gen_ui_palettes.py`'s docstring: ACCENT = the playhead and the knob
  turned, not the cursor.

**Tests**
- `tests/ui_golden.txt`: about 107 states change (all NOTES, FEEL, PATTERN, SONG while playing, the header with a tag,
  every HOME while playing). `UI_GOLDEN_UPDATE=1 sh tests/run_tests.sh`, review the PNGs in `build/ui_new/`, commit.
- Keep the `mk_*` scenes from `patches/00-scenes.patch` in `tests/ui_render.c` (and number them in
  `tools/screens/numbers.tsv`, section 10): they are the one place every mark is on screen at once.
- Lint hooks: the rail cells are a row of 16 like the step bars; add
  `GFX_HOOK_ALIGN(0, 0, 240, 0, AL_H | AL_CELLS | AL_N(16), "SEQ rail cells centred")` where a rail is drawn (roll,
  grid, PATTERN) and `AL_N(8)` for the tiles' rails, so a later layout change can't shift the cells off their steps.
  No text moves, so the text hooks stay.
- The prototype patches were rendered only through the screen library; `tests/run_tests.sh` (the overlap lint, the
  host tests) was not run, since it needs the SDK set up.

**Effort**: about a day for the code, half a day for the golden review and DESIGN.md, plus a look on the hardware
(the rail's grey, the 2 px notch, the lifted column's 14 %).

---

## 6. How to rebuild the pictures

```
./build.sh                       # or tools/build.py generate(): build/gen (the fonts need PIL)
git apply research/07-firmware/design/seq-marks/patches/00-scenes.patch          # the mk_* scenes (tests only)
python3 research/07-firmware/design/seq-marks/tools/render.py now
git apply research/07-firmware/design/seq-marks/patches/A-colour-roles.patch     # then render.py A, git checkout -- firmware
#   (B-glyphs.patch: render.py B; C-rail.patch: render.py C)
python3 research/07-firmware/design/seq-marks/tools/make_sheets.py              # img/*.png
python3 research/07-firmware/design/seq-marks/tools/colours.py                  # the contrast and dE tables
```

The patches apply to `ux/research` at 7a98bf9 (the scenes patch on `tests/ui_render.c`, each language on
`firmware/src`). The tools need no PIL.
