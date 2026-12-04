# Song building today: the model (as-is)

What a user has to understand to arrange a song on Skiff today, from the user's side, with enough rigour that a
redesign can be judged against it. **No redesign proposals here.** Companion files:
[song-tasks.md](song-tasks.md) (walkthroughs with action counts) and [song-notes.md](song-notes.md) (code/doc
disagreements, open questions).

Sources: `firmware/src` (bank.c, launch.c, ui.c, ui_input.c, ui_graph.c, ui_draw.c, ui_blocks.c, ui_layer.c, project.c,
params.c, editor_song.c), DESIGN.md (sections "Patterns, lists and the song", "SEQ › SONG", "A song you can follow…",
"SAVE › PATTERNS", "PERFORM layer and live switching"), the Learn manual (web/learn/index.html, chapters 14 *Patterns
and the song*, 15 *Perform*, 17 *Projects*) and the mockups the upstream author picked from (design/mockups/v2_songs.png,
v2_chainmark.png, rest_sheet.png). **Where code and docs disagree, the code is described**; the disagreements are in
song-notes.md. Citations are `file:line` in `firmware/src` unless another path is given.

---

## 0. The model in one paragraph

There is no "song" object and no "section" object. There are **six independent track lists** of 16 slots (**entries**
A–P). Each entry points at a **pattern** by number (01–64) in a **pattern pool shared by every project on the unit**,
or is a **REST**, or is empty, and carries a repeat count (**REPS**, or **CHAIN** into the next entry) and optionally a
**sound**. Each track is "on" one entry at a time. With **SONG OFF** each track loops the entry it is on; with **SONG
ON** each track walks its own list, moving on at *its own* pass end after the entry's REPS; **SONG ONCE** walks every
list once from the top and stops. Changes of entry while playing are **staged** and land at a **LAUNCH** point.
**Scenes** are 16 snapshots of "which entry each track is on + mutes", recalled live from the **PERFORM** layer; they
are not part of the song timeline. Patterns save themselves (to the pool) when the unit is quiet; the lists, scenes and
SONG mode live in the **project** (4 slots) and the autosave. "A section" exists only in the user's head, as entries in
the same column that happen to have the same length.

---

## 1. Where things live and when they are written

| Data | Lives in | Persisted where | When it is written | Shared across projects? |
|---|---|---|---|---|
| Pattern content (64 steps, LEN DIV SWING GATE DIR, automation, locks) | Flash pool, 64 records (bank.c:1-34); the track's RAM steps while it is on it; up to 6 changed patterns waiting in RAM (`pend_*`, bank.c:63-68) | Pool flash (20 sectors) | At the autosave's quiet stop (stopped, nothing sounding, no button held, 2 s idle, ≥20 s since the previous round: project.c:1745-1760, 1952-1999), at a project save/load/NEW (`keep_all`, project.c:1395, 1607, 1893), at a stopped entry switch (`ent_go` → `trk_keep`, bank.c:968-987), and at a COPY of the track's own pattern (bank.c:1834) | **Yes**: every project, the autosave and the web editor see the same 64 |
| The lists: entries (pattern id or REST, REPS/CHAIN), entry sounds, the entry each track is on, SONG mode, the 16 scenes | One RAM struct `lists` (ui.c:1487-1493) | The autosave object (session) and, on SAVE, a project slot (project.c:1372-1376) | Autosave as above; a project slot only on an explicit SAVE › PROJECT save | No: per project |
| Which pattern a track's RAM steps came from (`trk_pid`) | RAM (ui.c:1494) | No (rebuilt on load from `lists.cur`) | — | — |
| KNOB 1's entry and KNOB 2's pick on SONG (`sg`) | RAM (ui.c:389-398) | No | — | — |
| LAUNCH point (LOOP/BAR/BEAT/NOW), PERFORM's KEYS (TRACK/SCENE) | Unit settings (ui_layer.c:502-517) | Settings flash, when the layer closes | — | Unit-wide, not per project |
| Staged launches and mutes (`launch_q`, `mute_arm`) | RAM (launch.c:22-45) | No; dropped by a project load (launch.c `launch_drop`) | — | — |
| Undo ring (6 copies) | RAM (ui.c:1433-1435) | No; cleared by a project load/NEW | — | — |
| Projects | 4 slots A–D (project.c:284) | Flash | Explicit SAVE only | — |

---

## 2. Concepts

Each concept: **what it is**, **where it lives**, **create / edit / delete**, **where it shows**, **controls**. "SONG"
below means the page SEQ › SONG (the 5th and last SEQ page: params.c:595-601).

### C1. Track (context)
- Six tracks T1–T6, each with a sound and the steps it is playing now. ALGORITHM selects the track on every page, one
  track per detent (ui_input.c:2620-2621). Everything on SONG acts on the **selected** track's row only.
- Shows: a row per track on SONG and PERFORM (all six rows: ui_graph.c:2027; ui_layer.c:1093).

### C2. Pattern
- **What:** a track's notes exactly as they play: 64 steps (chords, velocity, accent, slide, chance, ratchet/flam,
  conditions, nudge, per-note ties, drum hits), LEN (1–64, default 16: params.c:129), DIV, SWING, GATE, DIR, and the
  track's automation and locks. **Not** the sound. 888 bytes (bank.c:7-16).
- **Max length:** 64 steps = 4 bars at 1/16. Longer phrases need REPS or a CHAIN (C12). (The longer-pattern question
  #45 was answered "64 steps stay": design/mockups/v2_songs.png §6.)
- **Lives:** the pool (C3); while a track is on it, also as the track's RAM steps.
- **Created:** (a) by playing/recording/step-entering into a track that is on no pattern; it becomes a pattern when
  first *kept* (C5), taking the first free number (bank.c:820-841, 388-396); (b) NEW on SONG's KNOB 2 (empty, with the
  track's LEN DIV SWING DIR, GATE 100 %: bank.c:1699-1716, 1790-1797); (c) COPY / COPY+ on SONG (C15).
- **Edited:** only through a track that is *on* it (NOTES, FEEL, PATTERN, AUTOMATION, REC, TAKE, SEQ TOOLS). There is no
  way to edit or even audition a pattern no track is on.
- **Deleted:** SAVE › PATTERNS CLEAR (only when nothing uses it) or CLEAR UNUSED; KNOB 2 CLEAR on SONG erases it when
  the cleared entry was its last user (C21, C22). EMPTY keeps the number but erases the notes.
- **Shows:** its number in a tile on SONG; in the header of NOTES/FEEL/PATTERN/AUTOMATION as `C · 06` (+ `· 2x` when
  more than one entry *of this project* names it; `A-B · 02` on a chain) (ui_blocks.c:20-60); a tile on SAVE ›
  PATTERNS.

### C3. The pattern pool (64)
- **What:** 64 numbered slots 01–64 in flash, **shared by every project**, the autosave and the web editor
  (DESIGN.md "The pool"; bank.c:1-6).
- **Numbering rules:** a new pattern (recorded, NEW) takes the **first free number** (`pool_alloc`, bank.c:388-396); a
  COPY takes the **first free number after its original**, wrapping (`pool_free_after`, bank.c:398-408). Numbers never
  move. Because the pool is shared, numbers from different projects interleave.
- **Shows:** SAVE › PATTERNS: an 8×8 grid; a kept pattern is its number in a tile, TEXT if something uses it, MID with
  a DIM outline if nothing does; an empty number is a dot (ui_graph.c:1960-2000). Cards: PATTERN, LENGTH, USED, ACTION
  (ui_draw.c:1006-1023).
- **Controls (PATTERNS page):** KNOB 1 (or PRESETS) the number; KNOB 4 ACTION = CLEAR / EMPTY / UNUSED; OCT+ does it
  after a dialog, stopped only (ui_input.c:1580-1583, 1710-1738).
- **Limit:** PATTERNS FULL when no number is free or (playing) no RAM slot is free; the save, load, launch or song move
  that would need one doesn't happen (DESIGN.md "PATTERNS FULL").

### C4. "USED" (who references a pattern)
- **What:** `pool_refs` = entries naming it in the current lists + entries naming it in the 4 saved project slots + a
  track sitting on it that no entry names (bank.c:1648-1657, project.c:1155-1173).
- **Not counted:** the header's `· 2x` counts only the current lists (ui_blocks.c:50-56); nothing shows *which*
  project or entry uses a pattern except the CLEAR ENTRY dialog's text (bank.c:1925-1974).

### C5. Keeping ("patterns save themselves")
- **What:** there is no pattern save. What a track has is written back into the pattern it came from (or a new number)
  when *kept*. Kept at: the autosave's quiet stop; a project save/load/NEW; a stopped entry switch; a COPY of that
  entry; a swap while playing (what went out is kept, bank.c:1078-1147). Up to 6 changed patterns wait in RAM while
  playing (`PEND_N`, bank.c:63).
- **User-visible consequence:** steps recorded on a track that is on no pattern (a new project, an emptied entry) are
  **not a pattern and not on SONG** until kept: the entry shows a dot, COPY/COPY+ are not offered (ui_input.c:1456-1457),
  and the number appears seconds later (2 s of quiet after stopping, up to ~20 s because of the autosave's gap).
- **Where it lands:** the entry the track is on; if that entry already names another pattern, the **first empty entry**
  of the list (and the track moves there) (`trk_name`, bank.c:805-818).

### C6. Track list
- **What:** 16 entries A–P per track (NENT, core.h:467), stored as 2 bytes each + 2 sound bytes (ui.c:1482-1493).
- **The list's extent** (what SONG ON plays): from the first entry that is a pattern or REST to the last one
  (bank.c:1324-1349). Everything outside is ignored.
- **Shows:** SONG (pattern numbers, no letters) and PERFORM (letters A–P, no numbers) — two views of the same list
  with different labels (ui_graph.c:2004-2120; ui_layer.c:1042-1137).
- **No operations on a list as a whole** except CLEAR SONG (all lists, C23) and COPY+ of a chain. No insert, move,
  delete-and-close-up, or copy of a list or a column.

### C7. Entry
- **What:** one slot of a list: a pattern reference **or** REST **or** empty; a REPS byte (1–16) or CHAIN; an optional
  sound (C13). The REPS byte and the sound belong to the **slot**, not to the pattern.
- **Created/edited:** SONG page: KNOB 1 picks the entry (A–P; PRESETS does the same: ui_input.c:1958-1961), KNOB 2
  picks what to put in, **OCT+ does it**; KNOB 3 sets REPS directly (no OCT+) (ui_input.c:1472-1499).
- **Deleted:** SHIFT+EDIT (C21) or KNOB 2 CLEAR (C22). Both empty the pattern/REST and sound; **neither resets the
  REPS byte** (bank.c:1037, 1981; ui_input.c:1640), so a re-filled slot inherits the old REPS.
- **Shows (SONG):** a 13×15 px tile with the 2-digit pattern number; filled in the track's colour = the entry the track
  is on; outlined = staged next; ticks under it = REPS (at most three ticks: 4x–16x look the same, ui_graph.c:2114);
  top-right corner cut = has a sound; a box behind several tiles = a chain; the selected track's row is a band of its
  colour; KNOB 1's entry is white and **hides** the "playing" fill (ui_graph.c:2088-2089).

### C8. "The entry a track is on" (current entry)
- **What:** `lists.cur[k]`; the track plays that entry's pattern. Saved with the project, so a loaded project resumes
  each track where it was. A track can also be on **no entry's pattern** (unkept steps; the entry it was on emptied):
  then `bank_cur` is "none" (bank.c:989-995).
- **Changed by:** OCT+ with no pick on SONG (= PLAY the entry), a PERFORM key, a scene, the song advancing, GLO+PLAY /
  SONG ONCE rewind, SHIFT+PLAY, SET on that entry, a project load, NOTES' cursor past a chain part's end (stopped).
- **Shows:** filled tile (SONG, PERFORM); the header of the SEQ edit pages (`C · 06`).

### C9. Empty entry
- **What:** no pattern, no REST. **Inside the list's extent it is a rest** (silence for REPS passes of the track's
  current LEN/DIV); **outside it is skipped** (bank.c:1176-1188, 1324-1351; DESIGN.md "SONG ON").
- **Shows:** a dot outside the extent; a bare dash inside it (ui_graph.c:2071-2085). REPS can be set on it (KNOB 3).
- Recording into an in-list empty entry makes a new pattern there.

### C10. REST
- **What:** an explicit rest entry (stored as 65, `PAT_REST`, core.h:469). Extends the list's extent, so a track can
  start later or end sooner (C9's in-list rule then applies). Length = REPS × the track's current LEN/DIV at that time
  (`stage_entry`, bank.c:1176-1188; the bar display instead uses the pattern before it, wrapping: bank.c:485-499).
- **Created:** KNOB 2 → REST (just before 01) + OCT+. **Deleted:** SHIFT+EDIT, or KNOB 2 CLEAR (at once, no dialog
  for a REST: ui_input.c:585-586).
- **Shows:** a tile with a dash (lit while on it) (rest_sheet.png, pick B).
- **Scenes ignore it:** a track on a REST is stored in a scene as "leave this track as it is" (C20).

### C11. REPS
- **What:** passes an entry plays before the list moves on, 1–16 (ui.c:1502-1506). Counts passes of *that track's*
  LEN, so tracks of different LEN need different REPS to stay together.
- **Edited:** KNOB 3 on SONG, live, immediately, no OCT+, no undo. Ticks under the tile, three at most.
- **Belongs to the slot:** SET/COPY of another pattern into the slot keeps the slot's REPS; COPY+ copies REPS to the
  new slot (bank.c:1840-1843).

### C12. CHAIN
- **What:** KNOB 3 turned below 1x on an entry that has a pattern/REST and a slot after it (ui_input.c:1491-1494).
  Consecutive entries on CHAIN plus the one they end on play and edit as one long pattern (each part keeps its own
  LEN/DIV/SWING) (`ent_link`/`ent_block`, bank.c:532-549). An empty entry ends a chain. KNOB 3 right again splits.
- **Playback:** SONG OFF loops the whole chain; SONG ON/ONCE play it once through, the **last part's REPS repeat the
  whole chain** (bank.c:1336-1341). A launch onto any part starts at the chain's first part (bank.c:1246-1247).
- **Editing:** NOTES counts steps through the parts (NOTES 71), notes can tie across parts; stopped, moving the cursor
  past a part's end moves the track to the next part (`chain_cursor`, bank.c:1404-1413).
- **Shows:** tiles on a dimmed box of the track's colour (v2_chainmark.png pick A); header `A-B · 02`.
- **Quirk:** CHAIN can be set when the next slot is empty; it shows CHAIN, plays as 1x, and becomes a real chain as
  soon as the next slot gets a pattern (ui_input.c:1493 vs bank.c:532-535).

### C13. Entry sound
- **What:** a sound reference on an entry (a user sound slot, or engine+preset). When the track comes onto the entry it
  loads that sound (all but the track's own values); playing, it swaps in with the pattern (bank.c:898-966, launch.c
  `esnd_put`).
- **Created:** KNOB 2 → SOUND + OCT+ (takes the track's sound *as loaded*; edited since → SOUND EDITED, SAVE > USER
  FIRST: bank.c:1892-1899). **Deleted:** NO SOUND, or emptying the entry. COPY+ copies it; COPY does not move it.
- **Shows:** tile corner cut; footer names it.

### C14. Shared pattern
- **What:** two or more entries (any tracks, any projects) naming the same number play the same data; an edit made
  through one is heard in all, **including saved projects** (DESIGN.md "The pool").
- **How it happens:** SET of an existing number (deliberate), saving a project to a new slot (every entry shared with
  the old project), CLEAR SONG + rebuilding.
- **Shows:** `· 2x` in the SEQ header (current project only); USED on PATTERNS (all projects, as a count); the CLEAR
  ENTRY dialog ("pattern 07 stays: a saved project uses it").
- **Undone by:** COPY on each entry that should be independent (one entry at a time).

### C15. KNOB 2's picks on SONG (the action menu)
A single knob scrolls an ordered list; OCT+ executes the picked item for the selected track's KNOB 1 entry
(ui_input.c:1446-1489; ui.c:2399-2449). Order:

| Entry holds | Turn order (left → right) |
|---|---|
| empty | `--` (no pick), NEW, REST, every kept pattern in the pool 01…64 |
| a pattern | REST, every kept pattern 01…64, NEW, COPY, COPY+ (if an empty slot follows), CLEAR, SOUND, NO SOUND (if it has one) |
| a REST | REST (own), every kept pattern, NEW, CLEAR, SOUND, NO SOUND |

- Turning to the entry's own value = no pick → OCT+ means **PLAY** (launch the entry). The footer always says what
  OCT+ will do (`OCT+: COPY 06 TO 08 AT F`).
- **"Every kept pattern" means the whole shared pool**, not this track's or this project's: with many patterns on the
  unit, COPY/NEW sit after the highest kept number and the walk is long. No wrap at either end. One item per detent,
  no acceleration (ui_input.c:1481-1488).
- The pick belongs to (track, entry): moving KNOB 1 or ALGORITHM hides it (it reappears if you come back: `song_pick`,
  ui.c:2378-2381). OCT− drops it (CANCELLED); with no pick OCT− cancels a launch staged for the track.

| Pick | OCT+ result | Stopped/playing | Undo |
|---|---|---|---|
| (none) PLAY | the track goes to this entry (C17) | at once / at LAUNCH point | not needed (what it had is kept) |
| SET nn | the entry names nn; if the track is on this entry, nn comes in as a launch (bank.c:1798-1810) | both | **none** |
| SET REST | the entry is a REST; same launch rule | both | none |
| NEW nn | a new empty pattern (first free number) in the entry | both | none |
| COPY nn TO mm | the entry gets its own copy (first free after nn); a track on it continues on the copy | both | none |
| COPY+ nn TO mm AT F | copy into the **first empty slot after the entry's block** (an in-list empty rest counts as empty), with REPS and sound; on a chain, the whole chain (bank.c:551-563, 1812-1866) | both | none |
| CLEAR | dialog, stopped only (STOP TO CLEAR); may erase the pattern (C22) | stopped | **can't be undone** |
| SET SOUND x / SET NO SOUND | C13 | both | none |

### C16. SONG mode: OFF / ON / ONCE
- **What:** `lists.song`, KNOB 4 on SONG, one value per detent (ui_input.c:1497). Saved with the project. CLEAR SONG
  sets OFF.
- **OFF:** each track loops the entry it is on (a chain: the whole chain) (bank.c:1313-1322).
- **ON:** playing, each track stages its next entry as the current one comes in and moves on **at its own pass end**,
  after the entry's REPS, *whatever LAUNCH says* (LOOP always) (bank.c:1324-1351). After the last, the first again. A
  list of one entry stays. **PLAY from stop resumes each track on the entry it is on** (restarting that entry from its
  first step: ui_input.c:558-570); **GLO held + PLAY** rewinds every track to its first entry and plays (ui_layer.c:689-705,
  bank.c:1358-1379).
- **ONCE:** PLAY always starts every list from its top; each track plays its list once, then is silent; when the last
  track with a list ends, the transport stops and every track is back on its first entry (bank.c:1343-1356). STOP then
  PLAY = from the top.
- **Shows:** the SONG card; while playing with ON/ONCE, the header's song strip on **every** page and `BAR n OF N` on
  SONG (C25).

### C17. Staging and launching
- **What:** while playing, a change of entry waits in a per-track queue (`launch_q`) and lands at the LAUNCH point; the
  tile is outlined until then. Stopped, it happens at once (bank.c:1237-1258). Two kinds: a **user launch** (OCT+ PLAY,
  a PERFORM key, a scene, SET on the current entry) and the **song's next** (SONG ON/ONCE). A user launch replaces the
  song's next; the song then goes on from where the launch put the track (bank.c:1328-1329; DESIGN.md).
- **Cancel:** OCT− on SONG (selected track) or in PERFORM (all tracks, all staged mutes). **The song's next is never
  cancelled** (bank.c:1415-1449).
- **Changing the list after the next is staged** re-stages it (2.0.3; bank.c:1283-1290).

### C18. LAUNCH point: LOOP / BAR / BEAT / NOW
- **What:** when a user launch (and a staged mute) lands: LOOP at the track's own pass end (default), BAR on the next
  bar, BEAT on the next beat, NOW on the next step with the playhead going on where it is; LOOP/BAR/BEAT restart the
  pattern from its first step (launch.c:1-20, 85-96). Unit setting, not project.
- **Set:** SELECT in the PERFORM layer (ui_layer.c:502-509). Shown in PERFORM's header (`PERFORM BAR`). The song's own
  moves ignore it (always LOOP).

### C19. PERFORM layer
- **What:** ARP held (or locked with HOME held + ARP; ARP tap closes) (ui_layer.c:41-62). White keys F3–G5 = the
  **selected track's** entries A–P (KEYS TRACK) or the 16 scenes (KEYS SCENE); black keys F#3 G#3 A#3 C#4 D#4 F#4 = T1–T6
  staged mutes (a hold cuts the track while held); SELECT = LAUNCH point; PRESETS = KEYS; ALGORITHM = track; OCT− =
  cancel everything staged; K1–K4 = throws (ui_layer.c:596-608, 755-765).
- **Shows:** a map of all six lists (letters A–P, filled = on, outline = staged, M = muted) and the SCN row
  (ui_layer.c:1083-1137). Footer `WHITE: PATTERN  BLACK: MUTE` (it launches *entries*, the footer says PATTERN).
- PLAY works inside it; SAVE is swallowed except as the scene-store modifier in KEYS SCENE.

### C20. Scenes (16 per project)
- **What:** for each track, the entry it is on (only if it is on that entry's pattern) or "none", plus every track's
  mute (bank.c:1493-1553). Kept in the project (`lists.scene`).
- **Store:** PERFORM, KEYS SCENE, SAVE held + white key (SCENE 5 SAVED); over a kept scene: OVERWRITE SCENE 5? dialog,
  no undo (bank.c:1603-1611).
- **Recall:** a white key in KEYS SCENE: stopped at once, playing staged per track for the LAUNCH point; a track already
  on that entry (or in that chain) gets nothing staged; a "none" track is left alone, including whatever is staged for
  it (bank.c:1554-1577).
- **Not part of the song:** no order, no duration, no names (numbers 1–16 only). With SONG ON a recall moves each
  track's place and the song continues from there.

### C21. Entry clear: SHIFT + EDIT (on SONG)
- Empties KNOB 1's entry (pattern or REST, and its sound) at once, playing too, no dialog; the pattern stays in the
  pool; a track on it plays on (now on "no entry"). Undoable (ui_input.c:1630-1642, 2258-2266).
- **An emptied entry inside the list is a rest**, so this does not remove the section from the timeline.

### C22. Entry clear: KNOB 2 → CLEAR (on SONG)
- Stopped only, dialog `CLEAR ENTRY C?` with what becomes of the pattern ("erases pattern 07 too" / "pattern 07 stays:
  entry D uses it" / "a saved project uses it") and whether the track goes empty; **cannot be undone**; a REST clears at
  once without a dialog (ui_input.c:581-592; bank.c:1925-1999, 1009-1058).

### C23. CLEAR SONG and CLEAR TRACKS (SAVE › PROJECT, KNOB 3)
- **CLEAR SONG:** empties every list, their sounds and current entries, sets SONG OFF; the tracks keep the steps they
  have, the pool and the **scenes** stay (but scenes now point at empty entries). Dialog; undoable (ui_input.c:1644-1654).
- **CLEAR TRACKS:** stops, keeps every track's pattern into the pool, then empties every track's steps; sounds stay;
  dialog; no undo (ui_input.c:1658-1680).
- KNOB 3 order: used slot LOAD, NEW, CLEAR SONG, CLEAR TRACKS; empty slot NEW, CLEAR SONG, CLEAR TRACKS (ui_input.c:
  1573-1578; ui.c:2500-2505).

### C24. Pool actions (SAVE › PATTERNS)
- **CLEAR:** one pattern nothing uses (USED 0), stopped, dialog, no undo; refused `USED BY 3 ENTRIES`.
- **EMPTY:** erases one pattern's notes/nudges/automation, keeps its number and settings and every entry naming it
  (those entries go silent); a track on it empties too; stopped, dialog, no undo (bank.c:1718-1738).
- **CLEAR UNUSED:** every pattern with USED 0, stopped, dialog `CLEAR 3 UNUSED?`, no undo; while picked the unused tiles
  light up (bank.c:1740-1766; ui_graph.c:1990-1992).

### C25. Song position and length
- **The song's length** = the longest list's total, in bars: each entry = its pattern's LEN × DIV (a rest: the pattern
  before it) × REPS (bank.c:485-531).
- **Where you are:** while playing with SONG ON/ONCE, a 3 px strip along the header's foot on **every** page, filled to
  the position of *the longest list's track*, notched at that track's entry boundaries (ui_blocks.c:95, 204-210); on
  SONG the header says `BAR 9 OF 32`; SONG's footer says where KNOB 1's entry falls (`BARS 9-16`) (ui_draw.c:711-735).
  The header's bar.beat (`1.2`) is the **selected track's position in its pattern**, not in the song (ui_blocks.c:99-103).
- Known shortcut: on a chain with REPS > 1, the bar count multiplies only the last part (`ent_at48` "ponytail"), while
  playback repeats the whole chain (bank.c:500-506 vs 1336-1341).

### C26. FROM HERE (SHIFT + PLAY on SONG)
- Plays the song from the **start time of the selected track's KNOB 1 entry**: every track with a list is placed on
  the entry its list is at then (a shorter list wraps), part-way into it; a track without a list goes that far into its
  pattern. Stops and restarts the transport at once (not quantized). Refused with an external clock (CLOCK EXTERNAL);
  an empty entry says `T1 F EMPTY` (bank.c:2001-2036).
- Works with SONG OFF too: the tracks are placed, then loop the entry they land on.

### C27. Transport starts that matter for songs
| Gesture | SONG OFF | SONG ON | SONG ONCE |
|---|---|---|---|
| PLAY (stopped) | each track's current entry (a chain from its first part) | resume each track's current entry | from every list's top |
| GLO held + PLAY | restart without rewinding entries (playing) / play (stopped) | rewind all lists to the top, play | rewind, play |
| SHIFT + PLAY on SONG | FROM HERE (C26) | FROM HERE | FROM HERE |
| PLAY (playing) | stop; staged song moves dropped | stop | stop (next PLAY from the top) |

### C28. Project and session
- **Project** (SKF4, 4 slots A–D): sounds, mix, effects, tempo, the lists (entries, REPS, chains, sounds), each
  track's current entry, SONG mode, the 16 scenes, FM6 patches, DRUM-X kit, name. **Not the patterns** — it names
  pool numbers (DESIGN.md; project.c:1372-1376).
- **Session:** the autosave (RESTORE LAST ON by default) keeps the current music, lists included, independent of the
  slots.
- **Save:** SAVE › PROJECT, KNOB 1 slot, KNOB 4 SAVE, OCT+ → NAME screen → OCT+ (over a used slot: OVERWRITE dialog
  first); stopped only. **Save to another slot = a second project naming the same patterns** (C14).
- **NEW:** KNOB 3 NEW + OCT+ (dialog if the music changed): empty lists, default sounds; **the pool is untouched**; the
  previous session's patterns become "unused" if no saved slot names them (project.c:1886-1932).
- **Load:** stops the transport, drops staged launches, keeps the tracks' patterns first, puts every track on its saved
  entry; dialog if the music changed; no undo (project.c:1595-1620).

### C29. Undo (as it concerns songs)
- 6 copies in one ring shared by everything (ui.c:1433). SAVE held = back one; within ~2.7 s OCT− further back, OCT+
  redo (ui.c:1881-1912; ui_input.c:2563-2565).
- **Undoable list edits: only SHIFT+EDIT and CLEAR SONG.** Their copy is the **whole `lists` struct** — every track's
  entries, REPS, chains, sounds, current entries, SONG mode **and the scenes** (ui.c:1802-1810; ui_input.c:1619-1627).
  Undoing one also reverts any list edit made after it.
- **Not undoable:** SET, NEW, COPY, COPY+, REPS/CHAIN, SONG mode, SOUND, KNOB 2 CLEAR, every pool action, scene store
  over a scene, project load, CLEAR TRACKS. Launches need none.
- Note edits are undoable per pattern only: `UNDO NEEDS PATTERN 07` once the track has moved to another pattern
  (ui.c:1786-1795).

### C30. Limits and refusals a song can hit
- 16 entries per track; 64 patterns on the unit; 6 changed patterns waiting while playing; 64 automation records for
  all six tracks (AUTOMATION FULL: a pattern comes in without its automation).
- Messages: PATTERNS FULL (+ SAVE > PATTERNS: CLEAR), STOP TO CLEAR / STOP TO SAVE / STOP TO EMPTY, NOTHING TO COPY,
  NO EMPTY ENTRY AFTER, T1 F EMPTY, SOUND EDITED, CLOCK EXTERNAL, UNDO NEEDS PATTERN nn.

### C31. Web editor's Song tab (alternate surface, for completeness)
- Same operations over USB MIDI (SET by number, COPY, PLAY, CLEAR, REPS/CHAIN, SONG, NEW, COPY+, SOUND; pool CLEAR,
  EMPTY, CLEAR UNUSED; scenes, mutes, LAUNCH) through the same bank.c functions (editor_song.c:1-30). No insert, move or
  duplicate either.

**31 concepts** (C1–C31; C1 and C31 are context).

---

## 3. The SONG page at a glance

```
┌ header: transport · bar.beat (selected track, in its pattern) · BPM · [BAR 9 OF 32 | SONG ON] · SONG ┐
│ ENTRY  │ PATTERN            │ REPS        │ SONG          │   ← K1 / K2 / K3 / K4 cards
│  C     │ 06 | REST | NEW |  │ 2 x | CHAIN │ OFF|ON|ONCE   │
│        │ COPY | COPY+ |     │             │               │
│        │ CLEAR | SOUND …    │             │               │
├────────────────────────────────────────────────────────────┤
│ 1 ▮01▮ 04  01  –  · · · · · · · · · · ·   ← T1: tiles = pattern numbers (no A–P letters)
│ 2  –  ▮02▮ 05  02  02 · · · · · · · · · · ·
│ … six rows; selected track = coloured band; KNOB 1 entry = white tile
│ ticks under a tile = REPS (max 3); outline = staged; box = chain; cut corner = sound
├────────────────────────────────────────────────────────────┤
│ OCT+: COPY 01 TO 04 AT C      BARS 5-8  SOUND x          5/5  ← footer
└────────────────────────────────────────────────────────────┘
SELECT: SEQ pages (no wrap) · SEQ tap: next SEQ page (wraps) · ALGORITHM: track · PRESETS: = KNOB 1
OCT+: do KNOB 2's pick, or PLAY the entry · OCT−: drop pick / cancel launch
SHIFT(HOME held)+PLAY: FROM HERE · SHIFT+EDIT: clear entry · SAVE held: undo
```

Reaching it: SEQ opens the SEQ page last used (NOTES the first time); SONG is the 5th of NOTES, FEEL, PATTERN,
AUTOMATION, SONG. NOTES → SONG = 4 detents of SELECT or 4 SEQ taps; SONG → NOTES = 1 SEQ tap (wraps) or 4 SELECT
detents (ui.c:1273-1297, 1315-1338; ui_input.c:1990-2004).

---

## 4. How the concepts relate

```mermaid
flowchart LR
  subgraph UNIT["The unit (flash)"]
    POOL["Pattern pool 01–64<br/>shared by ALL projects"]
    SLOTS["Project slots A–D"]
    AUTO["Autosave (session)"]
    SET["Unit settings:<br/>LAUNCH point, PERFORM KEYS"]
  end
  subgraph PROJ["A project / the session"]
    LISTS["6 track lists"]
    MODE["SONG mode OFF/ON/ONCE"]
    SCN["16 scenes"]
    SOUNDS["track sounds, mix"]
  end
  LISTS -->|16 each| ENT["Entry A–P<br/>(slot)"]
  ENT -->|names 0..1| PAT["Pattern nn"]
  ENT -->|or| REST["REST"]
  ENT -->|or| EMPTY["empty<br/>(rest if inside the list)"]
  ENT -->|has| REPS["REPS 1–16 | CHAIN"]
  ENT -->|has 0..1| ESND["entry sound"]
  PAT -->|lives in| POOL
  PAT -.->|many entries, many projects| ENT
  TRK["Track T1–T6"] -->|is on 1| ENT
  TRK -->|plays a RAM copy of| PAT
  TRK -.->|edits kept back into| PAT
  MODE -->|ON/ONCE: each track walks its own list| LISTS
  SCN -->|per track: entry or none + mute| ENT
  STAGE["Staged launch / mute<br/>(per track)"] -->|lands at| SET
  PERF["PERFORM keys / scenes / OCT+ PLAY"] --> STAGE
  MODE -->|song's next, always at pass end| STAGE
  STAGE --> TRK
  PROJ -->|saved to| SLOTS
  PROJ -->|kept in| AUTO
```

ASCII version of the core:

```
 project ── lists ─┬─ T1: [A][B][C]…[P]  ─┐      each [x] = slot:
                   ├─ T2: [A][B][C]…[P]   │        → pattern nn | REST | empty
                   …                      │        + REPS (1–16) | CHAIN
                   └─ T6: [A][B][C]…[P]   │        + sound?
           ── SONG mode, scenes(16)       │
                                          ▼
                         pool 01 … 64  (one per unit; every project's entries point here)

 track Tk ── is on one slot ── plays RAM copy of its pattern ── kept back to the pool when quiet
 SONG ON:  Tk advances along ITS row at ITS pass end (no shared clock of "sections")
 scene s:  { Tk → slot or none, mute } × 6        (not on any timeline)
```

---

## 5. Rules and edge cases a user must know to predict behaviour

Grouped; each states what the screen does **not** tell you.

**Sharing and identity**
1. **Patterns are shared by every project.** Editing pattern 05 in this song changes every project that names 05.
   Saving to another slot does not copy patterns; only COPY on each entry does (DESIGN.md "The pool"; project.c:1372).
2. The SEQ header's `· 2x` counts only this project's entries (ui_blocks.c:50-56); PATTERNS' USED counts saved projects
   too; nothing names which.
3. Entries naming the same number are the same pattern: an edit "in the verse" is heard in every verse — and in the
   chorus if the chorus entry was SET to the same number by mistake.
4. KNOB 2 walks every kept pattern on the unit, other projects' included, in number order; numbers carry no names, no
   track, no project (ui_input.c:1462-1489).

**Keeping and numbering**
5. Newly recorded steps are not a pattern until kept (stopped and quiet ~2 s, up to ~20 s; or a launch, save, load):
   until then SONG shows a dot and COPY/COPY+ aren't offered (C5).
6. The first kept pattern lands on the entry the track is on, or on the list's first empty slot if that one names
   another pattern — which can be far from where you expected (bank.c:805-818).
7. NEW takes the first free number anywhere; COPY the first free after its original. Numbers don't follow song order.

**The list as a timeline**
8. **An empty slot between the first and last pattern/REST is a rest; outside that range it is skipped.** So emptying a
   middle slot leaves a silent gap; emptying the last one shortens the list (bank.c:1324-1351).
9. **There are no sections.** Each track advances at its own pass end. Columns line up only if, column by column, every
   track's LEN × DIV × REPS is equal. A 1-bar drum pattern beside a 4-bar bass needs REPS 4 on every drum entry.
10. A REST (or in-list empty slot) lasts REPS × the track's *current* LEN; a REST first in the list uses whatever LEN the
    track had when the song started, while the bar display counts the list's last pattern (bank.c:485-499 vs 1176-1188).
11. REPS and entry sounds belong to the slot: moving a pattern by SET leaves them behind; clearing a slot keeps its REPS
    byte for the next pattern put there.
12. There is no insert, move, swap or delete-and-close-up: rearranging means re-SETting every affected slot on every
    track, from the end backwards for an insert.
13. COPY+ lands in the first *empty* slot after the block — an in-list empty rest counts as empty and gets filled,
    changing the song (bank.c:551-563).
14. CHAIN on a slot whose next slot is empty shows CHAIN but plays 1x; filling the next slot later silently creates the
    chain (ui_input.c:1493; bank.c:532-535).
15. REPS 4x–16x draw the same three ticks; only the REPS card (for KNOB 1's entry on the selected track) gives the number.
16. Max 16 slots per track, 64 steps (4 bars) per pattern.

**Playing**
17. With SONG ON, **PLAY resumes** each track on its current entry; only GLO+PLAY (or SONG ONCE) starts from the top.
18. With SONG ON, editing on NOTES while playing edits whatever pattern the song has moved the track onto.
19. OCT+ on SONG with no pick **launches** the entry (PLAY), it doesn't confirm anything; turning KNOB 2 back to the
    entry's own value turns OCT+ back into PLAY.
20. SET on the slot the track is on switches the track (at once stopped, at the LAUNCH point playing).
21. The song's moves always land at each track's pass end (LOOP); LAUNCH only governs user launches and scenes. BAR and
    BEAT restart the incoming pattern from step 1, so pressing early cuts the outgoing 4-bar pattern short.
22. OCT− (SONG or PERFORM) cancels user launches and staged mutes, never the song's next (bank.c:1424-1449).
23. FROM HERE stops and restarts at once (not on the beat), uses the *selected track's* KNOB 1 entry time, is refused
    with an external clock, and misplaces anything after a chain with REPS > 1.
24. The position strip follows the longest list only; bar.beat in the header is the selected track inside its pattern.
25. KNOB 1's white tile hides the "playing" fill on the selected track's row.

**Undo and loss**
26. SET, NEW, COPY, COPY+, REPS, CHAIN, SONG mode and SOUND have no undo; KNOB 2 CLEAR and every pool action can't be
    undone.
27. SHIFT+EDIT and CLEAR SONG are undone by restoring a snapshot of all lists **and scenes and SONG mode** — later list
    edits and scenes stored since are reverted too (ui.c:1802-1810).
28. Six undo levels for everything (notes, sounds, lists); a few note edits after a list clear push its undo out.
29. CLEAR UNUSED erases patterns that only an unsaved, abandoned session used (NEW/LOAD without saving first).
30. CLEAR SONG keeps the scenes, which then point at empty slots.

**Scenes and PERFORM**
31. A scene stores a track only if it sits on its entry's pattern: a track on a REST (or on unkept steps) is stored as
    "leave as is", so a scene can't silence a track by REST — use its mute (bank.c:1529-1552, 989-995).
32. A scene recall with SONG ON moves the song's place per track; scenes have no order or duration.
33. PERFORM's white keys launch the **selected track's** entries only; another track needs ALGORITHM first.
34. In PERFORM, SAVE held + key stores a scene only in KEYS SCENE; in KEYS TRACK, SAVE closes the lock.
35. LAUNCH and KEYS are unit settings: they carry over between projects.

**Projects**
36. Loading a project stops the music and puts each track on the entry saved with it (not entry A).
37. NEW keeps the pool; numbers of a new project's patterns continue after everything already kept.
