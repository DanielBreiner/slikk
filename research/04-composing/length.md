# Song length: memory limits, and what could give

Two questions from the owner. Could one project span several slots so a song can be longer? And why isn't there more
memory, and what could be freed for more entries, more patterns or longer patterns? This builds on
[feasibility.md](feasibility.md) §1 and §4 and [song-model.md](../01-inventory/song-model.md). It does not repeat them.
Citations are `file:line` in `firmware/src` unless another path is given. Branch `ux/research`. No code was changed.

**How the RAM figures were measured.** There is no JieLi toolchain and no link map. The unity build
(`firmware/src/felucca.c`) was compiled with the host clang for 32-bit ARM (`--target=armv7m-none-eabi -Os
-fdata-sections -DFELUCCA_CDC=0`, the release setting, tools/build.py:11). Each object's `.size` and section were then
read from the assembly. Pointers and `int` are 32-bit on both targets, so data sizes should match. Padding may differ by
a few hundred bytes. Code size can't be measured this way. **Guess** marks anything not read from the code or measured.

---

## Summary

**1. A project spanning slots A+B: possible, but it buys almost nothing.**
- A project slot holds no notes. It holds the 6 lists of entries, the sounds and the settings. The notes live in the
  pattern pool, which every project shares (bank.c:1-6). A second slot adds list room, not music.
- The same list room is available more cheaply. A project's storage object can hold 3,840 B, but SKF4 uses 2,560
  (storage.c:16-18; project.c:202-209). A tail after the SKF4 record gives about **1,500 B** in the project's own slot.
  Old firmware still loads such a project and ignores the tail (project.c:653-659).
- Spanning would need saves that are safe across two objects, an autosave that has no room for two records, and
  changes to the slot UI, backups and the editor. Old firmware would show slot B as empty and could save over it.

**2. Why there isn't more memory.**
- **RAM** is mostly audio and screen. The delay line (128 KiB), the screen canvas (65 KiB), the engines (50 KiB) and the
  SLICER buffers (48 KiB) use 88 % of the big-buffer region. The whole song machinery (lists, staging, waiting
  patterns, project buffers, undo) is about 50 KB.
- Free RAM today (measured): about **6.7 KB in .bss**, about **100 B in .pool** above the 8 KiB the build keeps spare,
  and about **5 KB in NOINIT** (memory that survives a reset).
- **Flash** (1 MiB) is fully used. The app takes 572 KiB, the 3 user sample slots 240 KiB, the pattern pool 80 KiB and
  the 4 project slots 32 KiB. The rest are small objects. Only 4 sectors at 0x93000 are not used by Skiff, and nobody
  has written down why (see "Flash" below).

**What this means for a 3-minute song (about 105 bars).**
- The first limit is **entries**. A list plays its entries in order. Verse–chorus–verse–chorus with 16-bar parts at
  1/16 needs about 26 entries on a melody track, and a list has 16.
- The section list of model C fixes this with no new flash. Sections point at chains, so the list only has to hold
  each distinct part once (about 12 entries).
- The next limit is **the pool**: 64 patterns × 4 bars at 1/16 for the whole unit. **Guess:** one pop song needs about
  40 patterns, so the unit holds one such song, not two.
- To hold more songs, the pool must grow. The only big source of flash is a user sample slot (20 sectors), as the
  SMK-37 port already did (SMK37.md:236-240). Another way is to store patterns by their real size.
- Longer patterns (NSTEP 128 or 256) don't add material, and they need RAM that isn't there.

**Cheapest path (Guess at effort):**
1. A section list, plus maybe NENT 32, in an SKF4 tail (small to medium).
2. Then, if needed, 128 patterns by giving up USR3 (medium).
3. Variable-size pattern records are the larger rework.

---

## Where the memory goes

### RAM (measured, release build; regions from app.ld:18-24, checks in tools/build.py:323-332)

| Region | Size | Used | Free | Biggest users |
|---|---|---|---|---|
| RAM (.data + .bss) | 94,208 | about 87,450 (83,095 in C + 4,352 core-1 stacks, hal/fm1_cpu1.S:22-29) | **about 6.7 KB** | `trk` 16,680 (core.h:580); `up_bank` 6,160 (upreset.c:83); `st_buf` 3,840 (storage.c:94); `proj_wire_u` 3,840 (project.c:1268-1271); `proj_scratch` 3,216 (project.c:1262); `slc_usr` 2,928 (eng_slice.c:66); `esnd` 2,748 (launch.c:57) |
| POOL (.pool) | 360,448 | 352,153 | 8,295, but the build fails below 8,192 (build.py:331), so **about 100 B usable** | `dly_buf` 131,072 (fx.c:5-7); `cv_px` 66,240 (gfx.c:111-112); `eng_mem` 51,552 (engines.c:46); `sl_buf` 49,152 (slicer.c:49); `rev_comb` 9,874 (fx.c:11); `launch_q` 6,720 (launch.c:39); `pend_rec` 5,328 (bank.c:67); `cho_buf` 4,096 (fx.c:8); `upf` 3,728 (up_fm6.c:67); `eng_lite` 3,712 (engines.c:58); `bk_buf` 3,552 (bank.c:60); `lists` 473 (ui.c:1487-1493) |
| RAMTEXT (RAM code, then .ramx) | 32,512 | .ramx 12,501 + RAM code (not measurable here) | unknown; the code calls it tight (take.c:31-32) | `undo_ring` 9,936 = 6 × 1,656 (ui.c:1435); `take_ev` 2,048 (take.c:16); `take_kv` 512 |
| NOINIT (kept over resets) | 15,648 | 10,460 | **5,188** | `proj_slot` 10,240 = 4 × 2,560 (project.c:284) |
| Stacks | main 11.75 KiB, ISR 7.75 KiB | deepest main use 4.1 KiB (app.ld:13-14) | | |

- Song-related RAM all together: lists 473, staging `launch_q` + `launch_in` 6,976, `pend_rec` 5,328, `bk_buf` +
  `bk_rec` 4,440, `esnd` 2,748, project buffers (`st_buf`, `proj_wire`, `proj_scratch`) 10,896, `proj_slot` 10,240,
  undo 9,936. That's **about 51 KB**.
- This corrects one guess in feasibility.md §4. With 3,840-B records, `proj_slot` becomes 15,360 B. The other NOINIT
  objects total 220 B, so NOINIT still fits, with **68 B to spare** (measured, not 288 B).
- `lists` sits in .pool "off the ISR's merged globals" (ui.c:1494). Any growth there breaks the build's 8 KiB rule
  unless it moves to .bss.

### Flash, FM-1 (1 MiB = 256 sectors of 4 KiB)

| Range | Sectors | Use | Where |
|---|---|---|---|
| 0x00000–0x03FFF | 4 | Head (SPL, isd_config). Never written | loader/ldr_core.c:17-20 |
| 0x04000–0x92FFF | 143 | The app. The slot is 581,564 B. About 219 KB of it is read-only data, 124 KB of that the built-in samples (`SMP_DATA`, measured). Free bytes are unknown without the toolchain; 2.5 had to squeeze it (DESIGN.md:382) | tools/fm1pkg_make.py:33-34, ldr_core.c:51 |
| 0x93000–0x96FFF | **4** | **Not in Skiff's store** (`FL_STORE_OK` starts at 0x97000). The loader erases any sector here whose last 256 B look like an update record | hal/fm1_flash_map.h:104, 117-119; ldr_core.c:52, 208-215 |
| 0x97000–0x9EFFF | 8 | Projects A–D, an A/B pair each. 2,560 B used of 3,840 payload per sector | storage.c:90 |
| 0x9F000, 0xFE000 | 2 | User FM6 patches, A/B | storage.c:84-85 |
| 0xA0000–0xDBFFF | **60** | 3 user sample slots × 80 KiB | eng_sample.c:41-59 |
| 0xDC000–0xDFFFF | 4 | User preset banks | storage.c:88-89 |
| 0xE0000–0xE4FFF | 5 | Update staging (loader, record at 0xE4F00). Also used for M-VAVE's official loader | ota.c:47-60 |
| 0xE5000–0xE6FFF | 2 | Autosave A/B | storage.c:86-87 |
| 0xE7000–0xE8FFF, 0xEA000–0xFBFFF | **20** | Pattern pool: 16 chunks of 4 + 4 spare. The upper part is the stock USR area, rewritten by the way back to V15 | bank.c:84; ota.c:13-17 |
| 0xE9000 | 1 | BTIF | fm1_flash_map.h:112-113 |
| 0xFC000–0xFDFFF | 2 | Settings | storage.c:82-83 |
| 0xFF000 | 1 | Not Skiff's (**Guess:** key/MAC, as on the SMK, fm1_flash_map.h:37) | |

- **How well the space is used.** Projects keep 10 KB of content in 32 KiB: A/B copies, plus 1,280 B unused per sector.
  The pool keeps 64 × 888 B = 57 KB in 80 KiB.
- Every pattern takes 888 B, whatever its LEN. A 16-step pattern still stores 64 steps and 64 automation slots
  (bank.c:7-16).
- **The 4 sectors at 0x93000** are the only space Skiff leaves alone. The code doesn't say why.
  - **Guess:** a margin kept for the stock firmware's VM or its update records.
  - Before relying on them, read a unit with the console (`flr 0x93000`, console.c:150-154) and ask upstream.
- **SMK-37** is different. Its store window has 11 spare sectors (storage.c:63; SMK37.md:233). Its USRFLASH holds
  exactly one sample slot plus the pool (fm1_flash_map.h:77-79).

---

## Options

Effort: S is a few days, M a week or two, L more. All efforts are **Guesses**.

### A. Bigger lists: NENT 32 or 64
- **RAM.**
  - `lists.ent` and `lists.snd` grow from 384 B to 768 or 1,536 B (ui.c:1487-1489). `project_t` grows by the same in
    `proj_scratch` (project.c:133-134, 1262).
  - Total extra: +768 B at 32 entries, +2,304 B at 64.
  - `lists` must move from .pool to .bss (only about 100 B are usable in .pool).
- **Undo.** `lists` must fit in an undo copy's step area of 832 B (ui.c:1495). At NENT 32 it is 857 B, so the build
  fails. The fix is to undo only `ent`, or to make undo copies larger (+6 × 25 B of .ramx, which is tight).
- **Record.** +384 or +1,152 B. SKF4 has 234 spare bytes, so this needs option B's tail.
- **Code.** NENT appears 118 times. Things fixed at 16:
  - entry letters A–P (bank.c:1628, 1773);
  - scene codes, 5 bits per track, entry 1..16 (bank.c:1508-1526), which can't hold more than 30 entries;
  - the pick code `track × 16 + entry` (ui.c:2380);
  - the SMK's entry stepping (smk_ui.c:305);
  - the editor's LIST reply, "its 16 entries" (web/EDITOR_PROTOCOL.md:945);
  - editor.html: 16 entries, A–P, the APC mini's A–H/I–P pages (web/editor.html:2644, 3846).
  The converter rebuilds from the same source (web/conv).
- **Breaks.** Old projects read fine, into the first 16 entries. Old firmware's behaviour with a new project depends on
  option B.
- **Value.** It helps arrangement but adds no material. 6 tracks × 32 entries of distinct 4-bar patterns would be 192
  patterns; the pool has 64.
- **Effort:** M.

### B. Song data in a tail of the project record (a "song-only" block in the same slot)
- **What changes.** The first 2,560 B stay an SKF4 record, byte for byte. A tail block follows it: its own magic, a
  section list, maybe entries 17–32. The storage object becomes up to 3,840 B.
- **Room.** 1,280 B of tail + 234 spare inside SKF4 = **about 1,514 B**. That holds 32 section rows (≤ 672 B,
  feasibility §4) plus 16 more entries per track (384 B). It doesn't hold NENT 64 plus sections (about 1.8 KB) unless
  scenes and other blocks go.
- **Why old firmware copes.**
  - `proj_fmt_of` accepts a load longer than the record (`n >= f->size`, project.c:653-659), and a slot load reads up
    to 3,840 B (project.c:1322).
  - Old firmware loads the project and ignores the tail. If it saves the project again, the tail is lost.
  - Old firmware refuses the autosave once (it loads at most 2,560 B, project.c:2011), so one restore after a
    downgrade is lost.
- **Costs.**
  - `project_store_t` grows to 3,840. The NOINIT cache fits with 68 B to spare. Another choice is to keep only the head
    in the cache and read the tail from flash at load (project.c:1597 loads from the cache).
  - No new flash.
  - Backups already allow 3,840-B objects (web/fm1backup.js:61).
- **Breaks.** The editor's Song tab needs a protocol for sections.
- **Effort:** S–M.

### C. A project spanning slots (A+B)
- **What it buys.** 3,840 B more for lists and sections. No notes: the pool is shared.
- **What changes.**
  - A flag in slot A. Byte 9 is written 0 today and never read (project.c:1011; `proj_unpack4`).
  - An extension record in slot B with its own magic.
  - Load, save, delete, rename and copy handle two slots. Slot B shows as taken. The editor's slot names and the
    backup/restore must keep the pair together.
- **Power-cut safety.** Each object is safe alone (A/B copies, header last: storage.c:4-10), but the pair isn't. It
  needs a shared generation number in both records. It also needs a way to load "the older copy" when they don't match,
  because `st_current` only picks the newest copy.
- **Autosave.** It is one object in 2 sectors (storage.c:86), and no sectors are free. It would keep only slot A's
  part, so a restore after power loss loses the tail.
- **Breaks with old firmware.**
  - Slot A loads as a plain 16-entry project, with no warning.
  - Slot B has an unknown magic, so it shows as empty (project.c:1326), and a user could save over it.
- **Precedent.** Felucca played a song chain of project slots A–D. Skiff dropped it in phase 5 (project.c:287-288;
  web/EDITOR_PROTOCOL.md:540-545).
- **Effort:** M–L. Option B gives the same room with less risk.

### D. A song record separate from the project (new storage object)
- **What it buys.** Songs independent of a project's sounds. Several songs per project, or songs that outlive
  projects.
- **Flash.** Every object is an A/B pair, so 2 sectors per song, 8 for 4 songs. The FM-1 has none free. Sources:
  - the 4 sectors at 0x93000, if they prove free (2 songs);
  - fewer project slots (option E3);
  - pool chunks (1 sector ≈ 4 patterns);
  - a sample slot (option E1).
  The SMK has room (11 spare sectors).
- **Code.** A new `OBJ_*` in storage.c:29-30 (the SMK's `OBJ_COUNT == 10` assert, storage.c:69, must change). New
  backup ids and editor support.
- **Breaks.** Old firmware ignores the new object. Projects would no longer contain their song, so a backup of a project
  alone is incomplete.
- **Effort:** M, plus the flash decision.

### E. Freeing flash
| | Frees | What breaks | Effort |
|---|---|---|---|
| E1. Drop USR3 (as the SMK did) | 20 sectors (0xC8000–0xDBFFF) | Projects and DRUM kits on USR3 (DESIGN.md:550); the editor's Samples tab; backup id 34 (fm1backup.js:8); USR3's slices and mix | M |
| E2. Shrink each sample slot 80 → 64 KiB | 12 sectors | Samples over about 5.9 s; the slice and mix record moves (slice_store.c:23, `SLC_REC_OFF`), so saved slices are lost; the editor's upload limit | M |
| E3. Fewer project slots (4 → 3, or 4 → 2) | 2 or 4 sectors | A user-visible loss; editor slot ids 2..5 (editor_backup.c:47); backups | S–M |
| E4. Use 0x93000–0x96FFF | 4 sectors | Unknown until checked (see Flash). The loader's record sweep must never mistake the data for a record (ldr_core.c:213-215, the same risk the pool has today) | S if free |
| E5. Pool sector tails | 288 B × 20 | Tied to chunk writes; good for pattern names (feasibility §4), not songs | S |
| E6. Update staging or the app area | — | **Not candidates.** Staging also takes M-VAVE's loader (ota.c:60). The app/data border is fixed by the package and the loader (ota.c:51; ldr_core.c:51); moving it breaks updates and the way back to stock | — |

### F. Smaller pattern records (compression, sparse storage)
- **Today.** Every record is 888 B (bank.c:7-16, 42). That includes steps past LEN, empty steps at 9 B each, and 256 B
  of automation slots.
- **Variable size.** 8 + 9.75 × LEN + 4 × automation events.
  - LEN 16 with no automation: 164 B, 5.4× smaller.
  - LEN 64 with no automation: 632 B, 1.4× smaller.
  - Skipping empty steps (a 64-bit map plus only the used steps) helps melodies with rests. **Guess:** 1.5–3×.
- **What changes.** The chunk gets an index, not fixed offsets (bank.c:326). A pattern that grows must move when its
  chunk is full. The ids must grow too (option G); otherwise the space saved holds nothing.
  - `pat_read` still reads one record.
  - `pend_rec` and `bk_buf` keep their maximum size.
- **Breaks.**
  - The chunk format gets a new magic. Old firmware would reject the new copies and fall back to older ones, so it
    would play stale patterns (feasibility §4 (b)).
  - Backup objects 16–31 change content.
- **Limit.** Model C's long parts are LEN 64 and dense, so they gain little. Drum loops and short patterns gain most.
- **Effort:** L.

### G. More patterns (NPAT 128)
- **Flash.** 16 more chunks: 16 sectors sharing today's 4 spares, or 20 with their own spares. Only E1 gives that much.
  `bk_sector` is a 2-line map that extends easily (bank.c:82-84).
- **RAM.** Tiny: `bk.len` and `bk.div` +128 B, `bk.sect` +16 B (bank.c:51-58). No per-pattern buffers.
- **Entry byte.** Ids 1..128 still fit a byte. But `PAT_REST` is `NPAT + 1` (core.h:469). It would move from 65 to 129,
  and old projects' RESTs would read as pattern 65. REST needs a fixed code, or a migration.
- **Code and formats.**
  - the pool page (64 cells) and the USED scans;
  - backup ids: chunks are 16–31 and samples 32–34, so 32 chunks collide (fm1backup.js:5-8);
  - the editor's POOL and LIST ids 0..63 (web/EDITOR_PROTOCOL.md:945);
  - the converter;
  - boot scans more chunk headers (2.7.2 worked on start-up time).
- **Breaks.** Old firmware sees only chunks 0–15.
- **Effort:** M, plus E1.

### H. Longer patterns (NSTEP 128 or 256)
- See feasibility §1.
- **Flash.** The same 20 sectors hold 32 × 128 or 16 × 256 steps. That's no more material.
- **RAM.** +15 KB or +45 KB (playing, staged and undo copies, plus stack arrays), against about 6.7 KB free.
- **What it would need.** A large RAM donor:
  - halving the delay line (−64 KiB, half the delay time, fx.c:5);
  - or the SLICER buffers (`sl_buf`, also PERFORM's loop, perform.c:22).
- **Only gain.** One entry per 16-bar part instead of 4. Model C's sections solve that differently.
- **Effort:** L. Not recommended.

### RAM levers, if an option above needs RAM
- Move the RAM/POOL border into .bss's spare, as 2.5 did with 4 KiB (app.ld:12). Or relax the 8 KiB pool rule
  (build.py:331); its reason isn't written down.
- Stop caching all 4 projects in NOINIT (−10 KB). Reading slots from flash on demand works, but NOINIT is a fixed
  window after the stacks, so using the space elsewhere means moving regions in app.ld. **Guess:** M.
- Undo 6 → 4 levels saves 3.3 KB of .ramx (ui.c:1433).
