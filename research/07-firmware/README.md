# Model C in the firmware

See also: [ui-review-2026-12.md](ui-review-2026-12.md), the UI review, and [to-rethink.md](to-rethink.md), what
it turned up that needs its own design pass (recording, the header's position).

Decision 2 (research/04-composing/02-models.md): model C is built first as a **view over today's track lists**.
Each stage runs in the browser emulator (`web/emu`, see research/README.md) and in the host renderer
(`tests/ui_render.c`).

## Stage 1 · SEQ › SONG drawn as a timeline (done, 2026-12-04)

![The example song, stopped, playing, and longer than the window](../04-composing/img/stage1-timeline.png)

- `firmware/src/ui_graph.c` `graph_song_tl`: the six lists on one bar ruler. A pattern, or a chain of them, is one
  clip as wide as its length times its REPS, labelled with its pattern numbers ("05-08") and repeats ("01 x4"); a
  thin dark line at each repeat, a notch at each join of a chain; a REST a dash. The clip each track is on is lit in
  its colour, the one staged to come next outlined, the selected track's entry (KNOB 1) framed. The song's position is
  a line while it plays. A song longer than 64 bars shows a 64-bar window round the cursor.
- `SKIFF_TL` (default 1) switches it; 0 brings back the tiles.
- The knobs, keys and footer are today's SONG page: ENTRY PATTERN REPS SONG, OCT+ to make or play. Only the drawing
  changed.
- `tests/ui_render.c`: scenes `song_tl`, `song_tl_play`, `song_tl_long` with the composing example song in the lists
  (INTRO, A, B, A, OUTRO: 16-bar parts as chains of four 4-bar patterns).

Known gaps:
- `tests/ui_golden.txt` still holds the tile pictures of the SONG scenes: the full test run will report them as
  changed.
- Sections don't exist yet: the ruler shows bars only.

## Feedback from stage 1 (fixed, 2026-12-04)

- **F1 · Entry sounds.** Done: an entry with a sound (SONG's K2 › SOUND) has the top-left corner of its start cut,
  as the tiles had (mirrored), so you see where a track changes sound.
- **F2 · Playhead.** Done: `tl_pos` counts a chain's repeats for the whole chain (`chain_rep`, through
  `bank.c` `chain_reps_made`). Scene `song_tl_chain`: BASS A ×2, second time round, its second part: bar 25. The
  header's BAR n OF m still comes from Skiff's `song_at`, which says bar 9 there (an upstream bug, left alone).
- **F3 · Design.** Done: a sound per section cell is open question 1 in 03-interactions.md, for stage 3.

## Stage 2 · Bar ranges (done, 2026-12-04)

The owner chose bar ranges over named sections: no new data, the song's shape edited as bars across every track.

![B selected (bars 21-36), then cut out: the A after it moves back](../04-composing/img/stage2-bars.png)

| Control on SEQ › SONG | Does |
|---|---|
| PRESETS | moves the bar cursor (its number in a tab on the ruler, a dotted line down the lanes); KNOB 1's entry follows it on the selected track |
| KNOB 1 (ENTRY) | as before; the bar cursor jumps to the entry's first bar |
| SHIFT + PRESETS | stretches a range from where the cursor was (a bar under the ruler, its ends dotted) |
| SHIFT + OCT− | copies the range (none: the cursor's bar), every track: "COPIED BARS 21-36" |
| SHIFT + OCT+ | pastes it at the cursor's bar; what was there moves on |
| SHIFT + EDIT | cuts the range out (and copies it); what follows moves back. Was: empty the entry |
| SHIFT + PLAY | plays from the cursor's bar, chain repeats counted. Was: from the entry |
| hold SAVE | undoes an edit ("UNDO PASTE", "UNDO CUT"): the lists' undo copy, as CLEAR SONG has |

The SHIFT map (hold HOME) lists them. Edits want the transport stopped ("STOP TO EDIT").

How (`firmware/src/song_tl.c`, included at the end of `bank.c`): each track's entries become pieces in time (a pattern
or chain block with its REPS, a gap for a REST); the range's ends are cut into them; the pieces are moved and written
back as entries. A cut can fall between passes of a repeat, between a chain's parts, or anywhere in a REST. What
can't be done is refused with the reason, and every list stays as it was:

- **Inside a pattern's pass** ("T1: CAN'T CUT BAR 7", then "MID-PATTERN"): needs half bars, a later stage.
- **More than 16 entries** ("T4: 16 ENTRIES FULL"): first the same block twice in a row is tried as one (A A → A ×2).
- **Silence that isn't a whole number of sixteenths** ("T2: NO REST FITS"): only after patterns at 1/32 or in
  triplets. Any other length is a REST of its own length (below).

Details:
- A cut that splits one entry joins its two ends again (03 ×8 less 2 bars → 03 ×6, not 03 + 03 ×5); entries that
  were apart stay apart.
- An entry's sound (K2 › SOUND) goes with it. The piece after a cut gets the sound that was playing there, so the
  rest of the song sounds as before. Not kept: going back to the track's own sound after a pasted piece that has one.
- A track whose list is shorter than the song loops (SONG ON). An edit past its end leaves it alone, unless the
  clipboard has something of its own to paste there (then RESTs fill up to the cursor).
- After an edit, each track goes to its entry at the cursor's bar.
- Scenes keep their entry letters, which an edit may move.

Checks:
- `tests/song_tl_test.c` (in `tests/run_tests.sh`), on the example song:
  - cut B and paste it back gives the same lists;
  - A pasted twice becomes chains ×2;
  - a refusal mid-pattern and at 16 entries;
  - a chain's part cut out;
  - a chain ×3 cut in its second pass;
  - a cut inside a repeat;
  - a copy past a short track's end.
- Renderer scenes `song_tl_range` and `song_tl_cut`.
- The emulator, on a small song: copy, paste, undo, cut, play from bar 4, STOP TO EDIT while playing, the SHIFT map.

Known gaps:
- `tests/ui_test.c` checks SONG's controls of before (PRESETS the entry, SHIFT + EDIT empties it); `run_tests.sh`
  builds it with `SKIFF_TL=0`.
- Not measured on the device: there is no ARM toolchain here. Stage 2 adds about 2.5 KB of RAM: the clipboard (64
  pieces), the track at work, a copy of the lists for refusals, and the cut's scratch. length.md counted about 6.7 KB
  free. The firmware build's pool check (build.py) has to pass before this goes on a unit.
- The timeline still doesn't draw a short list looping under the rest of the song.

Where it lives: still SEQ › SONG. Moving it to HOME waits for the owner's answer.

## Rests of their own length (done, 2026-12-04)

Before this, a REST had no length of its own: it lasted as long as the pattern before it on its track (one at the start
of a list, as long as the list's last pattern), times its REPS. So a cut or a paste that left, say, 2 bars of silence
after a 4-bar pattern had no way to be written, and was refused ("NO REST FITS"). The owner asked for rests with their
own length (half-bars.md option c), ahead of half bars.

- **Data.** The entry byte's values above REST (66–255) were unused: `PAT_REST + n` is now a REST of n sixteenths
  (`core.h` `rest_ld`, `rest_own`). It plays as an empty pattern: n steps of 1/16 up to 64 (4 bars), n/2 of 1/8 up to
  128 (8 bars), n/4 of 1/4 up to 188 (11¾ bars); REPS repeats it as for any entry. No new storage, no RAM: the lists,
  their undo copy, the project record and COPY+ carry it as they carry any entry.
- **Playback.** `bank.c` `stage_entry` and `ent_go` give the track that LEN and DIV for the rest, where a REST keeps the
  track's own. `ent_len48` (the timeline, the BAR n OF m count) reads its length, and a plain REST after it takes its
  length, as it plays.
- **The bar-range edits** write a plain REST when the silence is a whole number of the length before it (so a song
  edited without odd lengths stays loadable on older Skiff), else rests of their own length, in as few entries as fit
  (10 bars: one REST of 10 bars). A plain REST first in a list, when the list ends on a rest of its own length, becomes
  one of its own too (it would take the wrong length). Silence either side of a cut becomes one rest.
- **On screen.** A rest stays a dash on the timeline, as long as it lasts. SONG's PATTERN card says REST; KNOB 2
  starts from REST on one; the footer says its bars.
- **Older firmware** refuses a project holding one, as it refused REST itself before 2.0 (#28: `project.c`
  `proj_ent_ok` refuses an entry byte past REST). That answers, for rests, the open question of drift or refuse.
- **The web editor** (`editor_song.c`) reads one as a plain REST; written back from the editor, it loses its length.

Checks:
- `tests/song_tl_test.c`: 2 bars cut from a 4-bar REST (R2b at the end, and the first REST R4b because the list now
  ends on one); bar 2 cut from a list's first REST (R3b); 10 bars of silence pasted (R10b); each REST's length as
  drawn; the LEN and DIV the track plays on one; the lengths that exist.
- `web/emu/rest_check.c` (in `run_tests.sh`): the real loop, natively. A, a REST of half a bar, B: the REST comes in
  after A's bar with LEN 8 at 1/16, B 1,005 ms later at 120 BPM (a bar is 2,000 ms); saved, and loaded on a fresh
  device.
- `tests/project_test.c`, `tests/bank_test.c`: a byte past REST that is no length (65 sixteenths) still refused; a REST
  of a bar of its own (`PAT_REST + 16`) kept.
- Renderer scene `song_tl_rest`.
- The suites that include the lists (ui, bank, project, persistence, editor, with their LEGACY, SMK-37 and release
  builds) pass. `run_tests.sh` as a whole stops at the firmware image (`build/felucca.fwsc`), which needs the ARM
  toolchain.

## Sample songs for the emulator (2026-12-04)

`web/emu/samples.c` makes two projects through the firmware's own code (sounds, patterns kept into the bank, lists,
the autosave), checks each loads back the same on a fresh device, and writes the flash as `build/emu/samples/NAME.json`.
`web/emu/build.sh` makes them. The emulator's start screen loads one: `?sample=average` or `?sample=edge`. Each keeps
its own storage, apart from your own flash, and keeps your edits until "start it over".

- **average** (110 BPM, 40 bars): INTRO 4, VERSE 8, CHORUS 8, VERSE 8, CHORUS 8, OUTRO 4. T1 drums in 1-bar patterns
  (fills), T2 bass 2-bar, T3 pads and T4 lead 4-bar (chains in the chorus, REST before them), T5 piano in verse 2 only
  (its list shorter than the song). T6 unused.
- **edge** (96 BPM, 76 bars): T1's list full (16 entries), a half-bar break that puts it off the bar for bars 56-59, a
  REST of its own length, past the 64-bar window. T2 3/4-bar patterns, a chain ×3, a plain REST first, a REST of 5
  sixteenths, an empty entry. T3 at 1/8, entry sounds, a 10-bar REST. T4 13 steps at 1/32, REPS 16. T5 triplets, 7
  steps. T6 one 2-bar entry looping under it all.

What a cut does on them (all ranges tried natively):
- average: only ranges on the 4-bar lines cut (1-4, 5-8, …); any other is refused (T2's 2-bar bass, T3's 4-bar pads,
  mid-pattern). A finding: in a song of 4-bar patterns, bar ranges are 4-bar ranges.
- edge: single bars cut in 19-20, 22-26, 39-55, 60-76; refused elsewhere with T1, T2, T3 or T4 named. Bars 21-24:
  "T4: NO REST FITS". Copy 40-43, paste at bar 8: "T1: 16 ENTRIES FULL" (beat ×8, ×4, ×8 would be ×20, past REPS 16).

## Feedback from the samples: zoom and scrolling (done, 2026-12-04)

Before: no zoom. The whole song was fitted to the screen (40 bars: 5.5 px a bar), past 64 bars a 64-bar window that
slid with every move of the cursor; no scroll bar; labels rarely fitted.

- **Zoom.** SHIFT + ALGORITHM on SEQ › SONG: 4, 8, **16** (to start), 32, 64 bars, the whole song; right in, left
  out, a detent a step; the header says "ZOOM: 16 BARS". A song shorter than the zoom is shown whole. The SHIFT map
  lists it (+ ALGO ZOOM, in KEYS' place). Not saved: 16 bars after a power cycle.
- **Ruler.** A number every bar at 4 bars, every 2 at 8, every 4 at 16 (as before at 32, 64); a tick a beat at 4 and
  8 bars.
- **Scrolling.** The window moves only when the cursor nears an edge (2 bars' margin at 16, 4 at 32, none at 4), not
  at every move. Playing, it follows the song's position: a page on when the line reaches the right edge, back to
  the start when the song goes round. Moving the cursor while it plays takes the window back to the cursor; STOP too.
- **Scroll bar.** 2 px under the lanes, when the window is less than the song: the whole song, the window on it, the
  cursor's tick, the range in the accent colour, the song's position while it plays.
- **Repeat lines through labels.** A repeat's dark line is drawn under the label too (the letters over it), so "02 x7"
  no longer hides two of its lines.

Checks: `tests/song_tl_test.c` (the window at the edges, paging while playing, the zoom's ends, a song shorter than
the zoom); renderer scenes `song_tl_whole`, `song_tl_zoom4`; the emulator (zoom 16 → 8 → 4 → 16 on the average
sample). How it looks on a unit's screen at arm's length is not checked.

## Letters for patterns, ordinals for entries (done, 2026-12-04)

The owner's call: a display change only, nothing saved differently (`ui.c pat_num`, `ent_name`, `ent_tag`).

- **Patterns** show as letters: A..Z, then AA..AZ, then BA..BL (64). Everywhere a pattern number was: the PATTERN
  card, the timeline's clips ("E-H", "Y-AB"), SAVE › PATTERNS, the dialogs ("CLEAR PATTERN W?").
- **Entries** show as ordinals: 1ST..16TH ("T2 3RD", "COPY TO 6TH-7TH", "CLEAR 3RD ENTRY?"). PERFORM's cells, which
  named entries by letter, show 1..16.
- Messages stay within 24 characters: chain copies say "COPIED TO 3RD-4TH".
- Built without the timeline (`SKIFF_TL=0`) everything is as upstream: numbers and entry letters.

## LENGTH: one value, by passes or by steps (done, 2026-12-04)

This replaces the first take, "Half bars: END", where END was a second setting under SHIFT + KNOB 3, next to REPS,
and was allowed only on a chain's last part. The owner's question was why there are two values. One LENGTH says
what matters (how long the entry plays) and is simpler to set. The owner's choices: KNOB 3 moves by **passes**
(repeats), and SHIFT + KNOB 3 moves by steps. A chain may end inside any of its parts (variant B).

**What it is.** An entry plays for LENGTH = (passes − 1) × round + the steps of its last round:
- A round is one pass of a pattern, or for a chain, all its parts one after another.
- Saved as REPS plus END: END is the steps into the last round, and 0 means the whole round.
- 4 bars ×1.5 = 4 bars, then 2 bars: 6 bars.
- For a chain A-B-C (4 bars each), ×1.5 plays A B C, then A and half of B: 18 bars.
- A REST counts in passes of the pattern before it, as REPS did. A REST of its own length is still the way to set a
  gap directly.

**On the unit (SEQ › SONG).**
- **KNOB 3: by passes**, as REPS was: ×1, ×2, …, ×16.
  - From a length that isn't whole, the first detent rounds: ×1.5 goes up to ×2 or down to ×1.
- **SHIFT + KNOB 3: by steps**, 1 step a detent, from 1 step to 16 rounds.
  - It crosses pass boundaries both ways: 1+16, 1+17 …, 1+0 = ×1, 0+31.
  - The header says "T2 6TH x1+17". On an empty entry: "T2 6TH EMPTY".
  - The SHIFT map lists it as "+ KNOB 3 BY STEP" (in OCTAVE's place; OCTAVE still works everywhere).
- **The LENGTH card** (it was REPS) reads the value as follows:
  - whole passes: "2"
  - quarters: "1.5", "2.25", "0.75"
  - otherwise passes + steps: "1+19", or "0+28" for less than a pass.
- **Timeline:** the clip is as long as it plays, labelled "E x1.5". Its end's top right corner is cut (the mirror of
  the sound mark). A chain's label carries the length too, and the footer's BARS cover the whole chain.
- **Bar edits** make a LENGTH instead of refusing:
  - **A CUT that starts inside a pass.** For example, bars 7-8 out of a 4-bar pattern ×2: the entry before the cut
    becomes "×1+32". Inside a chain, the part where the cut falls becomes a piece of its own, and the parts after it
    follow. What it cut is not copied, because it would start part-way (there is no START): the message says
    "CUT BARS 7-8 / NOT COPIED".
  - **A COPY that ends inside a pass** ends with that length. Pasted, it plays just those bars.
  - **Still refused:** cutting a range whose *end* is inside a pass (what follows would start part-way); a paste
    inside a pass; a cut on a point that is not a step (patterns with 2- or 4-bar steps).
  - Two runs of one pattern with a short pass between them stay two entries: ×2 then ×1.5 is not ×3.5.

**Saved.** SKF4 layout 3, 5 bytes an entry:
- byte 1: the pattern
- byte 2: REPS in the low 5 bits, END's top 3 bits above them
- byte 3: END's low byte
- bytes 4-5: the sound

END runs to 11 bits, up to 16 parts × 64 steps. A project still has 138 of its 2560 bytes free. Layouts 1 and 2 still
load, since reading them costs nothing (see "No compatibility with Skiff's saved data" in
[../README.md](../README.md)). The undo copy (SAVE held) holds the lengths, COPY+ copies them, and clearing an entry or
the song clears them.

**Playing.**
- The staged entry carries the cut (`launch.c launch_t.cut`, the steps into the part). The swap comes after that step
  instead of at the pass's end (`launch_due`, `launch_ahead`).
- `song_poll` finds the part and step where a chain's last round ends (`bank.c blk_end_part`) and stages the next
  entry there.
- A chain alone in its list starts its rounds again (`chain_new`). An entry alone with a short pass loops that pass.
- SONG off: an entry loops whole, because LENGTH is a song setting.
- These all count the short pass: the song's length, BAR n OF m, the playhead, and SHIFT + PLAY from a bar
  (`ent_end`, `ent_sh48`, `ent_span48`, `ent_at48`).

**Samples.** Open a sample with "start it over" to get these.
- average: the bass's last entry ×1.5 (out for the last bar).
- edge:
  - T1's last entry ×1.75
  - T2's chain ×2+12 (it ends a third of the way into its round)
  - T3's pad ×1+10

**Checks.**
- `bank_test` runs on the real sequencer loop:
  - an entry ×2 ending after step 2, then the next
  - a chain A-B ×2 ending in A, then C
  - the chain alone, which rounds again
- `song_tl_test`:
  - cuts and copies making lengths, in lone entries and in chains (a cut inside a chain's part)
  - refusals
  - the two KNOB 3 moves across pass boundaries
- `project_test`:
  - the layout 3 round trip, END 1000 included
  - layout 1 read (layout 2 is not tested: its bytes are layout 3's with END under 256)
  - END past 1024 (16 × 64 steps) refused
  - pattern references
- Renderer scene `song_tl_end`.
- In the emulator on the average sample, on T2's 6TH:
  - the card read "1.5 x" and the clip "E x1.5"
  - SHIFT + KNOB 3 went to 1+17, then down through 1+10 to 0+28 and 0+18
  - KNOB 3 then went to 1, then 2

**Not checked / known.**
- `launch_step`'s ISR cost: `tests/target_budget.txt` pins its loop instructions from the ARM build, and this machine
  has no ARM toolchain to measure the added compares.
- The web editor (Skiff Studio's song list) does not show or set the length, but it keeps the lengths that are there.
- DIR other than FWD: the length counts steps played (`seq_cnt`), so on REV it stops K steps from the back.
- The UI golden (`tests/ui_golden.txt`) is not updated for letters or lengths.
- "0+28" for less than a pass: owner to say whether it should read in steps or bars instead.

## INSERT and delete on a track (done, 2026-12-04)

The owner wanted a way to add a wait without moving everything after it closer. It became an INSERT mode with a
preview, plus delete. The owner's choices: INSERT opens when you hold OCT+; KNOB 4 sets whether only this track or
every track is pushed; OCT- cancels; the preview has both picture and sound; you insert between entries; delete is
REC + EDIT. (The first take had OCT- switching the tracks; the owner moved that to KNOB 4 and made OCT- cancel.)

**INSERT (SEQ › SONG).**
- **Hold OCT+** to open it. A tap still puts KNOB 2's pick into the entry, as before.
- It opens before the picked entry, holding KNOB 2's pick if there is one, else a 1-bar REST (a wait).
- **While it is open:**
  - **KNOB 1** (or PRESETS) moves the insert point from gap to gap: the track's start, between entries, its list's end.
  - **KNOB 2** picks what goes in: NEW, REST, or any pattern there is.
  - **KNOB 3** sets the length by passes (a REST by bars); **SHIFT + KNOB 3** sets it by steps, as LENGTH does.
  - **KNOB 4** sets PUSHES: left for this track, right for every track.
  - **PLAY** plays from the bar before the insert. A change while it plays starts it again from there.
  - **OCT+** keeps it ("T2 2ND INSERTED"; one undo, so SAVE held puts it back).
  - **OCT-** or **HOME** takes it out again ("INSERT CANCELLED") and stays on SONG. Leaving the page does the same.
- **On screen:**
  - The cards read INSERT (where), PATTERN, LENGTH (BARS for a REST), PUSHES (TRACK / ALL).
  - The new clip is framed in the accent, and its bars are marked on the ruler.
  - The footer shows OCT+ PUT IN and OCT- CANCEL.
- **How the preview works.** The insert is in the lists while the mode is open, so the timeline and playback are the
  real song. The lists from before are kept, as for any bar edit (`tl_was`). Every change rebuilds from them
  (`song_tl.c tli_apply`).
- **NEW** is silent while open. OCT+ makes the empty pattern then (the track's LEN and DIV), so a cancelled insert
  leaves no pattern behind.
- **Every track:** each other track gets a gap as long, at the same place. A track whose list is over by then is left
  alone. A track that is mid-pattern there refuses the whole insert, with the reason (for example "T1: CAN'T CUT
  BAR 18", then MID-PATTERN). OCT+ then does nothing until the insert point or KNOB 4 changes.
- **Other refusals:** a track past 16 entries ("T1: 16 ENTRIES FULL"); a transport that is playing when you open it
  ("STOP TO EDIT").
- **Blocked while open:** the bar copy, paste and cut, SAVE held (undo), and REC + EDIT. They say "INSERT OPEN" or do
  nothing.

**Delete: REC + EDIT** takes the picked entry out of its track and pulls the later entries in. On a chain it takes the
whole chain. The other tracks stay as they are, the sound in force carries on, and it says "T2 3RD DELETED" (SAVE held
puts it back). To make the combo work, REC on SONG now arms when you let go rather than when you press it, so
REC + EDIT never arms recording.

**Also fixed (found by the renders):** two cases of text spilling past the timeline's right edge in the LARGE font.
- The bar cursor's tab was clamped to the screen's edge, not the lanes'.
- A ruler number's room was assumed to be 12 px; it is now measured.

**Checks.**
- `song_tl_test`:
  - delete: an entry, and a chain picked on one of its parts
  - INSERT: a REST by default; KNOB 3; KNOB 2 to a pattern; SHIFT + KNOB 3; KNOB 1 back; KNOB 4 to every track
    (and right again: still ALL); OCT+; OCT- cancelling; the 16-entries refusal, with OCT+ doing nothing after it
  - the same under the address and undefined-behaviour sanitizers
- Renderer scenes `song_tl_ins` and `song_tl_ins_all`: 0 lint findings, 0 alignment issues.
- The other suites still pass: bank, project, editor, persistence, ui_test (TL=0; legacy, fm4, release), smk_ui,
  backup, robust, motion, song_check, rest_check.
- In the emulator (average sample, T2):
  - holding OCT+ opened it, and letting go put nothing in
  - KNOB 2 to A, KNOB 3 to ×2
  - PLAY: "FROM BAR 4"; KNOB 3 while playing: ×3, from bar 4 again
  - OCT+: "T2 2ND INSERTED"
  - REC + EDIT: "T2 2ND DELETED", nothing armed
  - HOME: "INSERT CANCELLED", the song as it was
  - again at the 1ST: KNOB 4 right, PUSHES ALL, every track pushed a bar; OCT-: "INSERT CANCELLED"

**Not checked / known.**
- **Every track mostly refuses in real songs:** another track is often mid-pattern at the insert point, and START
  doesn't exist yet. In the example song only the start lines up.
- **Discoverability:** the SHIFT map doesn't list HOLD OCT+ or REC + EDIT; its 12 places on SONG are full.
- **No timer:** the frame is static, with no pulse.
- **Not on the unit:** OCT+ held on the hardware (the HOLD time from MENU applies).

## A problem that lasts, shown while it lasts: INSERT blocked (done, 2026-12-04)

The owner set PUSHES to ALL where it would cut a track. All they got was two header messages, "CAN'T CUT BAR 13" and
then "MID-PATTERN", which disappeared. If you missed them or didn't know why, you were lost. The owner's call: mark it
on the timeline; keep OCT+ greyed out; let the problem take over the whole top bar and stay; show on the KNOB 4 card
that it is the cause. This is the first case of the wider rethink (message classes:
[../04-model/messages-inventory.md](../04-model/messages-inventory.md)): a lasting problem is drawn where it is, for as
long as it lasts, instead of a message that times out.

**What shows while it can't go in:**
- **The top bar** says why in REC's red (red words on the usual dark, a red rule under them; first take was black on red, too loud for the owner): "T3 T4 MID-PATTERN AT BAR 40", or "3 TRACKS .." for
  more than two. It uses the M font, or S if M doesn't fit; it is worded to fit, so it never scrolls. It stays until
  the cause is gone. A message can come over it (e.g. a refusal), and then it comes back. The other problems while
  INSERT is open use it too ("T2: 16 ENTRIES FULL", "T2: NO REST FITS").
- **The KNOB 4 card (PUSHES ALL)**: its value in red and a 2 px red outline. It is a new card role (`VR_WARN`) that
  every card look draws (BLOCKS, LARGE, classic).
- **The timeline**: on each track that blocks, the clip it would cut is outlined in red, with a red line where it goes
  in.
- **OCT+** is greyed out in the footer and does nothing; OCT- still cancels.
- **The preview stays:** the insert is drawn and heard on its own track only (what TRACK would do). Before, the whole
  insert vanished and it looked as if nothing had happened.

**How:** `tli_put` checks every track and records each one that is mid-pattern (`tli.blk`) instead of stopping at the
first, then puts in the own track's insert alone. `tli_why()` is the problem's text; the header draws it whenever it is
set and no message is showing (`ui_blocks.c draw_head_blocks`). The two messages from `tl_refuse` are gone from INSERT.

**Checks.**
- `song_tl_test`:
  - T3 and T4 starting with a 2-bar REST block at bar 5: both noted, the header's text, T1's insert alone, the other
    tracks as they were, OCT+ doing nothing
  - three tracks counted
  - KNOB 4 left clearing it all
  - the 16-entries text
  - passes under the sanitizers
- Renderer scene `song_tl_ins_blk` in every palette: 0 lint findings, 0 inks on their own colour.
- The ui, bank, project, editor, persistence and smk_ui suites pass.
- In the emulator (average sample), T2 at its list's end (bar 40, after E x1.5): PUSHES ALL gave "T3 T4 MID-PATTERN
  AT BAR 40", the red PUSHES card, and T3's G and T4's J outlined. KNOB 4 left cleared it at once.

**Known.**
- The red line where it goes in is faint where it meets the bar cursor's dotted line; the outlines carry it.
- Only INSERT uses the problem bar so far. The inventory lists the other lasting problems that should (done:
  the next section).

## Messages: notes, refusals and states (done, 2026-12-04)

From the inventory (research/04-model/messages-inventory.md): one channel, a 1.5 s word, carried notes,
refusals and conditions that last alike, and a refusal's reason or way out showed alone, 1.5 s after it.

**Three kinds.**
- **Note** (something happened): as before, a word right of the BPM for 1.5 s; a hint after it (HOLD SAVE: UNDO)
  as its second part.
- **Refusal** (you tried, it didn't happen): `ui_no(why, way)`. The whole top bar, as INSERT's problem bar: the
  reason in REC's red, the way out beside it in the text colour, a red rule under it; always in the small font (S).
  It stays until a key, a knob or a note after its first second (the gesture that was refused going on doesn't
  take it away), 10 s at most; a newer message comes over it. About 70 sites, every refusal there was.
  `ui_warn(done, not)` is the same bar for a result that did not do all of it: CUT BARS 7-8 / NOT COPIED:
  MID-PATTERN, LOADED SCENE 3 / AUTOMATION FULL, SAVED / UNTIL POWER OFF.
- **State** (something is wrong now, and changes what you hear or keep while you do nothing): a mark that
  stays while it lasts. Only three: NO SAMPLE in red on HOME's lane and the no-file icon in the header (the
  selected track) while a track plays a sine for a missing sample; the BPM's unit as the clock it follows
  (USB, TRS), red once PLAY stopped for want of pulses; the project's letter box red when there is no flash.
  The owner's call: a limit you meet only when you try (PATTERNS FULL, 16 ENTRIES FULL, AUTOMATION FULL) is
  no state, a permanent 64/64 would be noise; it is a refusal with its way out.

**Texts.** Mid-pattern names the pattern's edges: "T1: BAR 7 MID-PATTERN / USE BAR 5 OR 9". 16 ENTRIES FULL /
REC + EDIT: DELETE ONE. NO REST FITS / ONLY ON A 16TH STEP. CLOCK EXTERNAL (and TAP, RESTART) / MENU > MIDI >
CLOCK. INSERT OPEN / OCT+ PUT IN OCT- CANCEL. IN USE is USED BY n ENTRIES from both paths.

**Checked.** All host suites (song_tl's new refusal-channel cases), the renders (290 screens x 6 palettes, 0
lint findings; scenes msg_no, msg_no_long, msg_no_key, msg_warn, state_nosample, state_clock, state_ram). In the
emulator (average sample): SHIFT + EDIT on bar 2 said "T2: BAR 2 MID-PATTERN / USE BAR 1 OR 5", held past 5 s
without input, gone at the next knob turn.

**Known.**
- The 10 s cap counts frames; the emulator's frames run a little faster than the unit's, so it ends sooner there.
- The "nothing to act on" texts (NOTHING TO ..., NO NOTES, NO LOCKS, EMPTY SLOT) keep their words; they are
  refusals on the channel now, but still twenty ways to say one thing.
- Boot states (NO 320 MHZ, CORE 2 FAILED, SESSION NOT RESTORED) are refusals held until a key, not marks.

## Later stages

3. Within one track: a part picker on the cell under the cursor (NEW, COPY), its repeats; a range on one track only;
   part names (naming.md).
4. Endings; START (a pass beginning part-way), which would lift the last refusals above.
5. PERFORM capture.
6. If one long song per unit isn't enough: 32 entries a track, then 128 patterns (length.md).

## Waiting on the owner

- Part naming beyond letters: whether parts (A, B, OUTRO) get names of their own (naming.md).
- HOME as the SONG screen: redone separately.
