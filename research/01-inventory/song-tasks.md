# Song building today: task walkthroughs with action counts

Ten realistic arrangement tasks, done the shortest way the firmware allows today, with every physical action counted.
Concepts (C1–C31) and rules (R1–R37) refer to [song-model.md](song-model.md). Code citations are `file:line` in
`firmware/src`.

## Counting rules

- **1 action** = one button tap, one button **hold** (the hold itself), one key press, or **one encoder detent**.
  K1–K4, SELECT, PRESETS and ALGORITHM are all detented encoders (panel.c:14), so a knob "turn" of 5 values is 5
  actions. A combo is the sum: SHIFT+EDIT = HOME held (1) + EDIT (1) = 2.
- SONG's four knobs move one value per detent, no acceleration (ui_input.c:1472-1499). KNOB ACCEL is OFF by default
  (menu_items.c:385, ui_input.c:477), so PATTERN's LENGTH moves 1 step per detent.
- ALGORITHM moves one track per detent (ui_input.c:2620-2621).
- **[content]** = playing, recording or step-entering the notes of one pattern. Not counted; the number of content
  passes is given separately. Waiting is not an action but is listed when the user must wait.
- **KNOB 2 counts depend on the whole pattern pool** (R4): every kept pattern on the unit, from every project, is one
  detent on the way. Counts below assume a **new unit with an empty pool** at the start of task (a). On a unit with
  *n* other kept patterns between two values, add *n* detents to every KNOB 2 walk across them; COPY/NEW sit after the
  highest kept number, so with a full-ish pool each COPY can cost 30–60 detents.

## Summary

| Task | Actions | Content passes | Verdict |
|---|---|---|---|
| (a) 4-bar loop on 3 tracks → intro/verse/chorus/verse/outro | **270** (157 making the loop, of which 144 are LENGTH detents; 113 arranging) | 6 | Possible, long; arrangement alone 113 |
| (b) chorus variation, only drums change | **28** (+4 back to SONG) staggered; **52** column-aligned | 1 | Possible; the cheap way breaks the column = section reading |
| (c) repeat the verse 4× | **13** (one verse), 27 (both) | 0 | Easy, but per track, and 4x looks like 16x |
| (d) move/reorder a section (swap chorus and verse 2) | **34** | 0 | Awkward: no move; re-SET every slot on every track |
| (e) insert a section in the middle | **70** | 3 | Awkward: shift every later slot by hand, from the end |
| (f) delete a section in the middle | **21** done right; 12 the obvious way, which leaves 4 silent bars | 0 | Trap: deleting leaves a rest |
| (g) see where you are, jump to the chorus | **0–5** to see, **4** to jump (from SONG) | 0 | Possible; jump is unquantized; no section names |
| (h) perform the arrangement live (scenes) | **39** setup + **7** to play it | 0 | Possible; scenes can't use RESTs, no order/duration |
| (i) duplicate the song into a new project | **7 + name** shallow (shares patterns!); **114 + name** independent | 0 | The easy way silently links both projects |
| (j) find unused patterns and clean up | **6** | 0 | Easy to do; hard to know what "unused" will take |

---

## (a) From a fresh project: a 4-bar loop on 3 tracks, then intro → verse → chorus → verse → outro

**Start:** just after SAVE › PROJECT › NEW (a new unit: empty pool), stopped, HOME, T1 selected, the SEQ family never
opened this power-on. Tracks used: T1 (default synth, as bass), T2 (FM6, chords), T4 (DRUM). All three loops 64 steps
(4 bars at 1/16; 64 is the maximum pattern length).

**Target arrangement** (one column = one 4-bar section, SONG ONCE):

| | A intro | B verse | C chorus | D verse | E outro |
|---|---|---|---|---|---|
| T1 bass | REST | verse 01 | chorus (copy of 01, edited) | verse 01 | REST |
| T2 chords | REST | verse 02 | chorus (copy of 02, edited) | verse 02 | verse 02 |
| T4 drums | verse 03 | verse 03 | chorus (copy of 03, edited) | verse 03 | REST |

### Phase 1: the loop (157 actions, 3 content passes)

| # | Action | Count | Screen / what it says |
|---|---|---|---|
| 1 | SEQ | 1 | SEQ › NOTES (first visit) |
| 2 | SELECT +2 | 2 | PATTERN (NOTES → FEEL → PATTERN) |
| 3 | K1 +48 (LENGTH 16 → 64) | 48 | PATTERN, T1 |
| 4 | ALGORITHM +1 | 1 | T2 |
| 5 | K1 +48 | 48 | |
| 6 | ALGORITHM +2 | 2 | T4 |
| 7 | K1 +48 | 48 | |
| 8 | SELECT −2 | 2 | NOTES (the DRUM grid on T4) |
| 9 | PLAY | 1 | playing |
| 10 | [content: drums] | — | |
| 11 | ALGORITHM −2, [content: chords] | 2 | T2 NOTES |
| 12 | ALGORITHM −1, [content: bass] | 1 | T1 NOTES |
| 13 | PLAY (stop) | 1 | |
| 14 | **wait 2–20 s, hands off** | 0 | the three loops become patterns 01 (T1), 02 (T2), 03 (T4), each on entry A (bank.c:805-841, 858-869; project.c:1952-1999) |

Without the LENGTH change (1-bar loops) phase 1 is 13 actions; KNOB ACCEL ON would cut each 48 to about 12.

### Phase 2: the arrangement (113 actions, 3 content passes)

| # | Action | Count | Screen / what it says |
|---|---|---|---|
| 15 | SELECT +4 | 4 | SEQ › SONG (NOTES → FEEL → PATTERN → AUTOMATION → SONG). KNOB 1 on A |
| **T1** | | | |
| 16 | K1 +1 → B | 1 | ENTRY B |
| 17 | K2 +3 (--, NEW, REST, 01) | 3 | footer OCT+: SET 01 |
| 18 | OCT+ | 1 | T1 B SET 01 |
| 19 | K2 +5 (02, 03, NEW, COPY, COPY+) | 5 | OCT+: COPY 01 TO 04 AT C; C shows 04 framed |
| 20 | OCT+ | 1 | COPIED 01 TO 04 AT C |
| 21 | K1 +2 → D | 2 | |
| 22 | K2 +3 → 01 | 3 | OCT+: SET 01 |
| 23 | OCT+ | 1 | T1 D SET 01 |
| 24 | K1 +1 → E | 1 | |
| 25 | K2 +2 → REST | 2 | OCT+: SET REST |
| 26 | OCT+ | 1 | T1 E SET REST |
| 27 | K1 −4 → A | 4 | |
| 28 | K2 −1 (01 → REST) | 1 | |
| 29 | OCT+ | 1 | T1 is on A: it goes to the REST at once (LOADED T1 A) |
| **T2** | (T1 subtotal 27) | | |
| 30 | ALGORITHM +1 | 1 | T2's row is the band; KNOB 1 still on A |
| 31 | K1 +1, K2 +4 (--, NEW, REST, 01, 02), OCT+ | 6 | T2 B SET 02 |
| 32 | K2 +5 (03, 04, NEW, COPY, COPY+), OCT+ | 6 | COPIED 02 TO 05 AT C |
| 33 | K1 +2, K2 +4 → 02, OCT+ | 7 | T2 D SET 02 |
| 34 | K1 +1, K2 +4 → 02, OCT+ | 6 | T2 E SET 02 |
| 35 | K1 −4, K2 −2 (01, REST), OCT+ | 7 | T2 A: REST |
| **T4** | (T2 subtotal 33) | | |
| 36 | ALGORITHM +2 | 2 | T4 |
| 37 | K1 +1, K2 +5 (--, NEW, REST, 01, 02, 03), OCT+ | 7 | T4 B SET 03 |
| 38 | K2 +5 (04, 05, NEW, COPY, COPY+), OCT+ | 6 | COPIED 03 TO 06 AT C |
| 39 | K1 +2, K2 +5 → 03, OCT+ | 8 | T4 D SET 03 |
| 40 | K1 +1, K2 +2 → REST, OCT+ | 4 | T4 E SET REST |
| 41 | K4 +2 (OFF → ON → ONCE) | 2 | SONG ONCE (T4 subtotal 27) |
| **Make the choruses** | | | |
| 42 | K1 −2 → C, OCT+ (no pick = PLAY) | 3 | LOADED T4 C |
| 43 | SEQ (wraps SONG → NOTES), [content: chorus drums] | 1 | header `C · 06` |
| 44 | SELECT +4 | 4 | back on SONG |
| 45 | ALGORITHM −2, OCT+ | 3 | LOADED T2 C |
| 46 | SEQ, [content: chorus chords], SELECT +4 | 5 | |
| 47 | ALGORITHM −1, OCT+ | 2 | LOADED T1 C |
| 48 | SEQ, [content: chorus bass] | 1 | |
| 49 | PLAY | 1 | SONG ONCE starts every list from A; stops after 20 bars |

**Total: 157 + 113 = 270 actions, 6 content passes, one 2–20 s wait.**

**Screens:** HOME → SEQ › NOTES → PATTERN → NOTES → SONG → (NOTES ↔ SONG ×3). The SONG page is 4 detents from NOTES
and back is 1 SEQ tap: each "edit this section's notes" costs a 5-action round trip plus a launch.

**What the user must remember (the screen doesn't show it):**
- That the loop only becomes a pattern after stopping and waiting; before that SONG shows a dot on A and COPY isn't
  offered (R5).
- That A–E are intro/verse/chorus/verse/outro: tiles show pattern numbers only, no letters, no names.
- Which number is which: 01 = bass verse, 04 = bass chorus, 02 = chord verse, 05 = chord chorus, 03/06 drums.
- That every track must be built separately and kept in step column by column; one forgotten REST shifts that track
  by 4 bars for the rest of the song (R9).
- That B and D share a pattern on purpose (edit one, both change) while C is a copy (R3).
- That to edit the chorus you must first put the track on C (OCT+ with no pick), then leave SONG.
- That the intro/outro RESTs are 4 bars only because the track's current LENGTH happens to be 64 (R10).

**Where errors/dialogs can occur:** COPY/COPY+ missing from KNOB 2 if the loop isn't kept yet; PATTERNS FULL on a busy
pool; OCT+ pressed with KNOB 2 back on the entry's own value launches instead of setting; no dialogs in this task.

**Variant: drums as a 1-bar loop** (realistic for a beat): skip T4's 48 LENGTH detents, but every T4 entry including
the E REST needs REPS 4 to stay aligned (5 entries × 3 K3 detents + K1 moves ≈ +20), and nothing on screen warns when a
track drifts.

---

## (b) A variation of the chorus where only the drums change

**Goal:** the chorus plays twice; the second time the drums play a variation. **Start:** (a)'s result, SONG page,
stopped, T1, KNOB 1 on A.

There is no section to duplicate. Two ways:

### B1, staggered (28 actions + 1 content pass)

Lengthen the bass and chord chorus to 2 passes, give the drums two chorus entries, and push the drums' later entries
one slot right.

| # | Action | Count | Result |
|---|---|---|---|
| 1 | K1 +2 → C, K3 +1 | 3 | T1 C 2x (one tick) |
| 2 | ALGORITHM +1, K3 +1 | 2 | T2 C 2x |
| 3 | ALGORITHM +2 | 2 | T4 |
| 4 | K1 +3 → F, K2 +2 → REST, OCT+ | 6 | T4 F REST |
| 5 | K1 −1 → E, K2 +3 (REST → 01, 02, 03), OCT+ | 5 | T4 E 03 |
| 6 | K1 −1 → D, K2 +3 (03 → 04, 05, 06), OCT+ | 5 | T4 D SET 06 (now shared with C) |
| 7 | K2 +2 (NEW, COPY), OCT+ | 3 | COPIED 06 TO 07: D has its own copy |
| 8 | OCT+ (PLAY), SEQ, [content: drum variation] | 2 | LOADED T4 D; NOTES `D · 07` |

Result (bars still line up, columns don't):

| | A | B | C | D | E | F |
|---|---|---|---|---|---|---|
| T1 | REST | 01 | 04 ×2 | 01 | REST | |
| T2 | REST | 02 | 05 ×2 | 02 | 02 | |
| T4 | 03 | 03 | 06 | **07** | 03 | REST |

### B2, column-aligned (52 actions + 1 content pass)

Insert a column after C on all three tracks (task (e)'s method), with T1 D = 04 and T2 D = 05 (shared choruses) and T4
D = a copy of 06: T1 16, T2 14, T4 22.

**Screens:** SONG, NOTES. **Remember:** in B1, T4's D sits under T1's verse D: the columns no longer mean sections, and
FROM HERE / "which letter is the chorus" now differ per track. In B2, nothing marks the new column as "chorus 2".
There is no "SET 06 as a copy" pick: the copy has to be made in two OCT+ steps (SET, then COPY), or COPY+ from C, which
would land in the first *empty* slot (G), not D (R13). **Errors:** none expected; PATTERNS FULL on a busy pool.

(A content-level alternative avoids the song entirely: give the drum pattern trig conditions (1:2 / 2:2) and the
chorus REPS 2 on every track. That is pattern editing, not arrangement.)

---

## (c) Repeat the verse 4×

**Start:** (a)'s result, SONG, stopped, T1, KNOB 1 on A.

| # | Action | Count |
|---|---|---|
| 1 | K1 +1 → B, K3 +3 (1x → 4x) | 4 |
| 2 | ALGORITHM +1, K3 +3 | 4 |
| 3 | ALGORITHM +2, K3 +3 | 5 |

**13 actions** (27 to do the second verse D too). **Remember:** REPS is per track and per slot; every track of the
section needs the same change, and a track whose verse is a different length needs a different number (R9). The tiles
show three ticks for anything from 4x to 16x (ui_graph.c:2114), so the screen can't confirm "4"; only the REPS card,
for KNOB 1's entry on the selected track, shows it. No undo for REPS. **Errors:** none.

---

## (d) Move a section: swap the chorus and the second verse

**Goal:** intro, verse, verse, chorus, outro. **Start:** (a)'s result, SONG, stopped, T1, KNOB 1 on A.

| Track | Actions | Count |
|---|---|---|
| T1 | K1 +2 → C, K2 −3 (04 → 03, 02, 01), OCT+; K1 +1 → D, K2 +3 (01 → 04), OCT+ | 11 |
| T2 | ALGORITHM +1; K1 −1 → C, K2 −3 (05 → 02), OCT+; K1 +1, K2 +3 (02 → 05), OCT+ | 11 |
| T4 | ALGORITHM +2; K1 −1, K2 −3 (06 → 03), OCT+; K1 +1, K2 +3 (03 → 06), OCT+ | 12 |

**34 actions.** There is no move, swap, cut or paste of an entry or a column: a section moves by re-SETting each
affected slot on each track. Each K2 walk costs one detent per kept pattern between the two numbers, from any project.

**Remember:** REPS and entry sounds stay in their slots (R11): had the chorus been 2x (after (b)), each track also needs
K3 −1 on C and +1 on D (+4 detents per track). Between the two SETs the chorus pattern is named by no entry (safe, but a
CLEAR UNUSED at that moment would erase it). Moving a section further than one slot means rewriting every slot in
between. SET on a slot the track is on switches the track (R20). **Errors:** none; no dialogs, no undo.

---

## (e) Insert a section in the middle

**Goal:** a new 4-bar bridge between the chorus (C) and the second verse (D): A B C [bridge] D E → A B C D E F.
**Start:** (a)'s result, SONG, stopped, T1, KNOB 1 on A. Each track: move E→F and D→E (from the end backwards, so
nothing is overwritten first), then NEW on D and record it.

| Track | Actions | Count |
|---|---|---|
| T1 | K1 +5 → F, K2 +2 → REST, OCT+; K1 −1 → E, K2 +1 (REST → 01), OCT+; K1 −1 → D, K2 +6 (02…06, NEW), OCT+ (T1 D NEW 07); OCT+ (PLAY), SEQ, [content], SELECT +4 | 25 |
| T2 | ALGORITHM +1; K1 +2 → F, K2 +4 → 02, OCT+; (E is 02 already); K1 −2 → D, K2 +6 (03…07, NEW), OCT+ (NEW 08); OCT+, SEQ, [content], SELECT +4 | 23 |
| T4 | ALGORITHM +2; K1 +2 → F, K2 +2 → REST, OCT+; K1 −1 → E, K2 +3 (REST → 03), OCT+; K1 −1 → D, K2 +6 (04…08, NEW), OCT+ (NEW 09); OCT+, SEQ, [content] | 22 |

**70 actions + 3 content passes.** The cost grows with the number of slots after the insertion point (≈ K1 + K2 walk +
OCT+ per slot per track) and with the pool size. Impossible when a track's list already uses all 16 slots.

**Remember:** to work from the end backwards; to carry REPS and sounds by hand (K3, SOUND) for every shifted slot
(R11); the new bridge numbers (07, 08, 09) are not next to anything. **Errors:** PATTERNS FULL (NEW); no dialogs;
nothing is undoable, so a slip (an OCT+ on the wrong slot) is repaired by hand.

---

## (f) Delete a section in the middle

**Goal:** remove the second verse (D): A B C E → A B C D. **Start:** (a)'s result, SONG, stopped, T1, KNOB 1 on A.

**The obvious way (12 actions) is wrong:** K1 +3 → D, SHIFT+EDIT (2), ALGORITHM +1, SHIFT+EDIT, ALGORITHM +2,
SHIFT+EDIT. Each D is emptied (`T1 D CLEARED`), but an empty slot inside a list is a rest, so the song keeps 4 silent
bars where the verse was (R8). The row shows a bare dash, easy to miss.

**The working way (21 actions):** close the gap by moving each later slot left, then empty the last one.

| Track | Actions | Count |
|---|---|---|
| T1 | K1 +3 → D, K2 −1 (01 → REST), OCT+; K1 +1 → E, HOME held + EDIT | 8 |
| T2 | ALGORITHM +1; (D = 02 = E already) HOME held + EDIT on E | 3 |
| T4 | ALGORITHM +2; K1 −1 → D, K2 −3 (03 → 02, 01, REST), OCT+; K1 +1 → E, HOME held + EDIT | 10 |

**Remember:** which slots follow on each track and what they hold; that only the SHIFT+EDIT part is undoable, and its
undo restores *all* lists and scenes as they were before it (R27). If the deleted section had its own patterns (say the
chorus), they stay in the pool, unused, until (j). Using KNOB 2 CLEAR instead needs a stop, asks per slot (`CLEAR ENTRY
D?` + what happens to its pattern) and can't be undone. **Errors:** STOP TO CLEAR (KNOB 2 CLEAR while playing).

---

## (g) See where you are while it plays, and jump to the chorus

**Start:** (a)'s song playing (SONG ONCE), on any page.

**Seeing (0–5 actions):** on every page the header has a 3 px strip filled to the song position, notched at entry
ends, while SONG is ON/ONCE and playing (ui_blocks.c:204-210). For more, open SONG: 1 SEQ tap if SEQ was last left on
SONG, else up to 5. There the header says `BAR 9 OF 20`, each row's current entry is filled in its colour, the next is
outlined, and the footer says where KNOB 1's entry falls (`BARS 9-12`).

What is **not** shown: section names; entry letters on the rows; how far into an entry a track is; the strip follows
only the longest list's track; the header's `1.2` is the selected track's place in its own pattern, not the song's bar;
on the selected row KNOB 1's white tile hides whether that entry is playing (ui_graph.c:2088-2089).

**Jumping (4 actions from SONG):** K1 +2 → C (2), HOME held (1) + PLAY (1): `FROM T1 C`. The transport stops and
restarts at once, every track placed where its list is at C's start (bank.c:2001-2036).

**Quantized alternative (9 actions):** HOME held + ARP (lock PERFORM, 2), A3 (T1 → C, 1), ALGORITHM +1 (1), A3 (1),
ALGORITHM +2 (2), A3 (1), ARP (close, 1): each track switches at its own loop end, i.e. after the current section; the
song goes on from C.

**Remember:** that the chorus is "C"; with a staggered list (B1) the chorus' letter differs per track and FROM HERE
uses the selected track's letter; that FROM HERE doesn't wait for the bar; refused with an external clock (CLOCK
EXTERNAL); misplaced after a chain with REPS > 1 (R23).

---

## (h) Perform the arrangement live instead

**Goal:** play intro → verse → chorus → verse → outro by hand, with scenes. **Start:** (a)'s result, SONG page,
stopped, T1, every track on A.

Scenes can't silence a track by REST (a track on a REST is stored as "leave as is": R31), so silent tracks are stored
**muted** on a pattern entry.

| # | Action | Count | Result |
|---|---|---|---|
| 1 | K4 −2 (ONCE → OFF) | 2 | each track loops its entry |
| 2 | HOME held + ARP | 2 | PERFORM locked; KEYS TRACK, LAUNCH LOOP |
| **Scene 1, intro** | | | |
| 3 | G3 (T1 → B), F#3 (T1 mute) | 2 | stopped: at once |
| 4 | ALGORITHM +1, G3, G#3 | 3 | T2 on B, muted |
| 5 | PRESETS +1 (KEYS SCENE), SAVE held + F3 | 3 | SCENE 1 SAVED (T4 on A) |
| **Scene 2, verse** | | | |
| 6 | PRESETS −1, ALGORITHM +2, G3 | 4 | T4 → B |
| 7 | F#3, G#3 | 2 | T1, T2 unmuted |
| 8 | PRESETS +1, SAVE held + G3 | 3 | SCENE 2 SAVED |
| **Scene 3, chorus** | | | |
| 9 | PRESETS −1, A3, ALGORITHM −2, A3, ALGORITHM −1, A3 | 7 | T4, T2, T1 → C |
| 10 | PRESETS +1, SAVE held + A3 | 3 | SCENE 3 SAVED |
| **Scene 4, outro** | | | |
| 11 | PRESETS −1, F#3, ALGORITHM +1, G3, C#4 | 5 | T1 muted, T2 → B (02), T4 muted |
| 12 | PRESETS +1, SAVE held + B3 | 3 | SCENE 4 SAVED |
| **Playing it** | | | |
| 13 | F3 | 1 | LOADED SCENE 1 |
| 14 | PLAY | 1 | |
| 15 | G3, A3, G3, B3 (one per section, any time during the section before) | 4 | SCENE n AT LOOP END |
| 16 | PLAY | 1 | stop |

**Setup 39, performance 7.** Without scenes, each section change is ≈ 5–7 actions inside one section (ALGORITHM + a
key per track, mutes on the black keys).

**Remember:** which scene number is which section (no names); to press during the right section, counting bars
yourself (scenes have no length or order); that LOOP lands at the end of the current 4-bar pass while BAR would cut the
pattern at the next bar (R21); that KEYS must be SCENE to store (in TRACK, SAVE closes the lock: R34); that the white
keys launch only the selected track's entries (R33). **Dialogs:** storing over a kept scene asks `OVERWRITE SCENE n?`
and can't be undone. Scenes are saved with the project; LAUNCH and KEYS are unit settings (R35).

---

## (i) Duplicate the song into a new project as a starting point

**Start:** (a)'s result, saved as project A, SONG page, stopped.

### Shallow (7 actions + the name): looks like a duplicate, isn't

| # | Action | Count | Screen |
|---|---|---|---|
| 1 | SAVE | 1 | SAVE › USER (first time; else the SAVE page last used) |
| 2 | SELECT +2 | 2 | PROJECT |
| 3 | K1 +1 → slot B | 1 | |
| 4 | K4 +1 → SAVE | 1 | footer OCT+: SAVE |
| 5 | OCT+ | 1 | NAME screen |
| 6 | [type the name, phone-style keys] | n | |
| 7 | OCT+ | 1 | SAVED; the header's slot letter is B |

Project B now names the same patterns 01–06 as A (project.c:1372-1376). **Any note edit in B changes A's song**, and
vice versa. Nothing on screen says so at the moment of saving.

### Independent (114 actions + the name)

Before saving, on SONG, give every entry its own copy, and re-point the entries that shared a pattern at the shared
copy (else each gets a separate copy):

| Track | Actions | Count |
|---|---|---|
| T1 | B: K1 +1, K2 +7 (02…06, NEW, COPY), OCT+ (→ 07); C: K1 +1, K2 +5, OCT+ (→ 08); D: K1 +1, K2 +6 (01 → 07), OCT+ | 24 |
| T2 | ALGORITHM +1; B: K1 −2, K2 +8, OCT+ (→ 09); C: K1 +1, K2 +6, OCT+ (→ 10); D: K1 +1, K2 +7 → 09, OCT+; E: K1 +1, K2 +7 → 09, OCT+ | 38 |
| T4 | ALGORITHM +2; A: K1 −4, K2 +9, OCT+ (→ 11); B: K1 +1, K2 +8 → 11, OCT+; C: K1 +1, K2 +7, OCT+ (→ 12); D: K1 +1, K2 +8 → 11, OCT+ | 45 |
| Save as B | as above | 7 + name |

Each COPY walk lengthens as the pool fills (each new copy is one more detent on every later walk). The pool's 64
numbers are shared by all projects, so duplicating doubles this song's share of them.

**Remember:** that projects hold references, not patterns (R1); which entries shared a pattern; the new numbers.
**Errors/dialogs:** STOP TO SAVE; OVERWRITE PROJECT B? if B is used (then the NAME screen again); PATTERNS FULL.

---

## (j) Find out which patterns are unused, and clean up

**Start:** any page, stopped.

| # | Action | Count | Screen |
|---|---|---|---|
| 1 | SAVE | 1 | the SAVE page last used (USER the first time) |
| 2 | SELECT +1 (from USER) / −1 (from PROJECT) | 1 | SAVE › PATTERNS: 8×8 grid; unused = MID tile with a DIM outline, used = TEXT |
| 3 | K4 +2 (CLEAR → EMPTY → UNUSED) | 2 | the unused tiles light up; footer OCT+: CLEAR 3 UNUSED |
| 4 | OCT+ | 1 | dialog CLEAR 3 UNUSED? / patterns no entry uses |
| 5 | OCT+ | 1 | CLEARED 3 PATTERNS |

**6 actions.** To inspect one first: K1 to its number (one detent per number, 01–64) shows LENGTH and USED (a count).
There is no way to hear a pattern from this page, see what it is, or see which project or entry uses it.

**Remember:** "unused" means no entry in the current lists or in the 4 saved slots names it and no track sits on it
(bank.c:1648-1657); music from a session that was never saved before a NEW or LOAD counts as unused and goes (R29); the
clear can't be undone. Passing EMPTY on the way to UNUSED: an OCT+ there would ask to empty the picked pattern.
**Errors:** STOP TO CLEAR, NOTHING UNUSED.
