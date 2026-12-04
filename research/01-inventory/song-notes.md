# Song building today: notes, discrepancies, open questions

Companion to [song-model.md](song-model.md) and [song-tasks.md](song-tasks.md). Code citations are `file:line` in
`firmware/src` on branch `ux/research` (Skiff 2.5-era sources). **The code wins** where it disagrees with DESIGN.md or
the Learn manual (web/learn/index.html).

## 1. Code vs docs: where they disagree or the docs leave something out

| # | Topic | Docs say | Code does | Matters because |
|---|---|---|---|---|
| D1 | Undo of SHIFT+EDIT and CLEAR SONG | DESIGN.md:75 "one undo of the lists"; :121 "SAVE held swaps them back, the tracks as they are"; Learn ch.14 "SAVE held brings the entry back" | The undo copy is the whole `lists` struct (ui.c:1487-1495, ui_input.c:1619-1627), which also holds each track's current entry, SONG mode and **the 16 scenes**; the undo swaps all of it (ui.c:1802-1810) | Undoing one entry clear reverts every list edit, REPS change and scene store made after it |
| D2 | What an entry clear clears | DESIGN.md:229-230 "the entry emptied (its pattern, sound bytes)"; :197 for KNOB 2 CLEAR | Both clears zero the pattern and sound bytes but **keep the REPS byte** (ui_input.c:1640; bank.c:1037, 1981) | A cleared slot keeps acting as a rest of that many passes; a pattern SET there later inherits the old REPS |
| D3 | "A track is on one of its entries" | DESIGN.md:170 | A track can be on **no entry's pattern**: steps not yet kept, or the entry it was on emptied by SHIFT+EDIT (bank.c:989-995; ui_input.c:1630-1642) | SONG then shows no filled tile for it; a scene stores it as "none" |
| D4 | Scenes and RESTs | DESIGN.md:259 "none when the track is on no entry's pattern"; Learn ch.15 says a scene stores "the entry each track is on" | A track on a REST counts as "on no entry's pattern" (`bank_cur` needs `lists.ent == trk_pid`, a REST has no pid: bank.c:989-995, 1529-1552), so it is stored as "leave as is" | A scene can't make a track rest by REST; recall leaves that track playing whatever it plays |
| D5 | A rest's length | DESIGN.md:214-216 "as long as the pattern before it"; Learn ch.14 | Bars/FROM HERE use the pattern before it (wrapping from the list's end for a first-in-list REST: bank.c:485-499). Playback uses the track's **current** LEN/DIV when the rest is staged (bank.c:1176-1188); for a first-in-list REST at PLAY/GLO+PLAY that is whatever pattern the track was last on | Usually equal; differs when patterns in a list have different LEN, and then the strip, `BARS x-y` and FROM HERE disagree with what is heard |
| D6 | Chains with REPS > 1 in the song's bars | DESIGN.md:219-220 flags it ("ponytail: a chain's REPS count per part") | `ent_at48` multiplies only the last part by REPS (bank.c:500-506) while playback repeats the whole chain (bank.c:1336-1341) | `BAR n OF N`, the strip, `BARS x-y` and FROM HERE are wrong after such a chain. The Learn manual doesn't mention it |
| D7 | CHAIN availability | DESIGN.md:204 "KNOB 3 below 1x is CHAIN (an entry with one after it)" | KNOB 3 allows CHAIN on any pattern/REST entry that isn't P (ui_input.c:1493), but a link needs the next entry to be a pattern or REST (bank.c:532-535) | CHAIN can show with no effect, then start chaining when the next slot is filled |
| D8 | SEQ button cycling | DESIGN.md Controls table: ENV, LFO "again: the next page"; SEQ only "SEQ pages" | Every family cycles on a repeated tap, wrapping (ui.c:1280-1286): SONG → NOTES is one SEQ tap | Undocumented shortcut; the reverse is 4 taps |
| D9 | PRESETS on SONG | DESIGN.md's SEQ › SONG section lists only K1–K4 | PRESETS turns KNOB 1's ENTRY on SONG (ui_input.c:1958-1961; comment at 1936-1943) | A second way to pick the entry, unlabelled on SONG |
| D10 | Rows "as on the PERFORM map" | DESIGN.md:185 | SONG tiles show pattern numbers and no letters (ui_graph.c:2101-2104); PERFORM shows letters and no numbers (ui_layer.c:1112-1117) | The same list, two labellings; FROM HERE and KNOB 1 speak letters, the SONG rows numbers |
| D11 | PERFORM's footer word | DESIGN.md:251 `WHITE: PATTERN` (kept on request) | Keys launch **entries** (`perf_slot_key` → `entry_ui`, ui_layer.c:520-524) | Terminology: entry vs pattern |
| D12 | How many entries use a pattern | DESIGN.md:210 header "how many [entries] … name it (C · 06 · 2x)" | Counts only the current lists (ui_blocks.c:50-56); PATTERNS' USED adds saved projects (bank.c:1648-1657); nothing lists *which* | Cross-project sharing is invisible while editing |
| D13 | Learn's KNOB 2 counts | Learn ch.14 "KNOB 2 two detents on, past the kept patterns and NEW: COPY" | True only for its demo pool; the walk includes every kept pattern of every project (ui_input.c:1462-1489) | On a used unit the same move can be dozens of detents |
| D14 | Stale code comments | — | bank.c:1469 "black key k (1..4)" (six tracks: 1..6); ui_graph.c:2002-2003 "the rows of the four shown … scroll bar" (code draws all six: ui_graph.c:2027); ui_input.c:1446-1449 "3 its repeats (1..16)" (omits CHAIN) | Only for code readers |

No disagreement found on: KNOB 2's order (DESIGN.md:187 = ui_input.c:1462-1489), SONG ON/ONCE behaviour
(DESIGN.md:198-203 = bank.c:1277-1356), COPY numbering (DESIGN.md:190 = bank.c:398-408), COPY+ target (DESIGN.md:192
= bank.c:551-563), scene staging, LAUNCH points, CLEAR SONG / CLEAR TRACKS, pool actions, FROM HERE refusing an external
clock.

## 2. Confirmed by reading code (things the docs imply but don't state)

- PLAY from stop with SONG ON restarts each track's current entry from step 1 **and its REPS count from zero**:
  `take_clear` zeroes the passes at every PLAY (take.c:53-60).
- `track_defaults_steps` clears steps and automation only, so a track keeps its LEN/DIV when it goes onto a REST
  (ui.c:1911-1917) — the basis of D5.
- SONG's KNOB 1 entry starts at A after power-on (`sg` lives in the zero-initialised `.pool` section: app.ld note,
  ui.c:398).
- SAVE pressed inside a layer never triggers UNDO (ui_input.c:2314-2315), so SAVE held + key in PERFORM's KEYS SCENE is
  safe.
- After an UNDO, for ~2.7 s OCT+ on SONG means REDO, not SONG's action (ui_input.c:2563-2565; ui.c:1434).
- KNOB 2's pick survives moving KNOB 1 away and back (only `sg.pick_at` is compared: ui.c:2378-2381).
- FROM HERE stops the transport and restarts at once (`transport_stop_now`, bank.c:2014), i.e. not quantized.
- A new pattern's number is assigned in track order T1…T6 at the autosave's keep (bank.c:858-869), which is why task
  (a) gets 01/02/03 for T1/T2/T4.

## 3. Open questions

1. **How long until a fresh recording appears on SONG?** Code: the autosave round needs 2 s quiet stopped and ≥20 s
   since the previous round (project.c:1952-1979), unless a save/load/NEW asked for one "soon". On the unit it may feel
   like 2 s or 20 s depending on the last round. Not measured; worth timing on the emulator (`web/emu`).
2. **Does anyone use columns as sections?** The firmware has no notion of a column; the mockups (v2_songs.png) and the
   Learn examples all draw aligned columns. Whether the owner thinks in columns, in per-track lists, or in scenes is a
   question for [00-me](../00-me/).
3. **Fast turns of ALGORITHM:** one track per encoder read regardless of detents (ui_input.c:2620-2621); whether a quick
   two-detent turn on hardware lands one or two tracks over wasn't verified.
4. **Hold timing:** SHIFT and layer holds depend on MENU's HOLD setting (ui_input.c:2015); combos open the layer at once.
   Counts treat a hold as one action regardless of its duration.
5. **Content passes** (recording or step-entering notes) were not counted; their cost belongs to the step-editing
   inventory, not this one.
6. **Web editor:** offers the same list operations by number (editor_song.c:4-29), which removes knob walks but adds no
   insert/move/duplicate. Not walked through here.
7. **What a user expects from "duplicate song":** the firmware has only "save project to another slot" (shared patterns)
   and per-entry COPY. Whether the owner has been bitten by shared patterns is unknown.

## 4. Not determined

- Exact on-screen text of every confirmation after OCT+ in the PERFORM map (taken from code strings; not checked
  against screenshots for every case).
- The NAME screen's action count for typical names (phone-style keys: Learn ch.4/17); counted as "n".
- Behaviour on the SMK-37 variant (out of scope).
- Whether the emulator build matches the counts on real hardware (no run was made; all counts come from the code).
