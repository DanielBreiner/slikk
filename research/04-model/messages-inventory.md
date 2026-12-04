# Every message the firmware shows

> **Status (2026-12-04):** acted on. Refusals go through `ui_no` / `ui_warn` (reason and way out together, held
> until you act), three states got marks. See research/07-firmware/README.md, "Messages: notes, refusals and
> states". The tables below are the snapshot before that.

Research input for finding #2, "state you can't see". Snapshot of the working tree on `ux/research`, 2026-12-04. Line numbers will drift while other sessions edit code. Read from the code only. Nothing was checked on the unit or in the emulator.

## How a message is shown

- `ui_say(a, b)` joins `a + b` into `ui.msg` (24 chars max) and sets `ui.msg_t = 90` frames, about 1.5 s (`ui.c:798`). It clears `ui.msg2`, the TAKE box and the undo window.
- `ui_message(s)` is `ui_say(s, "")`. `ui_way(s, way)` is `ui_say(s, "")` plus `ui.msg2 = way` (`ui.c:817`).
- The header draws `ui.msg` while `ui.msg_t` runs (`ui_draw.c:168`). When it hits 0 and `ui.msg2` is set, `msg2` is copied into `msg` and shown for another 90 frames (`ui_draw.c:1553`, `1585`; `ui_name.c:425`). So the two parts **never show together**. Total: about 3 s, then nothing.
- A few hints set `msg_t = 130` (about 2 s): `ui_layer.c:336`, `348`.
- A newer message replaces the one on screen. It also throws away a pending `msg2`. A refusal can be overwritten by the next knob-turn message before the owner read it.
- The message covers the layer name and the octave/battery in the header. It is the only place most of these facts appear.
- Not covered here: footers, the confirm boxes (`ui.confirm`), the TAKE box, the `CAN'T`-style texts that are drawn as page content. Only header messages.

## Classes

- **NOTE**: something happened. Timing out is fine. Includes hints ("HOLD [X]: SHORTCUTS").
- **REFUSAL**: you tried, it was refused. Should stay until acted on.
- **STATE**: a condition that lasts and the screen does not otherwise show.

Columns: **Split** = the way out or the reason sits in `msg2` and shows alone, later. **Cause after** = does the screen show the cause once the message is gone? **Way out** = does the text say what to do?

"Cause after" values: *yes* (drawn), *playing* (the transport shows it), *no*, *n/a* (a note), *?* (not checked in the code I read).

## SONG / timeline

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `T3: CAN'T CUT BAR 13` + `MID-PATTERN` | song_tl.c:549 (tl_refuse, rc 3) | SONG timeline | cut, paste, delete, INSERT lands on a bar inside a pattern | REFUSAL | **yes**, and the bar number is appended to part 1 by hand (`:550`) | no | no (says why, not what to do) |
| `T3: 16 ENTRIES FULL` + `FEWER ENTRIES FIRST` | song_tl.c:552 (rc 5) | SONG | edit would need a 17th entry on the track | REFUSAL | **yes** | no (entry count not drawn as a number, not checked) | yes, but in part 2 |
| `T3: NO REST FITS` | song_tl.c:555 (rc 6) | SONG | the gap cannot hold a rest | REFUSAL | no | no | no |
| `T3: TOO MANY PARTS` | song_tl.c:557 (rc other) | SONG | edit splits into more parts than a chain holds | REFUSAL | no | no | no |
| `STOP TO EDIT` | song_tl.c:563 (tl_begin) | SONG | any timeline edit while playing or counting in | REFUSAL | no | playing | yes (in the text) |
| `PATTERNS FULL` | song_tl.c:567 (tl_begin); also 1054 | SONG, INSERT keep | `keep_all()` cannot store every track's steps; INSERT with NEW pick | REFUSAL | :567 none; :1054 uses `ui_way` with `SAVE > PATTERNS: CLEAR` | no | :567 no; :1054 yes, in part 2 |
| `TOO MUCH TO COPY` | song_tl.c:631 | SONG copy | range holds more parts than the clipboard (TLC_N) | REFUSAL | no | no | no |
| `NOTHING COPIED` + `SHIFT + OCT-: COPY` | song_tl.c:665 | SONG paste | paste with an empty clipboard | REFUSAL | **yes** | no | yes, in part 2 |
| `PASTED BAR 4-7` etc. | song_tl.c:537 (tl_bars_say), :709 | SONG | paste done | NOTE | no | n/a | n/a |
| `CUT BAR 4-7` + `NOT COPIED` | song_tl.c:537, 760 | SONG cut | cut done, clipboard kept as it was because the range would not fit | NOTE (hides a small refusal) | **yes** | no | no |
| `CLOCK EXTERNAL` | song_tl.c:799 (tl_play_at); bank.c:2135 (song_play_from) | SONG, SHIFT+PLAY | play-from-bar with CLOCK on USB/TRS | REFUSAL | no | ? (MENU > MIDI > CLOCK; not shown on the page, not checked) | no |
| `FROM BAR 5` | song_tl.c:814 | SONG | SHIFT+PLAY started | NOTE | no | n/a | n/a |
| `FROM T1.3` style (`FROM ` + tag) | bank.c:2159 | SONG (entry list) | play from entry | NOTE | no | n/a | n/a |
| `T2.3 EMPTY` | song_tl.c:830; bank.c:2131; ui_input.c:589, 1504, 1696 | SONG | delete / clear / repeat / play on an empty entry | REFUSAL (mild) | no | yes (the entry is visibly empty) | no |
| `T2.3 DELETED` | song_tl.c:857 | SONG | entry taken out | NOTE | no | n/a | n/a |
| `NO SUCH PATTERN` | song_tl.c:975 | SONG INSERT | INSERT with a pattern number that is not stored (rc 7) | REFUSAL | no | no | no |
| `INSERT` | song_tl.c:1020 | SONG | INSERT opened | NOTE, but **INSERT stays open** | no | yes (the page shows INSERT) | n/a |
| `INSERT OPEN` | ui_input.c:2339, 2533 | SONG | EDIT/REC or SAVE hold pressed while INSERT is open | REFUSAL (the key does nothing) | no | yes | yes (says it is open; keys named elsewhere) |
| `<why>` (a caller's text) | song_tl.c:1037 (tli_close) | SONG | INSERT taken out by HOME or page change; text from the caller | NOTE | no | n/a | n/a |
| `T2.3 INSERTED` | song_tl.c:1068 | SONG | INSERT kept (OCT+) | NOTE | no | n/a | n/a |
| refusal re-said on OCT+ | song_tl.c:1046 (tli_commit calls `tli_apply` again) | SONG INSERT | OCT+ while the last try failed | REFUSAL | as the refusal | **no**: `tli.rc` is stored but not drawn (no use outside song_tl.c) | no |
| `ZOOM: WHOLE SONG` / `ZOOM: 16 BARS` | ui_graph.c:2168, 2174 | SONG | zoom changed | NOTE | no | yes (the view) | n/a |
| `T2.3 x2` (repeat text) | ui_input.c:1519 | SONG | repeats set on an entry | NOTE | no | yes | n/a |
| `T2.3 CLEARED` | ui_input.c:1703; bank.c:2110 | SONG | entry cleared | NOTE | no | n/a | n/a |
| `SONG CLEARED` | ui_input.c:1715 | SONG | clear whole song (after a confirm) | NOTE | no | n/a | n/a |
| `TRACKS CLEARED` | ui_input.c:1739 | SONG / SAVE | wipe all tracks (after a confirm) | NOTE | no | n/a | n/a |
| `PATTERNS FULL` + `SAVE > PATTERNS: CLEAR` | ui_input.c:1725 | SONG / SAVE | wipe tracks cannot keep them first | REFUSAL | **yes** | no | yes, in part 2 |
| `STOP TO CLEAR` | ui_input.c:591; bank.c:1803, 2116 | SONG, pattern pool | clear an entry or pattern while playing | REFUSAL | no | playing | yes |
| `T2.3 NEW 05`, `SET REST`, `SET 05 AT 1.4` | bank.c:1925, 1986 | SONG KNOB 2 pick, copy | pick placed / pattern copied | NOTE | no | n/a | n/a |
| `NO EMPTY ENTRY AFTER` | bank.c:1929 | SONG copy | no free entry after this one | REFUSAL | no | no | no |
| `NOTHING TO COPY` (no way) | bank.c:1933 | SONG copy | entry has no pattern. `ui_way` with an empty `msg2` | REFUSAL | no (empty second) | yes (entry is empty) | no |
| `PATTERNS FULL` + `SAVE > PATTERNS: CLEAR` | bank.c:1910, 1952 | SONG copy / NEW pick | copy or NEW needs a free number | REFUSAL | **yes** | no | yes, in part 2 |
| `T2.3 SOUND 04` / `NO SOUND` | bank.c:2011 | SONG | entry's sound set / removed | NOTE | no | n/a | n/a |
| `SOUND EDITED` + `SAVE > USER FIRST` | bank.c:2020 | SONG | set a sound on an entry when the track's sound is changed and unsaved | REFUSAL | **yes** | no | yes, in part 2 |
| `CANCELLED` | bank.c:2042, 2044 | SONG, PERFORM | pick or staged launch cancelled | NOTE | no | n/a | n/a |
| `LAUNCH NEXT BAR` etc. | editor_song.c:141; ui_layer.c:509 | SONG / PERFORM | launch mode changed | NOTE | no | yes | n/a |
| `FIRST ENTRY` / `LAST ENTRY` | smk_ui.c:307 | SMK-37 only | arrow past the list end | REFUSAL (mild) | no | yes | no |

## NOTES / step editing

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `STEP 5 TAKEN` | ui_input.c:656 | step pages | a step grabbed by a key | NOTE | no | n/a | n/a |
| `PATTERN END` | ui_input.c:650 | step pages | step past the pattern's LEN | REFUSAL | no | yes (the grid ends) | no |
| `NOTHING TO COPY` / `NO <LANE> TO COPY` | ui_input.c:1130, 1135 | step pages | copy a range with no notes | REFUSAL | no | yes | no |
| `COPIED 4 STEPS` etc. | ui_input.c:1174 | step pages | copy done | NOTE | no | n/a | n/a |
| `NOTHING COPIED` | ui_input.c:1183 | step pages | paste with an empty clipboard | REFUSAL | no | no | no (not "how to copy") |
| `PASTED ...` | ui_input.c:1219 | step pages | paste done | NOTE | no | n/a | n/a |
| `NO NOTES` | ui_input.c:1261, 1297 | step pages | delete with none selected | REFUSAL (mild) | no | yes | no |
| `DELETED 3 NOTES` | ui_input.c:1297 | step pages | delete done | NOTE | no | n/a | n/a |
| `NO LOCKS` / `LOCKS CLEARED` | ui_input.c:1417, 1425 | step pages | clear the held steps' locks | REFUSAL (mild) / NOTE | no | yes | no |
| `STEP CLEARED` | ui_input.c:2173 | step pages | step cleared | NOTE | no | n/a | n/a |
| `KEYS WRITE STEPS` / `KEYS RECORD LANES` / `KEYS RECORD LIVE` | ui_input.c:542, 550, 552 | REC arming | REC armed | NOTE (mode, **but lasts**) | no | partly (REC LED) | n/a |
| `[REC] WRITE STEPS` | ui_input.c:2734 | step pages | notes played while not armed, at most every 10 s | NOTE (hint) | no | n/a | yes |
| `MOMENTARY` / `MOMENTARY FULL` | ui_input.c:113, 117 | sound pages | LFO/FX knob turned while held | NOTE / REFUSAL | no | yes / no | `MOMENTARY FULL`: no |
| `BACK` / `KEPT` | ui_input.c:2281, 2294 | sound pages | momentary let go / OCT+ keeps | NOTE | no | n/a | n/a |
| `EUCLID 5/16 +2` | ui_tools.c:570 (eu_say) | SEQ layer | EUCLID open, knob turned | NOTE (state while open) | no | yes | n/a |
| `EUCLID APPLIED` / `EUCLID CANCELLED` | ui_layer.c:407, 729 | SEQ layer | OCT+ / OCT- | NOTE | no | n/a | n/a |
| `64 STEPS: NO ROOM` | ui_tools.c:667 | SEQ layer, DOUBLE | pattern already 64 steps | REFUSAL | no | yes (LEN) | no |
| `1 STEP: NO HALF` | ui_tools.c:671 | SEQ layer, HALF | pattern is 1 step | REFUSAL | no | yes | no |
| `AUTOMATION FULL` | ui_tools.c:675 | SEQ layer, DOUBLE | doubling needs more motion records than free | REFUSAL | no (no way) | no | no. Other sites add `AUTOMATION: DELETE ONE` |
| `NOTHING TO COOK` | ui_tools.c:719 | SEQ layer | COOK on a pattern with no notes | REFUSAL | no | yes | no |
| `COOKED 3` / `<tool name>` | ui_layer.c:425, 427 | SEQ layer | a tool applied | NOTE | **yes**: + `HOLD [SAVE]: UNDO` on the first | n/a | yes, first time only |
| `SEQUENCE CLEARED` + `HOLD [SAVE]: UNDO` | ui_layer.c:451, 453 | SEQ layer | cleared | NOTE | yes | n/a | first time only |
| `NOTHING TO CLEAR` | ui_layer.c:441 | SEQ layer | clear on an empty track | REFUSAL (mild) | no | yes | no |
| `HOLD: CLEAR` | ui_layer.c:492 | REC layer | CLEAR button pressed | NOTE (hint) | no | n/a | yes |
| `UNDONE: REC` / `SEQUENCE` / `MIX` / `SCALE` | ui_layer.c:763, 772, 778 | layers | hold SAVE | NOTE | no | n/a | n/a |
| `ALREADY LISTED` | ui_events.c:223 | EVENTS | add a lock that exists | NOTE / mild refusal | no | yes | no |
| `AUTOMATION FULL` + `AUTOMATION: DELETE ONE` | ui_events.c:227; ui.c:1841; ui_input.c:2213 (ui_notices) | EVENTS, undo, any motion record | 64 records used | REFUSAL | **yes** | no (no count drawn, not checked) | yes, in part 2 |
| `LOCK ADDED` / `NOW A LOCK` / `NOW AUTOMATION` / `DELETED` | ui_events.c:235, 244, 264 | EVENTS | edit done | NOTE | no | n/a | n/a |
| `NOTHING TO DELETE` | ui_events.c:256 | EVENTS | delete on no row | REFUSAL (mild) | no | yes | no |
| `TAKE T1 PARTIAL` / `AUTO FULL` / `TAKE T1` + `HOLD [SAVE]: UNDO` | ui_take.c:588, 589 | TAKE (SHIFT+SAVE) | take applied | NOTE (hides a small refusal: part was lost) | **yes** | **no**: `take_lost` is not drawn after | yes |
| `FREE TAKE: BACK` / `FREE TAKE KEPT` | ui_take.c:483, 486 | free take | take reverted / kept | NOTE | no | n/a | n/a |
| `DISARM REC FOR A TAKE` | ui_take.c:509 | TAKE | SHIFT+SAVE while REC armed | REFUSAL | no | yes (REC LED) | yes |
| `PLAY ONE LOOP FIRST` | ui_take.c:513, 519, 529 | TAKE | no full pass played yet / pass was another pattern's | REFUSAL | no | no | yes |
| `NOTHING PLAYED` | ui_take.c:542 | TAKE | the pass had no notes | REFUSAL | no | no | no |
| `SHIFT + SAVE: FREE TAKE` (`SHIFT + BT: ...` on SMK) | ui_layer.c:332, 334 | after 16 free notes | one-time hint | NOTE (hint) | no | n/a | yes |
| `DEL`-like: `UNDO T1 TAKE` + `[OCT-] BACK  OCT+ REDO` | ui.c:1927, 1928 | any | undo / redo | NOTE | **yes** | n/a | yes, in part 2 |
| `NOTHING TO UNDO` / `NOTHING TO REDO` | ui.c:1908 | any | undo with an empty stack | REFUSAL (mild) | no | no | no |
| `UNDO NEEDS PATTERN 05` | ui.c:1817 | any | undo copy belongs to another pattern than the track's | REFUSAL | no | no (the track's pattern number is not shown, not checked) | yes (names the pattern) |

## BANK / patterns / scenes / launch

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `PATTERNS FULL` + `SAVE > PATTERNS: CLEAR` | bank.c:1224, 1759, 1791, 1910, 1952, 2114; ui_input.c:1725; project.c:1407, 1620, 1906 | any switch, copy, clear, save or load that must keep a pattern | pool has no free number | REFUSAL (the pool stays full) | **yes** | no (the pool view shows use, not checked as a count of free) | yes, in part 2 |
| `PATTERNS FULL` + `STOP TO SAVE` | bank.c:1220 | pattern switch while playing | pool full and playing | REFUSAL | **yes** | playing | yes, in part 2 |
| `T2.3 EMPTY` | bank.c:1716, 1755 | scene recall, entry launch | nothing there | REFUSAL (mild) | no | yes | no |
| `T2 MUTE CANCELLED` / `T2 MUTE NEXT BAR` | bank.c:1600, 1606 | PERFORM | mute pressed twice / staged | NOTE (**staged state**) | no | partly (LED, not checked) | n/a |
| `SCENE 3 SAVED` | bank.c:1706 | PERFORM | scene stored | NOTE | no | n/a | n/a |
| `LOADED SCENE 3` / `SCENE 3 NEXT BAR` + `AUTOMATION FULL` / `PATTERNS FULL` | bank.c:1716-1721 | PERFORM | scene recalled; part 2 is a hidden refusal | NOTE + REFUSAL | **yes**, part 2 has **no way** | no | no |
| `T2.3 NEXT BAR` / `LOADED T2.3` / `AUTOMATION FULL T2.3` + `AUTOMATION FULL` | bank.c:1763-1766 | entry launch | entry loaded; some motion did not fit | NOTE + REFUSAL | yes (a duplicated `AUTOMATION FULL` in part 1 and 2) | no | no |
| `STORAGE ERROR` | bank.c:1799, 1848, 1870, 2112 | pattern pool | no flash | REFUSAL / STATE | no | no | no |
| `IN USE` | bank.c:1803 | pool, CLEAR | pattern still named by an entry | REFUSAL | no | no (ui_input.c:1795 has `USED BY 3 ENTRIES`, a better text for the same case) | no |
| `CLEARED 05` / `EMPTIED 05` / `CLEARED 7 PATTERNS` | bank.c:1811, 1861, 1886 | pool | done | NOTE | no | n/a | n/a |
| `STOP TO EMPTY` / `NOTHING TO EMPTY` | bank.c:1848; ui_input.c:1779-1788 | pool | empty while playing / nothing there | REFUSAL | no | playing / yes | yes / no |
| `CLEAR FAILED` | bank.c:1791, 2116 | pool, entry | flash error | REFUSAL | no (empty second) | no | no |
| `NOTHING UNUSED` | ui_input.c:1779 | pool | clear-unused with none | REFUSAL (mild) | no | yes | no |
| `NOTHING TO CLEAR` | ui_input.c:1785 | pool | clear an unused pattern | REFUSAL (mild) | no | yes | no |
| `USED BY 3 ENTRIES` | ui_input.c:1795 | pool | clear a pattern still named | REFUSAL | no | no | no (does not say which, nor how to free) |
| `PICK WITH A KNOB FIRST` | ui_input.c:1749 | pool / SAVE actions | an action with nothing picked | REFUSAL | no | yes | yes |
| `PATTERN 05 CLEARED` / `PATTERN CLEARED` | ui_input.c:2593 | after a confirm | done | NOTE | no | n/a | n/a |
| `AUTOMATION CLEARED` | ui_input.c:2559 | after a confirm | done | NOTE | no | n/a | n/a |

## PROJECT / save / USER presets / names

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `STOP TO SAVE` | project.c:1403, 1466; upreset.c:294, 516; ui_name.c:220; ui_input.c:1816, 1857 | SAVE, NAME | any save while playing | REFUSAL | no | playing | yes |
| `STOP TO RENAME` | ui_name.c:114, 220; upreset.c:516 | NAME | rename while playing | REFUSAL | no | playing | yes |
| `STOP TO DELETE` / `STOP TO ERASE` | project.c:1868; upreset.c:516 | SAVE | delete while playing | REFUSAL | no | playing | yes |
| `SAVE ERROR` | project.c:1407, 1421, 1483; upreset.c:528; slice_store.c:144 | SAVE | flash write failed | REFUSAL | no | no | no |
| `SAVE FORMAT ERROR` | project.c:1416, 1477, 1479 | SAVE | pack failed | REFUSAL | no | no | no |
| `SAVED` | project.c:1428 | SAVE | saved to flash | NOTE | no | the dirty mark (not checked) | n/a |
| `SAVED UNTIL POWER OFF` / `RENAMED ...` / `ERASED ...` / `DELETED UNTIL POWER OFF` | project.c:1436, 1497, 1890; upreset.c:526 | SAVE | no flash: RAM only | **STATE** | no | **no** | no |
| `RENAMED` / `PROJECT DELETED` / `NEW PROJECT` / `LOADED` / `RESTORED` | project.c:1495, 1888, 1944, 1600, 2027 | SAVE, boot | done | NOTE | no | n/a | n/a |
| `OLD FORMAT` / `EMPTY SLOT` | project.c:1470, 1612; ui_name.c:112; upreset.c:512 | SAVE, USER | slot has an old or no project | REFUSAL | no | yes (the slot list) | no |
| `DELETE ERROR` | project.c:1877 | SAVE | flash erase failed | REFUSAL | no | no | no |
| `EMPTY SLOT` (delete) | project.c:1872 | SAVE | delete an empty slot | REFUSAL (mild) | no | yes | no |
| `SESSION NOT RESTORED` + `IT STOPPED BEFORE` | project.c:2034 | boot | last run crashed, restore skipped | **STATE** | **yes** | no | no (it says why, not what to do) |
| `NAME FULL` | ui_name.c:130 | NAME | 12th char etc. | REFUSAL (mild) | no | yes (name drawn) | no |
| `LOADED 03 NAME` / `SAVED ...` / `ERASED ...` / `RENAMED ...` | upreset.c:521, 530 | USER presets | done | NOTE | no | n/a | n/a |
| `TOO LONG TO SAVE` | slice_store.c:144 | slices | slice data too big | REFUSAL | no | no | no |
| `SLICES SAVED` / `MIX SAVED` | slice_store.c:146 | slices | done | NOTE | no | n/a | n/a |

## MENU / settings / MIDI / system

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `WAITING FOR USB CLOCK` / `TRS CLOCK` + `MENU > MIDI > CLOCK` | ui.c:724 | any, playing | PLAY with CLOCK external and no pulses, once per start | **STATE** | **yes** | **no** (music just stands still) | yes, in part 2 |
| `BPM LOCKED` + `GLO + SELECT: TEMPO` | ui_input.c:2778 | HOME, SELECT turned | MENU > BPM LOCK on | **STATE** / REFUSAL | **yes** | partly (header BPM lights, `ui.bpm_t`) | yes, in part 2 |
| `NO 320 MHZ` + (reason) / `RESET IN SWITCH` | main.c:293, 295 | boot | clock switch refused / tripped | **STATE** | **yes** | no | for `RESET IN SWITCH` yes |
| `CRASHED: NOW 320 MHZ` | main.c:310 | boot | a crash on 2 cores at 360 | STATE, said once | no | no | no |
| `CORE 2 FAILED: 1 CORE` | main.c:322 | boot | second core did not start | STATE, said once | no | MENU > CPU shows 1 CORE (not checked) | no |
| `UPDATE CANCELLED` | main.c:342 | boot | update mode left | NOTE | no | n/a | n/a |
| `MIDI LEARN ON` | midi_learn.c:95 | MENU | learn started | NOTE (a mode that lasts) | no | yes (learn screen, not checked) | n/a |
| `CC NOT LEARNABLE` / `LEARN FULL` | midi_learn.c:147 | learn | CC refused / table full | REFUSAL | no | no | no |
| `CC7 -> T1 CUTOFF` | midi_learn.c:154 | learn | learned | NOTE | no | n/a | n/a |
| `LEARN DONE` / `NO CC TO CLEAR` / `TURN A KNOB` / `T1 CUTOFF CC CLEARED` | midi_learn.c:166-173; ui_menu.c:570 | learn | key pressed | NOTE / REFUSAL (mild) | no | yes | `TURN A KNOB`: yes |
| `LEARN CLEARED` / `NOTHING LEARNED` | ui_menu.c:574 | MENU | clear all | NOTE / REFUSAL (mild) | no | n/a | n/a |
| `SETTINGS RESET` | ui_input.c:2574 | MENU > SYSTEM | after confirm | NOTE | no | n/a | n/a |
| `SETUP CANCELLED` | ui_input.c:2912 | first-boot setup | cancelled | NOTE | no | n/a | n/a |
| `LET GO: MENU` | ui_input.c:2494 | HOME held | hint while HOME held | NOTE (hint) | no | n/a | yes |
| `FADERS A` / `MASTER 80%` / `<param> <value><unit>` | smk_ui.c:211, 301, 327 | SMK-37 only | fader / bank | NOTE | no | n/a | n/a |

## Layers (HOLD a page button) and other pages

| Text | file:line | Page / context | Trigger | Class | Split | Cause after | Way out |
|---|---|---|---|---|---|---|---|
| `ONE LAYER AT A TIME` | ui_layer.c:146 | layers | a second layer button | REFUSAL | no | yes (layer drawn) | no |
| `HOLD [SEQ]: SHORTCUTS` | ui_layer.c:346 | layers | first tap of each layer button (once, kept in `layer_seen`) | NOTE (hint) | no | n/a | yes |
| `TAP: CLOCK IS EXTERNAL` / `RESTART: CLOCK EXTERNAL` | ui_layer.c:376, 694 | GLO | tap tempo / restart with external clock | REFUSAL | no | ? | no |
| `TAP 2 MORE` / `TAP 1 MORE` | ui_layer.c:389 | GLO | tap tempo | NOTE | no | n/a | n/a |
| `CLICK ON` / `COUNT-IN 1 BAR` / `CLICK LEVEL HIGH` | ui_layer.c:497 | REC layer | value changed | NOTE | no | yes | n/a |
| `KEYS SCENE` / `KEYS TRACK` | ui_layer.c:515 | PERFORM | changed | NOTE | no | yes | n/a |
| `<LANE> MUTED` / `ON` | ui_layer.c:599 | EDIT layer (drum) | black key | NOTE (**a latched state**) | no | partly (grid, not checked) | n/a |
| `ALL LANES ON` / `FX ALL OFF` | ui_layer.c:735, 743 | EDIT / PERFORM | OCT+ | NOTE | no | n/a | n/a |
| `NOTHING STAGED` / `CANCELLED` | ui_layer.c:765 | PERFORM | hold SAVE with nothing staged | REFUSAL (mild) / NOTE | no | yes | no |
| `NO SCALE ON DRUM` (`NO <page> ON <engine>`) | ui.c:1287 (page_none) | any page button | a family the engine does not have | REFUSAL | no | yes (the page does not change) | no |
| `<ENGINE>: T1-T4 ONLY` | ui.c:2105 | sound pages | a heavy engine asked on T5+ | REFUSAL | no | no | yes (says T1-T4) |
| `ENGINE FM6` | ui.c:2177 | sound pages | engine changed | NOTE | no | yes | n/a |
| `SOUND INITIALIZED` | ui.c:2160 | sound pages | after confirm | NOTE | no | n/a | n/a |
| `NO SOUNDS` / `NO FAVORITES` | ui.c:2340 | PRESETS knob | empty list | REFUSAL (mild) | no | yes | no |
| `NO SAMPLE` (with the no-file icon) | ui_input.c:2201-2204 | any | a sound uses a sample that is gone, once per track and source | **STATE** | **yes**, when another message is up it is queued in `msg2` | **no** (the sound plays a sine, drawn nowhere else, not checked) | no |
| `USR1 EMPTY` / `PICK A USR SAMPLE FIRST` | ui_slice.c:87 | SLICES | slice on an empty slot | REFUSAL | no | yes | yes |
| `SLICES NOW MANUAL` | ui_slice.c:93, 120 | SLICES | grid touched on a hand-sliced sample | NOTE | no | yes | n/a |
| `SAMPLE TOO SHORT` | ui_slice.c:110 | SLICES | slicing a tiny sample | REFUSAL | no | no | no |
| `PICK A SLICE` / `NOTHING BEFORE TO JOIN` | ui_slice.c:176, 184 | SLICES | join / split with no valid slice | REFUSAL | no | yes | no |
| `32 SLICES AT MOST` / `SLICE TOO SHORT` | ui_slice.c:192 | SLICES | split refused | REFUSAL | no | partly | no |

## Counts

Counted from the rows above by their class column. A row may cover several call sites with the same text. About 215 call sites in all, in 16 `.c` files.

| Class | Rows | Share |
|---|---|---|
| REFUSAL | about 69 | about half |
| NOTE | about 67 | about half |
| STATE | about 8 | small, and the ones that matter most |

These come from a grep of each row's first class word. Mixed rows ("NOTE / REFUSAL", "NOTE + REFUSAL") count under the first word. Treat them as ±5, not exact. Rows group sites with the same text, so rows are fewer than call sites.

Read it this way:
- **Almost every message is a one-shot.** Only 8 rows are true STATE, and every one of them is said once and then gone.
- **About 20 REFUSAL rows are really STATE** (pool full, entries full, automation full, mid-pattern, no sample, clock external). The condition outlives the message and nothing on the page shows it. These are the rows to redesign first.
- **About 10 NOTE rows hide a refusal in part 2 or in a suffix** (see the split table).

## The "you get lost" cases

REFUSAL or STATE where the cause or the way out disappears with the message. Ranked by how often the owner would hit it while building a song (my judgment from the code; the owner should correct the order).

| Rank | Message | Why the owner gets lost | What is missing |
|---|---|---|---|
| 1 | `PATTERNS FULL` (+ `SAVE > PATTERNS: CLEAR`) | Hit when copying, NEW pick, switching patterns, saving, clearing, INSERT. The pool stays full. The way out is in part 2, 1.5 s later. Nothing on the page says the pool is full. Ten call sites. | A drawn "pool full" and a path to the pool view |
| 2 | `CAN'T CUT BAR 13` + `MID-PATTERN` | Hit on every cut, paste, delete and INSERT on a bar inside a pattern. Part 1 and part 2 show apart. After 3 s nothing shows which bar is bad or why. INSERT keeps `tli.rc` but does not draw it. | A mark on the bar, "inside pattern 04 (bars 12-15)", and the way: cut at 12 or 16 |
| 3 | `STOP TO SAVE` / `EDIT` / `CLEAR` / ... | About 25 call sites. Fine as text, but nothing says the edit was dropped. After the message the playing transport is the only cause. | Low priority: the cause is visible. A fix would be to not refuse, e.g. queue the edit |
| 4 | `T3: 16 ENTRIES FULL` + `FEWER ENTRIES FIRST` | Cause (list full) shows no count. Way out is in part 2. | An entry count (16/16) on the track |
| 5 | `AUTOMATION FULL` (+ `AUTOMATION: DELETE ONE`) | 6 call sites, three with the way, three without (`ui_tools.c:675`, scene and entry launch part 2). It fires from other pages (`ui_notices`, after a load). | A count of records (64/64) and where to delete |
| 6 | `NO SAMPLE` | A sound plays a sine; the only sign is a one-off header word. | A marker on the track or sound page |
| 7 | `WAITING FOR USB CLOCK` + `MENU > MIDI > CLOCK` | Playing, silent. Said once per start. The way out is in part 2. | A persistent "EXT CLOCK, no pulses" mark |
| 8 | `SAVED UNTIL POWER OFF` (no flash) and the other `... UNTIL POWER OFF` | Work is not saved but is shown like a success. | A persistent unsaved mark |
| 9 | `SESSION NOT RESTORED` + `IT STOPPED BEFORE` | Said once at boot. A different project than expected. | A way out (what to do next) |
| 10 | `BPM LOCKED` + `GLO + SELECT: TEMPO` | Knob dead. Part 2 gives the way, 1.5 s later; said once per burst. | A mark on the BPM |
| 11 | `NO 320 MHZ` + why, `CORE 2 FAILED` | Rare, boot only. | n/a |
| 12 | `TAKE T1 PARTIAL` / `AUTO FULL` | Looks like success; part of the take was lost. Nothing says which. | A line in the TAKE box |
| 13 | `NOTHING TO COPY` (no way), `NO EMPTY ENTRY AFTER`, `NO SUCH PATTERN`, `NO REST FITS`, `TOO MANY PARTS`, `IN USE`, `USED BY n ENTRIES`, `CLOCK EXTERNAL` | Refusals with no way out and no drawn cause. | A way out each |

## Split messages (`msg2`)

The reason or the way out shows alone, after the first message ends. If the first is overwritten, the second is lost too.

| Part 1 | Part 2 | file:line | Kind |
|---|---|---|---|
| `T3: CAN'T CUT BAR 13` | `MID-PATTERN` | song_tl.c:549 | refusal, reason in 2 |
| `T3: 16 ENTRIES FULL` | `FEWER ENTRIES FIRST` | song_tl.c:552 | refusal, way in 2 |
| `NOTHING COPIED` | `SHIFT + OCT-: COPY` | song_tl.c:665 | refusal, way in 2 |
| `CUT BAR 4-7` | `NOT COPIED` | song_tl.c:760 | note, hidden refusal in 2 |
| `PATTERNS FULL` | `SAVE > PATTERNS: CLEAR` or `STOP TO SAVE` | via `ui_way`, ten sites | refusal, way in 2 |
| `AUTOMATION FULL` | `AUTOMATION: DELETE ONE` | ui_events.c:227; ui.c:1841; ui_input.c:2213 | refusal, way in 2 |
| `SOUND EDITED` | `SAVE > USER FIRST` | bank.c:2020 | refusal, way in 2 |
| `WAITING FOR USB CLOCK` | `MENU > MIDI > CLOCK` | ui.c:724 | state, way in 2 |
| `BPM LOCKED` | `GLO + SELECT: TEMPO` | ui_input.c:2778 | state, way in 2 |
| `NO 320 MHZ` | the reason / `RESET IN SWITCH` | main.c:293 | state, reason in 2 |
| `SESSION NOT RESTORED` | `IT STOPPED BEFORE` | project.c:2034 | state, reason in 2 |
| `LOADED SCENE 3` / `LOADED T2.3` | `AUTOMATION FULL` / `PATTERNS FULL` | bank.c:1721, 1766 | note, refusal in 2 with no way |
| `UNDO T1 TAKE` | `[OCT-] BACK  OCT+ REDO` | ui.c:1928 | note, hint in 2 |
| `COOKED 3`, `SEQUENCE CLEARED`, `TAKE T1` | `HOLD [SAVE]: UNDO` | ui_layer.c:415, 430, 453; ui_take.c:589 | note, hint in 2 (first time only for layers) |
| any message up | `NO SAMPLE` | ui_input.c:2202 | state queued behind a note |

In `tl_refuse` the rc 3 case builds part 1 in two steps (`ui_way`, then the bar number appended to `ui.msg`). That is the code's own sign that a two-part message is a workaround. The message buffer is 24 chars; `T3: CAN'T CUT BAR 13` is 20.

## Duplicates and inconsistent wording

| Situation | Wordings found | Note |
|---|---|---|
| Pool full | `PATTERNS FULL` + `SAVE > PATTERNS: CLEAR` / `PATTERNS FULL` + `STOP TO SAVE` / bare `PATTERNS FULL` (song_tl.c:567) / `NO EMPTY ENTRY AFTER` / `CLEAR FAILED`, `SAVE ERROR` for the same code | Same cause, five answers. The bare one has no way |
| Playing blocks an edit | `STOP TO SAVE` / `EDIT` / `CLEAR` / `EMPTY` / `RENAME` / `DELETE` / `ERASE`, and `CLOCK EXTERNAL` for the clock | One pattern, nine verbs. Consistent, but each is a refusal that has no state |
| Nothing there | `NOTHING TO COPY` / `CLEAR` / `EMPTY` / `DELETE` / `COOK` / `UNDO` / `REDO`, `NO NOTES`, `NO LOCKS`, `NOTHING COPIED`, `NOTHING UNUSED`, `NOTHING STAGED`, `NOTHING PLAYED`, `NOTHING LEARNED`, `EMPTY` (entry), `EMPTY SLOT`, `NO SOUNDS`, `NO FAVORITES` | Twenty ways to say "nothing to act on" |
| Flash not available | `SAVED UNTIL POWER OFF`, `RENAMED UNTIL POWER OFF`, `ERASED UNTIL POWER OFF`, `DELETED UNTIL POWER OFF`, `STORAGE ERROR` | `STORAGE ERROR` (pool) and `UNTIL POWER OFF` (project) are the same cause |
| Flash write failed | `SAVE ERROR` / `ERASE ERROR` / `DELETE ERROR` / `CLEAR FAILED` / `SAVE FORMAT ERROR` | Different words for the same outcome |
| Pattern still used | `IN USE` (bank.c:1803) / `USED BY 3 ENTRIES` (ui_input.c:1795) | The second is better; the first is the code path reached when the UI skips the check |
| External clock blocks | `CLOCK EXTERNAL` / `TAP: CLOCK IS EXTERNAL` / `RESTART: CLOCK EXTERNAL` | Three wordings |
| Cancel | `CANCELLED` / `UPDATE CANCELLED` / `SETUP CANCELLED` / `EUCLID CANCELLED` / `FREE TAKE: BACK` / `UNDONE: ...` / `BACK` | Cancel, undo and revert use different words |
| Empty vs. cleared | `T2.3 EMPTY` (a refusal), `EMPTIED 05` (done), `CLEARED 05` (done), `T2.3 CLEARED` (done) | `EMPTY` is both a status and a verb |
| Tag formats | `T3: CAN'T CUT...` (with colon) vs `T2.3 EMPTY` / `T2 MUTE ...` (no colon) vs `TAKE T1` | Three ways to name the track |
| Full | `16 ENTRIES FULL`, `LEARN FULL`, `NAME FULL`, `MOMENTARY FULL`, `AUTOMATION FULL`, `PATTERNS FULL`, `32 SLICES AT MOST`, `64 STEPS: NO ROOM` | Eight forms of "limit reached"; only two give the limit |
| `ui_way` with an empty way | bank.c:1791, 1933; project.c:1407 | Used as `ui_say`; the `msg2` is empty. Harmless, but shows `ui_way` is used for "a refusal", not for "has a way" |
| Hint vs. result | `HOLD: CLEAR` (a hint) / `KEYS RECORD LIVE` (a mode) / `MOMENTARY` (a mode) | Mode changes and hints use the same one-shot channel as results |

## What the inventory shows (for the redesign)

- **One channel for three things.** Every call goes through `ui_say`: results, hints, modes, refusals, states. The 1.5 s timeout fits only results.
- **Most REFUSAL messages already carry a cause that is visible by looking elsewhere** (playing, empty, empty slot). The bad ones are those whose cause is *invisible* on the page: pool full, entry list full, automation full, mid-pattern, no sample, clock not running, not saved. Those are the STATE class in disguise.
- **The split exists because the 24-char buffer is too short.** The two-part form was added as a workaround ("U4, F3").
- **A newer message erases an older one, and its `msg2`**, so a refusal during a knob turn can vanish unread.
- **Some NOTEs hide a refusal** (`CUT ... NOT COPIED`, `LOADED ... AUTOMATION FULL`, `TAKE PARTIAL`). They look like success.
- **Not checked:** whether the footer, the track strip or the pool view already show some causes (marked `?` or "not checked"). The unit and the emulator were not run.
