# Half bars: an entry that plays part of a pass

Question: what does it take for a list entry to play for a length that isn't a whole number of its pattern's passes?
Examples: 6 bars over a 4-bar drum loop (1½ passes), a 2-bar pickup from a 4-bar part, a section of 4½ bars.
Background: [feasibility.md](feasibility.md), [song-model.md](../01-inventory/song-model.md). Citations are `file:line`
in `firmware/src` unless another path is given. Branch `ux/research`. Nothing was built or run. **Guess** marks anything
not read directly from the code.

---

## 1. How it works today (facts)

**The entry.** Two bytes in RAM: `lists.ent[k][e][0]` = pattern id + 1, `PAT_REST` (65) or 0; `[1]` = the REPS byte
(ui.c:1488). The REPS byte holds 0..15 for 1x..16x, or 16 for CHAIN (`REPS_CHAIN`, core.h:472; `ent_reps`, ui.c:1502).
Values 17..255 are unused. The entry's sound is two more bytes (`lists.snd`).

**In the project.** SKF4 stores 4 bytes per entry from offset 10: pattern, REPS byte, sound, sound
(`proj_pack4`, project.c:1003-1041; `proj_unpack4`, project.c:1043-1098). `proj_ent_ok` refuses a record whose pattern
byte is above 65 or whose REPS byte is above 15 and not 16 (project.c:979-990). That is how 2.0 made older firmware
refuse REST and CHAIN. The reader stops after the tracks' parameters. About 234 hashed bytes after them are unused
(feasibility §4).

**LEN and DIV belong to the pattern**, not the entry. They are in the pool record (`BK_TIME`, bank.c:50) and come in
with the pattern at the swap (launch.c:157-161). LEN is 1..64 (params.c:129). DIV is one of ten (params.c:7),
48..768 48ths of a quarter (`DIV_48`, voice.c:55).

**When an entry ends.** `song_poll` (bank.c:1277) stages the next entry as soon as the current one has come in. It
passes the current entry's REPS as `reps` (bank.c:1342, 1351). `stage_entry` stores it in `launch_q[k].reps`
(bank.c:1204). In the audio ISR, at each step end, `launch_step` (launch.c:188) calls `launch_due` (launch.c:94):
- passes made since the swap: `take_pass[k] - take_p0[k]` must be ≥ `reps`;
- then `launch_here` (launch.c:85): in LOOP mode, the step just ended must be the pass's last (`seq_pass_last`,
  seq.c:351-354: FWD `seq_idx + 1 == len`, else `seq_cnt >= len`).

So an entry always ends on a pass end. The song's next is always LOOP (bank.c:1351).

**What the ISR can already do.** In BAR, BEAT and NOW modes `launch_here` lands at an absolute count `q->at` of 1/16
steps since PLAY (`launch_steps`, seq.c:541), with a half-step tolerance (launch.c:89-91). Only `launch_at` rounds `at` to
a bar or beat (bank.c:1060-1063). Nothing in the ISR checks that `at` is on a bar.

**A REST's length.** `stage_entry` gives a REST (or an in-list empty entry) silent steps and the track's *current*
LEN, DIV, SWING, GATE, DIR (bank.c:1176-1185). It lasts REPS × that LEN. `ent_len48` instead counts the pattern before
it (bank.c:485-499), so the bar display and playback can disagree (song-notes D5, D6).

**Flash and the ISR.** Patterns are read from flash only in the main loop (`stage_entry` → `pat_decode`,
bank.c:1186). The ISR only swaps RAM copies (`launch_swap`, launch.c:127). Every option below keeps it that way: the cut
length lives in `lists` (RAM) and in `launch_q` (RAM). No option reads flash in the ISR.

---

## 2. What happens when a pass is cut short

This is the same for every option, because a cut lands through the existing swap (launch.c:127-182).

| Thing | At a cut | Source |
|---|---|---|
| Notes sounding, held, tied | In LOOP mode going forward, a note held or tied on the last step goes on into the next entry's first step, as at a pass end (`launch_carry`, launch.c:115-119; `launch_next`, launch.c:121-125). In BAR/NOW mode (option a1) every note ends at the cut (`seq_release`, launch.c:131-134) | launch.c |
| A tie inside the pattern that crosses the cut | Ends at the cut. The rest of the tie belongs to steps that never play | launch.c:131-134 |
| Ratchets, NUDGE parts still to come | Dropped (`rat_left = 0`, `nud = 0`) | launch.c:165-167 |
| Negative NUDGE (early) on the step after the cut | Not played early while a launch is due here (`launch_ahead`, launch.c:105-112; seq.c:1749). For a BAR-mode cut, `launch_ahead` is true for every step while it is staged, so **every early NUDGE of the entry plays on the grid** | launch.c:111 |
| Automation and locks | Events on steps after the cut never play. At the swap the sound's own values come back (`motion_restore`), then the next pattern's automation comes in | launch.c:136-156 |
| Trig conditions (1:2, 3:4 …) | Count `take_pass`, passes since PLAY, per track (seq.c:404, 1813). The cut pass counts as one pass. The next entry starts the next pass number. So a step with 2:2 in the second half of a cut second pass is never heard. FILL is not pass-based | seq.c:396-407 |
| TAKES, REC | Use the same pass count. A cut pass is a short pass. **Guess:** no extra work | take.c:20-24 |

---

## 3. Options

### (a) A per-entry cut

The entry plays its pattern looped and moves on at a set point, not at a pass end. Two ways to say where.

**(a1) Absolute length, in 1/16 steps or half bars, landed by the main loop.**
- **Data.** A length per entry: 1 byte of half bars (up to 127½ bars) or 2 bytes of 1/16 steps. RAM: `lists` grows by
  96 or 192 B (473 → 569 or 665 B, still under the 832-B undo copy: ui.c:1495).
- **Playback.** No ISR change. `song_poll` stages the next with mode BAR and `at` = entry start + length, `reps` 0. The
  main loop must know the entry's start in `launch_steps`. After a cut it is the last `at`. After a LOOP swap it is not
  known exactly: the main loop sees `done` up to a frame later. Either the ISR stores `launch_steps` at the swap (one
  store in `launch_step`, launch.c:198) or the start is summed from the list (breaks after a user launch or a resumed
  PLAY). Costs:
  - The swap only lands on a step end (seq.c:1804). A cut that is not a whole number of the track's steps lands late
    (a 1/1 or 2BAR track cannot cut at a half bar). Triplet tracks land within half a step (launch.c:91).
  - BAR mode ends every note at the cut (no tie carry) and turns off early NUDGE for the whole entry (§2).
  - An SPP jump while playing moves `launch_steps` (seq.c:1444) and so moves the cut. **Guess:** the main loop would have
    to re-stage after a jump.
- **SEQ › SONG page.** A new value per entry. KNOB 3 is taken by REPS. **Guess:** SHIFT + KNOB 3, shown on the REPS
  card as `6 BARS` or `1½`.
- **Web editor.** A new LIST2 capability bit and op (editor_song.c:16-28), one or two bytes more per entry in the reply,
  and the same in editor.html's parser (editor.html:946-961), its mock device (editor.html:3035-3062) and the Song tab.
  Sysex bytes are 7-bit, so 2 bytes of 1/16 must be sent as 3 or as two 7-bit halves.
- **Old projects.** No length stored = whole passes, as today.
- **Effort.** Medium. **Guess:** 3–5 days, most of it the start-time bookkeeping and its tests.

**(a2) "The last pass ends after step K", in the track's own steps.**
- **Data.** One byte per entry, 0 = whole pass, 1..64 = the last pass ends after its step K. Length =
  (REPS − 1) × LEN + K steps. 6 bars over a 64-step drum loop = REPS 2, K 32. A 2-bar pickup from it = REPS 1, K 32.
  4½ bars over a 1-bar loop = REPS 5, K 8. Any length in the track's steps up to 16 passes.
- **Playback.** A small ISR change. `launch_t` gets a `cut` byte (launch.c:24-38). In `launch_due` and `launch_ahead`,
  on the last pass, the LOOP test becomes "`seq_cnt >= cut`, or the pass's last step" instead of only the pass's last
  step. The "or" matters: if the user shortens LEN below K while it plays, the entry still ends. It counts the
  track's own steps, so:
  - it always lands on a step end, for every DIV, triplets and swing included;
  - it is not touched by an SPP jump or a resumed PLAY;
  - it stays LOOP mode, so ties carry and early NUDGE keeps working, as at a pass end (§2).
  - `seq_cnt` counts the pass's steps in every DIR (seq.c:1815), so PING and RAND work too. For PING, step K is the Kth
    step played, not pattern step K.
  - ISR cost: a byte load and two compares in `launch_due` (inlined into `launch_step`) and in `launch_ahead`.
    `launch_step` is pinned at 28 in tests/target_budget.txt:69. Re-pinning needs the target toolchain (feasibility
    §8). No flash read.
  - Main loop: `stage_entry` takes the cut (bank.c:1169), `song_poll` passes the entry's (bank.c:1342-1351). A chain:
    the cut applies to the chain's last part on its last repeat (bank.c:1336-1341). **Guess:** a cut inside an earlier
    part is not offered.
  - `ent_len48`, `ent_at48`, `song_at` and `song_from` (bank.c:485-529, 2001-2036) must use the new length.
  - SONG OFF loops the entry whole, as it ignores REPS today (bank.c:1313-1322).
- **SEQ › SONG page.** As (a1): one more value next to REPS, e.g. `2x` with `END 32`, or `1½` when K = LEN/2.
- **Web editor.** As (a1), one byte (≤ 64 fits a 7-bit sysex byte).
- **Old projects.** No cut stored = 0 = today.
- **Effort.** Small to medium. **Guess:** 2–4 days with tests (bank_test, project_test, web/emu/song_check.c), plus one
  toolchain run for the ISR budget.

**Where the byte goes in SKF4 (a1 and a2).** The REPS byte has no room: it already uses 5 bits, and 3 spare bits are too
few. Two ways:
1. **An optional block after the tracks**, with a marker byte, like the PX and DX-kit blocks (project.c:186, 220,
   1135). 1 + 96 B, inside the 234 spare bytes. 2.x readers stop after the tracks (project.c:1084-1098), so **older
   firmware loads the project and plays whole passes**: the song loads but drifts. It sits after the variable-length
   parameters, so it does not eat into the parameter room at a fixed offset.
2. **A new layout byte value** (`PROJ_LAYOUT4`, project.c:1047). Older firmware refuses the whole record.

`project_t` (the unpacked project) gains the array too, +96 B in `proj_scratch` (.bss). **Guess:** fits.

### (b) REPS in halves

- **Data.** Use spare REPS byte values for ½, 1½ … 15½. No new bytes. Older firmware refuses the project
  (project.c:988), as with REST and CHAIN in 2.0.
- **Playback.** As (a2) with K = LEN/2. Odd LEN needs a rule. **Guess:** round down.
- **What it can't say.** Only half passes. 4½ bars over a 2-bar loop is 2¼ passes: not possible. 3 bars over a 4-bar loop
  (¾): not possible. A half pass is half the *pattern*, not half a bar: a 3-bar pattern's half is 1½ bars.
- **SEQ › SONG page.** KNOB 3 walks 32 values instead of 16. The ticks under a tile need a half mark.
- **Web editor.** REPS 1..16 becomes 1..32 halves; the LIST op 5 range (editor_song.c:48) and the parser change.
- **Effort.** Small. **Guess:** 1–2 days. It is (a2) with less reach and a cheaper format.

### (c) A REST with its own length

> **Done (2026-12-04), differently from below:** no optional block. The entry byte's unused values above REST hold
> the length in sixteenths (research/07-firmware/README.md, "Rests of their own length"). Older firmware refuses such
> a project, as it refused REST itself.

- **Data.** A REST that counts fixed bars instead of the track's current LEN: `stage_entry` gives it LEN 16, DIV 1/16
  (one bar a pass) instead of the track's (bank.c:1180-1181). REPS = bars. With the (a2) byte, K = 1/16 steps of the last
  bar, so any length. Old RESTs (no cut byte) keep today's rule.
- **Playback.** No ISR change beyond (a2). It also fixes the REST length the bar display gets wrong (bank.c:485-499).
- **What it can't do.** A REST is silence. It gives pickups (a track starting 2 bars in) and endings. It does **not** give
  1½ passes of a drum loop: the drums would stop for 2 bars.
- **Old projects.** Unchanged unless the new length is set.
- **Effort.** Small on top of (a2). **Guess:** under a day.

### (d) Workarounds with no format change

**(d1) A shortened copy.** COPY the 4-bar drum pattern, set the copy's LEN to 32 (2 bars). The 6-bar section is
[drums REPS 1][copy REPS 1]. Costs:
- +1 pool pattern (of 64, shared by every project: bank.c:1-6) for each distinct remainder (2 bars, 1 bar, half a bar …).
- +1 entry (of 16) per track per uneven section. With 2 entries per section, a track holds 8 sections, not 16.
- Edits don't follow: a change to the drums has to be made twice. The copy is an 888-B record (bank.c:48).
- Works today on every firmware. The section view could make these copies by itself, but would then own hidden patterns.

**(d2) LEN per entry.** Not possible today: LEN is in the pattern (bank.c:50). As a format change it is an entry-level
LEN override. It shortens *every* pass, so 1½ passes still needs two entries ([drums REPS 1][drums LEN 32 REPS 1]):
+1 entry, +0 patterns. Problems:
- Two entries on the same pattern take the `same` path, which does not swap LEN in (launch.c:31, 137). That needs an
  ISR change.
- Keeping writes the track's LEN back into the pattern (`bank_poll_trk`, bank.c:1078), so an override would overwrite the
  pattern's LEN unless keeping is taught about it.
- **Guess:** more work than (a2) for less.

**(d3) Choose another section length.** 12 bars instead of 6 (the common multiple). Free, but changes the music.

---

## 4. Summary

| | Data | ISR | Lengths it can say | Old firmware with a new project | Effort (**Guess**) |
|---|---|---|---|---|---|
| a1 absolute cut | 1–2 B/entry, new block | none, but start-time bookkeeping | multiples of 1/16 or ½ bar, if the track's step divides it | loads, drifts | 3–5 days |
| **a2 last pass ends at K** | 1 B/entry, new block | +a few instructions, launch_step re-pinned | any whole number of the track's steps, ≤ 16 passes | loads, drifts | 2–4 days |
| b REPS in halves | spare REPS values | as a2 | half passes only | refuses | 1–2 days |
| c REST with length | a2's byte | none beyond a2 | any, silence only | loads, old REST rule | + < 1 day |
| d1 shortened copy | none | none | any whole step count | works | none; +1 pattern, +1 entry each |
| d2 LEN per entry | 1 B/entry | `same` path | still 2 entries | — | more than a2 |

---

## 5. Recommendation

**Recommendation: (a2), with (c) on top.** Store one byte per entry, "the last pass ends after step K", in an optional
SKF4 block after the tracks. Make a REST with that byte count fixed 1/16 bars.

Why:
- It says every length the section view needs (1½ passes, a 2-bar pickup, 4½ bars) in the track's own steps, so it
  always lands on a step end and stays in step with the other tracks. The view turns a section length into REPS and K.
- The ISR change is small and stays in RAM. It is in LOOP mode, so ties carry and early NUDGE work as at any pass end.
- No new patterns, no extra entries, and edits to a loop are heard in every section.
- Old projects load unchanged (no block = whole passes). The pool records don't change.
- (b) is a subset of it. (a1) needs start times the main loop doesn't reliably have. (d1) costs patterns and entries
  and splits edits.

Open points for the owner:
- **New project on old firmware:** load and drift (block), or refuse (new layout byte)? Block is the cheaper and
  friendlier default.
- **The section view must check each track's DIV:** a section of 4½ bars cannot be made on a 2BAR track. It should refuse or
  round, not land late.
- **A cut inside a chain's earlier part** is not covered. **Guess:** rarely needed, since a chain is one long part.
