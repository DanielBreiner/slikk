# What the firmware can carry: feasibility facts for a time-based song

What Skiff's firmware can and can't support for a DAW-style arrangement: per-track clips on a shared bar grid, named
sections, patterns that repeat to fill a clip, long parts, and capture of a PERFORM session. **This is facts only, with no
design.** Background: [song-model.md](../01-inventory/song-model.md), [song-notes.md](../01-inventory/song-notes.md).
Citations are `file:line` in `firmware/src` unless another path is given. Branch `ux/research`. Nothing was built or run.
The repo has no `build/` output, so RAM figures come from the linker script, the build checks and the docs, not from a
link map. **Guess** marks anything not read directly from the code.

Reference song (the owner's FL Studio file): two 16-bar sections A and B. Bass, melody and harmony are each one 16-bar
pattern per section. Drums are one 4-bar pattern played 4×.

---

## 1. Length

### One pattern
- **64 steps.** `NSTEP 64` (core.h:46). Each track holds `step_t step[NSTEP]` (core.h:508), and LENGTH runs 1..NSTEP
  (params.c:129).
- **DIV** is per pattern (it is stored in the record: bank.c:10, `BK_TIME` bank.c:45). The choices are
  `1/4 1/8 1/16 1/32 8T 16T 1/2 1/1 2BAR 4BAR` (params.c:7). In 48ths of a quarter they are
  `48 24 12 6 16 8 96 192 384 768` (voice.c:55).

| DIV | 64 steps = | DIV | 64 steps = |
|---|---|---|---|
| 1/32 | 2 bars | 1/4 | 16 bars |
| 1/16T | 2⅔ bars | 1/2 | 32 bars |
| **1/16** | **4 bars** | 1/1 | 64 bars |
| 1/8T | 5⅓ bars | 2BAR | 128 bars |
| **1/8** | **8 bars** | 4BAR | 256 bars |

The long DIVs only give long steps. A 16-bar part at 1/4 has quarter-note resolution and nothing finer.

### As a chain
- A chain is a run of consecutive entries in one track's list. Each entry except the last is set to CHAIN (`REPS_CHAIN`,
  core.h:471). The chain plays and edits as one pattern (`ent_link`/`ent_block`, bank.c:532-549). Each part keeps its own
  LEN and DIV. The last part's REPS repeat the whole chain (bank.c:1336-1341).
- A list has 16 entries (`NENT`, core.h:467). The longest chain is therefore 16 × 64 = 1,024 steps: **64 bars at 1/16,
  128 bars at 1/8**. REPS of up to 16× can repeat it on top of that.
- A note can tie across a part boundary. A tie can run up to 128 steps, through the whole next part (`CT_N`,
  bank.c:613-614).

### A 16-bar melody at 1/16 today
16 bars at 1/16 is 256 steps. That means **four pool patterns of 64 steps**, on four consecutive entries of the track's
list, chained (CHAIN, CHAIN, CHAIN, then REPS 1). At 1/8 (no sixteenths in the melody) it takes 2 patterns. At 1/4 it
fits in one pattern, quarter notes only.

For the reference song:
- Melody, bass and harmony at 1/16 each need 4 patterns per section × 2 sections = 8 entries of their 16, and 24
  patterns between them.
- Drums need 1 pattern with REPS 4 per section, so 2 patterns.
- In total, **26 of the 64 pool numbers**. The pool is shared by every project on the unit (bank.c:1-6), so one such
  song uses about 40 % of it.
- The whole unit holds 64 × 64 = 4,096 steps of pattern material, which is **256 track-bars at 1/16**.

### What limits a pattern to 64 steps

| Where | What is tied to 64 |
|---|---|
| RAM, the playing copy | `step_t step[NSTEP]` per track (core.h:508). A step is 13 bytes (core.h:396), so 832 B per track |
| RAM, the staged copy | `launch_q[k].step[NSTEP]`, plus timing and a 260-B motion store, about 1,120 B per track (launch.c:24-39) |
| RAM, undo | `undo_t.step[NSTEP]`, 6 copies (ui.c:1422, 1433-1435) |
| RAM, stack | Many UI functions keep `step_t w[NSTEP]` (832 B) on the main loop's stack (ui_input.c:777, 880, 951, 1117 …; ui_tools.c:117 has two). The stack is 11.75 KiB, and the deepest use measured is 4.1 KiB (app.ld:13-14) |
| Pool record | `BK_REC` 888 B = 8 header + 64×9 steps + 48 NUDGE + 64×4 motion (bank.c:7-16, 35-42). A static assert pins it at 888 and requires 4 records per 4 KiB sector (bank.c:42) |
| Automation | A motion event's `place` is `track << 6 | step`: 6 bits of step, 9 bits in all (core.h:450-460). The pool record stores the step in 6 bits of `m[0]` (bank.c:246-247). The lock mask is a `uint64_t` over steps (motion.c:80). Automation records for all 6 tracks together: 64 (`MOTION_MAX`) |
| Code | `NSTEP` appears in about 150 places (ui_input.c 25, project.c 20, bank.c 19, ui_graph.c 15, …) |

### Cost of 128 or 256 steps (arithmetic from the layouts above)

| | 64 (today) | 128 | 256 |
|---|---|---|---|
| Pool record (`8 + 9n + 0.75n + 256`) | 888 B | 1,512 B | 2,760 B |
| Records per 4 KiB sector (3,840 B payload: storage/bank layout, bank.c:20-27) | 4 | 2 | 1 |
| 64 patterns need | 16 sectors + 4 spare = 20 (today) | 32 + spare ≈ 36 sectors | 64 + spare ≈ 68 sectors |
| Patterns in today's 20 sectors | 64 | **32** | **16** |
| Extra RAM: 6 playing + 6 staged + 6 undo copies of the steps | – | +15 KB (3 × 6 × 832) | +45 KB |
| Extra RAM: 6 `pend_rec` waiting copies + `bk_rec` + `bk_buf` | – | about +4.4 KB + rework of the chunk layout | about +12 KB |
| Each `step_t w[NSTEP]` on the stack | 832 B | 1,664 B | 3,328 B |

The FM-1 flash has no free sectors (see §4), so a longer `NSTEP` means fewer patterns, not more room. The `.ramx` region
that holds the undo ring is described as tight: undo went from 8 to 6 levels in 2.5 to free RAM (ui.c:1433;
DESIGN.md:379).

---

## 2. Switching

**Path** (launch.c:1-20 is the overview):
1. **Stage (main loop).** `bank_switch` (bank.c:1237) or `song_poll` (bank.c:1277) calls `stage_entry` (bank.c:1169).
   That reads the pattern with `pat_decode` → `pat_read` (bank.c:429, 320). The read takes the **waiting RAM copy**
   (`pend_rec`, up to `PEND_N` = 6, bank.c:63-67) if there is one. Otherwise it reads the 888-B record **from SPI flash**
   (`bk_read` at the chunk's sector + 256 + index × 888, bank.c:320-330, the read at 326; "SPI, short IRQ-off windows:
   playing goes on", bank.c:28-29). The result is decoded into `launch_q[k]`, and then `armed = 1` is set (bank.c:1211).
2. **Swap (audio ISR).** `seq_tick` calls `launch_step` **only when the track's step has just ended** (seq.c:1804;
   launch.c:188). If `launch_due` holds, `launch_swap` exchanges the step array, LEN DIV SWING GATE DIR and the track's
   automation with `launch_q` (launch.c:127-176). LOOP, BAR and BEAT then restart the pattern at its first step;
   NOW keeps the playhead index (launch.c:197-201).
3. **Keep (main loop).** `bank_poll_trk` (bank.c:1078) sees `done`, keeps the pattern that went out (only if it changed,
   using the hash `trk_sig`), and moves `lists.cur`. If the outgoing pattern changed and no waiting slot is free while
   playing, the track gets `done = 2` and **nothing more can be staged for it until stop** ("PATTERNS FULL / STOP TO SAVE",
   bank.c:1108-1118; `stage_entry` refuses while `q->done`, bank.c:1174).

**When the swap can land** (`launch_here`, launch.c:85-92; `launch_at`, bank.c:1060-1063):

| Mode | Lands at |
|---|---|
| LOOP | the track's own pass end (`seq_pass_last`), after `reps` passes for a song's next (`launch_due`, launch.c:94-103) |
| BAR | the first step end at or past `at` = the next multiple of 16 in `launch_steps` |
| BEAT | the same with multiples of 4 |
| NOW | the next step end |

- `launch_steps` counts 1/16 steps since PLAY (seq.c:541, 1303; `launch_clock`, launch.c:207-219). **A bar is always 16
  sixteenths** (launch.c:7-8; bank.c:1062). There are no time signatures.
- Tracks whose steps are not whole 1/16s get a half-step tolerance (launch.c:91).
- If `at` has already passed when it is checked, the swap lands at the next step end (`launch_steps >= at`, launch.c:89).
- User launches and scenes follow the LAUNCH setting. **The song's own next is always LOOP** (bank.c:1327-1352).

**Latency**
- The song stages the next entry as soon as the current one has come in, so about one pass ahead (song_poll runs each
  frame: ui_input.c:2194-2195).
- A user launch is staged in the frame of the key press and then waits for its musical point.
- **Guess:** a frame is about 15 ms (UNDO_WIN is 180 frames ≈ 2.7 s, ui.c:1434).
- Only **one staged pattern per track** exists (`launch_q[NTRK]`, launch.c:39). The next can be staged only after the
  main loop has handled the previous swap, so two switches on one track need at least a frame between them.

**A switch at an arbitrary bar, independent of the outgoing pattern's length**
- **Partly there today.** `launch_here` already lands a staged pattern at an absolute 1/16 count `q->at`, whatever the
  outgoing pattern's length (launch.c:89-91). Only `launch_at` limits `at` to "the next bar or beat" (bank.c:1060-1063).
  A BAR swap restarts the incoming pattern at step 1 (launch.c:197-201).
- What is missing is code: a stager that computes `at` = bar × 16 from an arrangement, instead of the LOOP/REPS logic of
  `song_poll`.
- Limits that stay:
  - The granularity is the track's step, because the swap is only checked at step ends (seq.c:1804). A 1/16 track can
    switch on any 1/16. A 2BAR track only every 2 bars.
  - There is no mode that starts the incoming pattern at step k (needed for a clip that starts partway into its
    pattern). That is code work.
  - The `done = 2` block above.
  - The incoming pattern's automation must fit the shared 64 records, or it comes in without it (bank.c:1187-1191).
- **Guess:** moderate code work in bank.c (a new stager plus `launch_at`). The ISR path (`launch_step` and `launch_swap`,
  costs pinned in tests/target_budget.txt) need not change.

---

## 3. Song position

| What | Where | What it gives |
|---|---|---|
| `ent_len48`, `ent_at48` | bank.c:485-507 | entry start and length in 48ths of a quarter (192 per bar), computed from LEN × DIV × REPS. Known errors: a chain with REPS > 1 multiplies only its last part (bank.c:500-506 vs 1336-1341). A REST is counted with the pattern before it, but plays with the track's current LEN (song-notes D5, D6) |
| `song_at` | bank.c:509-529 | the position of the **longest list's track only**: entries before + passes × LEN + steps. Used for the header strip and `BAR n OF N` |
| `song_from` (SHIFT+PLAY) | bank.c:2001-2036 | for one start time, finds each track's entry and offset, calls `ent_go` for each (stopped, a flash read), and sets `sl_at[]` and `sl_pos`. Stops and restarts at once. **Refused with an external clock** (bank.c:2009-2012) |
| `seq_locate_at(at[], pos)` | seq.c:1415-1446 | puts each track `at[k]` 48ths into its *current* pattern: walks its steps silently, sets its passes, puts a step partway. Also sets the click, the beat and `launch_steps = pos`, so BAR and BEAT launches line up afterwards. Swing: a swung step lands a few ms off until the next (seq.c:1411) |
| SPP | midi_clock.c:44-51, 27-36; seq.c:2152-2154 | 14-bit 16ths (≤ 1,024 bars). Stopped: kept until Continue. Playing: `seq_locate(pos)` **at once, in the audio ISR**. "SONG lists stay on their entries" (seq.c:1411): SPP moves each track within the pattern it is on and does **not** follow the song |

**Starting from any bar of a time-based arrangement**
- The pieces exist. Per track, find the clip at bar N, put the track on its pattern (`ent_go` / `pat_load`, a flash read,
  stopped), then compute the offset into the clip modulo the pattern length. `seq_locate_at` already takes a per-track
  offset and a global 1/16 position. That is code work, much like `song_from`.
- **With an external clock:** SPP arrives in the ISR, which cannot read patterns from flash. Following the song from an
  SPP would need the main loop to load the patterns between SPP and Continue.
- **Guess:** possible when a DAW sends SPP while stopped, a little before Continue. Not guaranteed for an SPP while
  playing (a DAW loop jump).

**Keeping tracks aligned**
- All tracks and the launch clock divide one quarter note, a whole number of 24-sample units, so they don't drift apart
  (core.h:610-616, #107).
- Misalignment today comes only from the song model: each track moves on at its own pass end (bank.c:1268-1275), plus
  the `ent_at48` errors above.
- Switching at absolute bars (§2) aligns tracks on the 1/16 grid by construction.

---

## 4. Memory

### RAM regions (app.ld:18-24; checks in tools/build.py:323-332)

| Region | Size | Holds | Known use |
|---|---|---|---|
| RAM (.data/.bss) | 92 KiB | globals | build fails above 92 KiB. Last published: 74.7 KB of 96 KB at phase 6 (DESIGN.md:363) and 83,668 of 98,304 B on the SMK at 2.0 (SMK37.md:104). Both predate 2.5's moves |
| POOL (.pool) | 0x58000 = 352 KiB | big zeroed buffers (FX lines, canvases, bank, lists) | **the build fails if less than 8 KiB of it is spare** (build.py:331-332). Last published: 339.8 of 348 KB (DESIGN.md:363) |
| RAMTEXT (+ .ramx) | 0x7F00 = 32,512 B | RAM code, then the undo ring and the take log | "(.bss and the RAM code's room are tight)" (take.c:31-32). Undo was cut to 6 levels for room (ui.c:1433) |
| NOINIT | 0x3D20 = 15,648 B | the 4 project slots' cache, crash record, panel, … | `proj_slot[4]` = 4 × 2,560 = 10,240 B (project.c:284, 233) |

**The exact free bytes today are unknown without a build.** `./build.sh` prints them: "RAM .data+.bss … pool … RAM code
+ .ramx …" (build.py:327-328). **Guess:** a few KiB of pool beyond the 8 KiB reserve. .bss and .ramx have little room
(the code comments call both tight: take.c:31-32, ui_tools.c:506).

### What the song machinery uses now (computed from the declarations)

| Item | Bytes | Where |
|---|---|---|
| `lists`: entries 192 + entry sounds 192 + cur 6 + song 1 + scenes 82 | **473** | .pool, ui.c:1487-1493 |
| `trk_pid`, `trk_sig`, `q_sig`, `q_lsig`, `chain_rep`, `chain_go`, `pend_id` | about 100 | .pool, bank.c:66-72, 607-608; ui.c:1494 |
| `pend_rec` (6 waiting patterns) | 5,328 | .pool, bank.c:67 |
| `bk_buf` (one chunk) + `bk_rec` | 3,552 + 888 | .pool, bank.c:60-61 |
| `bk` (sectors, LEN and DIV of 64 patterns) | about 156 | .bss, bank.c:51-58 |
| `launch_q` (6 staged patterns) + `launch_in` | about 6,720 + 256 | .pool, launch.c:24-40 |
| `esnd` (6 entry sounds) | about 2,750 | .bss, launch.c:51-57 |
| **Undo ring**: 6 × about 1,652 B | about 9.9 KB | .ramx, ui.c:1412-1435; one level ≈ 1,652 B from "8 → 6 levels (3,304 B)" (DESIGN.md:379) |
| Take log `take_ev` 256 × 8 + `take_kv` 64 × 8 | 2,560 | .ramx, take.c:9-17 |
| Free-take ring `free_ev` 512 × 4 | 2,048 | .pool, take.c:33-34 |
| Project scratch `proj_scratch` (about 3.2 KB) + `proj_wire` (3,840) | about 7 KB | .bss, project.c:1262-1271 |

### What a time-based arrangement would need (estimates)

| Structure | Assumed layout | Bytes |
|---|---|---|
| Clips, 6 tracks × 64 | {start bar u16, length bars u16, pattern u8, flags u8} = 6 B | 2,304 |
| Same, packed | 32 bits: start 10 b, length 10 b, pattern 7 b, flags 5 b (guess at the bit split) | 1,536 |
| Same, 6 × 32 clips, packed | | 768 |
| Sections, 16–32 named | {start u16, length u16, name 8–12 chars} = 12–16 B | 192–512 |
| Section list instead (rows: a pattern per track, length, repeats) | 6 + 1–2 + 1 + name 8–12 = 16–21 B; 32 rows | 512–672 |
| 64 pattern names, 12 chars | | 768 |
| A capture log, 256 events × 4–6 B | | 1–1.5 KB |

Clips with 32 sections come to about **1.8–2.8 KB**. In RAM that is .pool, against a few KiB of guessed spare (see
above). Replacing `lists` would free 473 B.

### Project record and flash

- **SKF4** is 2,560 B (project.c:202-209). By `proj_pack4` (project.c:1003-1041) the used bytes are:

  | Part | Bytes |
  |---|---|
  | Header | 10 |
  | Lists (6 × 16 × 4) | 384 |
  | Current entries | 6 |
  | Scenes | 82 |
  | sel + SONG | 2 |
  | DRUM-X kit | 89 |
  | FM6 patches | 768 |
  | Globals (1 + 2 × 28 GSIDs) | 57 |
  | Tracks: 6 × (3 + 1 + 148 SIDs) | 912 |

  That makes 2,310 B, then the name at 2,544 and the hash at 2,556.
- **About 234 B are unused**, covered by the hash, and **ignored by the 2.x reader** (`proj_unpack4` stops after the
  tracks, project.c:1043-1084).
  - P_COUNT = 148 and G_COUNT = 28 are counted from the enums (core.h:96-147, 150-167). The SID comments agree (core.h:179-187).
  - The header comment's "room for about 50 more parameters a track" (project.c:202) is the same gap.
- **A storage object holds at most 3,840 B** of payload (4 KiB sector − 256: storage.c:16-18). A project or autosave
  record can therefore grow by **1,280 B** to 3,840 without touching the flash map. Together with the 234 spare bytes,
  that is **about 1,514 B** for a song structure per project. Dropping the old lists and scenes would add about 470 B.
- **Fits:** the section-list layout (≤ 672 B) and 6 × 32 packed clips with sections (about 1.2–1.3 KB).
  **Borderline:** 6 × 64 packed clips with 32 sections (about 1.9–2.0 KB), only if the old lists and scenes go.
  **Doesn't fit:** 6 × 64 clips at 6 B.
- **Cost of a bigger record:** every slot's `.noinit` cache grows 4×. At 3,840 B, `proj_slot` becomes 15,360 of
  NOINIT's 15,648 B. **Guess:** about 288 B is too little for the other .noinit objects (crash record, panel, settings,
  bootguard, dbg, clk320, cast_boot: project.c:284, hal/fm1_irq.h:43-50, panel.c:35-41, audio.c:16-19, …), so the
  cache would have to shrink or go.

**FM-1 flash map** (storage.c:20-29, 80-91; hal/fm1_flash_map.h:101-114):

| Range | Use |
|---|---|
| 0x97000–0x9EFFF | projects A–D, 2 sectors each |
| 0x9F000 | user FM6 patches, copy A |
| 0xA0000–0xDBFFF | 3 user sample slots × 80 KiB |
| 0xDC000–0xDFFFF | user preset banks |
| 0xE0000–0xE4FFF | update staging |
| 0xE5000–0xE6FFF | autosave A/B |
| 0xE7000–0xE8FFF + 0xEA000–0xFBFFF | **pattern pool, 20 sectors** (bank.c:71) |
| 0xE9000 | BTIF |
| 0xFC000–0xFDFFF | settings |
| 0xFE000 | user FM6 patches, copy B |

**"Every free sector of the map is taken"** (slice_store.c:7). The SMK-37 differs: it has 11 spare sectors
(storage.c:56-60).

**The pool's flash.** There are 16 chunks of 4 patterns, plus 4 spare sectors for wear (bank.c:20-27, 35-42). A chunk's
payload is 3,552 B at offset 256 of a 4,096-B sector, so **bytes 3,808–4,095 of every pool sector (288 B) are unused**.

### Would 64 pattern names (12 chars) fit, and where?

The pool is unit-wide, so its names belong with the pool, not with a project.

| Place | Fit | Catch |
|---|---|---|
| (a) Pool sectors, past the payload | 4 names × 12 = 48 B per chunk sector, in the 288 unused bytes. The commit record's `len` stays `BK_LEN`, which the reader checks (`h->len == BK_LEN`, bank.c:124) | **Guess:** firmware that doesn't know them never reads past `len`. A rewrite by such firmware erases them |
| (b) A longer chunk payload | – | firmware checking `len == BK_LEN` would reject the new copies and fall back to the chunk's older copy (bank.c:144-174, `bank_boot`): stale patterns after a downgrade |
| (c) The project record | 768 B is more than the 234 spare | names would differ per project for shared patterns |
| (d) A new storage object | – | no free sector on the FM-1 |

RAM for names: 768 B if cached, or read on demand like `pat_read`.

---

## 5. Formats

- **How a record is recognised.** The magic and size select the format (`proj_fmt_t`, project.c:192-207; `proj_fmt_of`,
  project.c:653-660). SKF4 also carries:
  - a **layout byte**, `b[8] = PROJ_LAYOUT4`. The reader refuses any other value (project.c:1012, 1047).
  - a **flags byte**, `b[9]`, written 0 and not read (project.c:200, 1003-1012).
- **Parameters are stored by SID** with a count first, so a newer firmware's extra parameters are skipped and missing ones
  take their defaults (core.h:173-240).
- **Load path:** `project_load` → `proj_import` → `proj_import_any` → `proj_unpack2` → `proj_unpack4`
  (project.c:1592-1620, 626-645, 671-702, 1175-1176). A record the firmware doesn't recognise shows as **"EMPTY SLOT"**.
  An old Skiff or Felucca format shows as **"OLD FORMAT"** (project.c:1600, 662, 1338-1340).
- **What 2.x reads.** It reads **SKF3 and SKF4 only**. It writes SKF4 to the slots and to the autosave (project.c:8-10,
  210; 1992). Older formats (FUN1–9, SKF1, SKF2) are left as they are until the converter rewrites them.
- **Precedents for "newer data, older firmware":**
  - A REST (`PAT_REST`), a CHAIN (`REPS_CHAIN`) and SONG ONCE are values that older firmware **refuses** via
    `proj_ent_ok` (core.h:469-475; project.c:979-990).
  - SKF3's PX block and the DRUM-X kit are **optional blocks with a marker byte** that older readers skip
    (project.c:179-191, 1124-1146).
  - The editor protocol adds capability bits (editor_song.c:16-30).
- **Ways a new song format could live** (facts, not a choice):
  1. Inside SKF4's 234 hashed spare bytes, marked by a flag. 2.x firmware would still load the lists and ignore it.
  2. A new magic. Older firmware would show the slot as EMPTY SLOT.
  3. A new SKF4 layout byte value. Older firmware would refuse the record.

  In every case the firmware keeps reading SKF4. Converting today's lists into a timeline is computable with
  `ent_at48`, but it must decide the chain-REPS and REST-length cases (§3).
- **web/conv.** The converter is the firmware's own sources built with `FELUCCA_LEGACY=1` (the old readers) over a
  simulated 1 MiB NOR, compiled to WebAssembly (web/conv/conv.c:1-17; web/conv/build.sh). It:
  1. restores an old archive's objects through the editor's backup path, where `proj_migrate` turns old steps into pool
     patterns (bank.c:2104-2116);
  2. rewrites what 2.0 can't read (`conv_fix`: SKF2 → SKF4, old presets);
  3. exports the objects again.

  Tested by tests/conv_test.c and web/conv/conv_test.mjs. It is the existing route for "old projects still load" when
  the firmware itself drops a format.

---

## 6. Capture

- **There is no log of launches, mutes or scene recalls, timed or not.**
- **Where those events happen:**
  - User launch: `bank_switch` (bank.c:1237).
  - Scene recall: `scene_recall`, staged per track (bank.c:1554).
  - Staged mute: `mute_to` (bank.c:1451). It **lands in the ISR without a done flag** (launch.c:190-194).
  - Immediate GLO mutes: written straight to `P_MUTE` (ui_layer.c:566, 583, 768).
  - A pattern swap becomes visible to the main loop in `bank_poll_trk` (bank.c:1078), at most a frame after it lands.
- **Timing sources:**
  - `launch_steps`: 1/16s since PLAY, shared, and set by `seq_locate_at` (seq.c:541, 1444).
  - `take_pass[k]`: each track's passes since PLAY (take.c:20).
  - The launch's own `q->at` (launch.c:34).
- **What can be reused:**
  - **The TAKE log**, an ISR-to-main-loop ring: each entry is written whole, then the count is published (`RING_PUBLISH`)
    and the oldest is overwritten. 256 note events (8 B each) and 64 knob events, in .ramx (take.c:9-22, 79-99).
    `take_clear` resets it at PLAY (take.c:53-60).
  - **The FREE TAKE ring**: 512 packed 32-bit entries (time | note | velocity | track), 2 KiB in .pool (take.c:26-46).
    It is a model of a 4-byte event record.
  - "Commit as one undo" is the TAKE pattern (take.c:4-6; ui_take.c).
- **Constraint:** nothing is written to flash while playing (`transport_busy()` refusals: bank.c:288, 360; project.c:1390-1393).
  A captured performance stays in RAM until stop. The patterns it touched that changed wait in the 6 `pend` slots.
- The cast (`cast_rec`, core.h:618-652) stamps input events for the browser's Screen tab. It exists only in
  `FELUCCA_CAST` builds and records inputs, not musical results. It is not a performance log.

---

## 7. Undo

- **One copy** (`undo_t`, ui.c:1412-1428) holds:
  - track + 1, flags, engine/preset/user, pattern id
  - the FM6 patch (156 B) and the DRUM-X kit (88 B)
  - `p[P_COUNT]` (296 B), `step[64]` (832 B) and the track's motion (260 B)
  - signature, time, label pointer and sequence number

  That is about 1,652 B. There are 6 copies in .ramx (ui.c:1433-1435). One ring is shared by sounds, notes,
  automation and lists.
- **List undo** (CLEAR SONG, SHIFT+EDIT) copies the **whole `lists` struct (473 B) into the copy's `step[]`** (ui_input.c:1622-1626).
  The swap exchanges it back (ui.c:1802-1810). A static assert requires `sizeof lists <= sizeof step` (832 B) (ui.c:1495).
- **Cost of including a song structure:**
  - A structure up to 832 B (or up to about 1,388 B, using `step` + `p` + `motion_backup` as raw space: **guess**,
    nothing does that today) fits the current copy at no extra RAM.
  - A 1.8–2.8 KB arrangement does not. Snapshot undo would need either bigger copies (+1 KB per copy = +6 KB of .ramx for
    6 levels) or a separate ring (one 2.5-KB level per level kept), in regions the code calls tight.
- Today the undoable list edits are only SHIFT+EDIT and CLEAR SONG (song-model C29).

---

## 8. Testing without hardware

- **The full suite, `tests/run_tests.sh`** (tests/run_tests.sh:138-548; BUILDING.md:116-120):
  - Host C tests built with `cc` (macOS clang is fine), plus `python3`, plus `node` for the web tests (optional).
  - Run from the repo root **after `./build.sh`**. It exits early without `build/felucca.fwsc` (run_tests.sh:200) and
    needs `build/gen` (felucca_tables.h, fonts, …) for most suites.
- **`./build.sh`** (build.sh:13-24; tools/build.py:84-148, 380-444) needs:
  - the **JieLi pi32v2 toolchain** (Linux x86-64; on macOS run through **Docker**);
  - the **AC79 SDK** checkout;
  - Python with **Pillow**.

  It generates `build/gen` with plain Python generators (`generate()`, build.py:121-147: gen_tables, fonts, icons,
  samples …), then compiles the firmware and checks RAM, pool and the ISR cost (`tests/target_budget.py`).
- **Guess:** running those generator scripts by hand would give `build/gen` without the toolchain. That would be enough
  for the host tests and the emulator, but not for the RAM and ISR budget checks.
- **The browser build, `web/emu/build.sh`** (web/emu/build.sh:12-45; BUILDING.md:97-111):
  - needs **Emscripten (`emcc`)** and `build/gen`;
  - compiles `web/emu/felucca_web.c` (the firmware's sources on a simulated FM-1 with a 1 MiB NOR,
    felucca_web.c:35) to `build/emu/felucca.wasm`;
  - is served with `python3 -m http.server -d build 8790`.
  - Not emulated: USB, TRS MIDI, user sample slots.
- **Tests closest to a song prototype:**
  - `web/emu/song_check.c`: native `cc` build of the emulator loop. It plays every track's list with SONG on, does an
    edit while playing, runs the autosave, then power-cycles onto the same flash (run_tests.sh:527-531). It drives the
    device with `web_render` and `web_buttons`.
  - `tests/bank_test.c`: pool, lists, launches LOOP/BAR/BEAT/NOW, scenes, against simulated NOR (bank_test.c:1-13;
    run_tests.sh:353).
  - `tests/ui_test.c`: the UI against stubs, including the song chain (run_tests.sh:321-322).
  - `tests/project_test.c` and `tests/persistence_test.c`: formats and autosave.
  - `web/emu/emu_test.mjs`: the wasm compared with the native build (run_tests.sh:533-546).
- **The ISR cost of anything added to `launch_step` or `launch_swap`** is only checked with the target disassembly, so
  it needs the toolchain (tests/target_budget.txt: `launch_step 28`, `launch_swap 68`).

---

## Hard limits vs. soft limits

**Hard: hardware, memory or flash make them impossible or a trade-off**
1. **FM-1 flash is fully allocated** (slice_store.c:7). No new storage object without taking space from something else
   (a sample slot, guess). Pattern storage is fixed at 20 sectors, about 57 KB of patterns.
2. **One project or autosave record ≤ 3,840 B** (one 4 KiB sector minus a 256-B header, storage.c:16-18). Today 2,310 B
   are used, so about **1.5 KB** is left for any song structure per project, and growing the record also grows the
   .noinit cache (about 288 B left at the maximum, guess).
3. **The pool's total material is 64 × 64 steps = 4,096 steps (256 track-bars at 1/16) for the whole unit**, shared by all
   projects. Longer patterns trade count for length: 32 × 128 or 16 × 256 in the same sectors.
4. **No flash writes while playing** (an erase mutes the audio: bank.c:28-30). Only 6 changed patterns can wait in RAM
   (bank.c:63-67). A track whose outgoing edited pattern finds no slot stops switching until stop.
5. **RAM is tight in every region:** .bss ≤ 92 KiB; pool with ≥ 8 KiB kept spare by the build; RAMTEXT+.ramx 32,512 B;
   NOINIT 15,648 B. Exact free space needs a build. Each per-track copy of a longer pattern costs RAM three times
   (playing, staged, undo), plus stack frames.
6. **One playing and one staged pattern per track in RAM.** A long part plays as a sequence of 64-step patterns streamed
   from flash, and a switch can only happen at the track's step boundary (seq.c:1804).
7. **App code slot 581,564 B** (DESIGN.md:382; tools/fm1pkg_make.py:33). The dev image already had to be squeezed, so a
   new arrangement UI costs code flash.
8. **External sync:** SPP reaches 1,024 bars, and it is handled in the audio ISR, which cannot read flash.

**Soft: code work only, within the limits above**
1. **64 steps per pattern:** `NSTEP` and its dependents (6-bit motion step, 64-bit lock mask, record layout, stack
   arrays) can change at the RAM and flash cost in §1. **Chains already give up to 64 bars at 1/16 on one track.**
2. **Switching at an absolute bar** whatever the outgoing length: `launch_here` already takes an absolute 1/16 target.
   It needs a stager and a "start at step k" mode.
3. **Starting from any bar:** `ent_go` + `seq_locate_at` + `launch_steps` already do this for lists (`song_from`). Following
   an SPP needs a main-loop preload.
4. **Song position:** today it uses the longest list's track only, with the chain-REPS and REST-length errors. That is
   arithmetic, not hardware.
5. **Fixed 16-step bars, 16 entries per list, REPS 1–16, 16 scenes:** constants and formats.
6. **Pattern names:** 288 unused bytes in every pool sector, or RAM-on-demand. The format compatibility question is in §4.
7. **A new song format:** the 234 hashed spare bytes and the flags byte in SKF4, or a new magic or layout. The
   converter (web/conv) is the path for older formats.
8. **Capture of PERFORM:** no log exists. The TAKE and FREE TAKE rings show how to build one (1–1.5 KB for 256 events),
   kept in RAM until stop.
9. **Undo of a song structure:** fits the present copy up to 832 B. Above that it needs RAM in tight regions, or a
   different undo scheme.
