# The SHIFT map: an overhaul (design, first version, 2026-12-05)

Topic from [to-rethink.md](../../to-rethink.md) ("The SHIFT map: an overhaul", higher priority) and the UI review's
P9 ([ui-review-2026-12.md](../../ui-review-2026-12.md)). The owner's words (round 1,
[findings.md](../../../00-me/findings.md)): *too much reading, too little relevance*. A rewording (59c41a4) was reverted
(531a808): the owner wants a new map, not new words.

**In short.** Today's map is a 12-cell cheat sheet of the whole panel. Only 3 of its 12 cells are SHIFT combos on most
pages, and those 3 are the same on every page. This document draws four new maps as real firmware prototypes:
- **D1, a list:** SHIFT's combos only.
- **D2, the panel:** the controls where they sit on the unit.
- **D3, two tabs:** this page, and everywhere.
- **D4, a band over the page:** the page stays on screen.

**Recommendation: D4.** It comes with three behaviour fixes:
- The footer tells the truth about MENU.
- A control with no SHIFT job does nothing under SHIFT.
- The other "hold" gestures are explained where they work, not on SHIFT's map.

D3's EVERYWHERE tab is an optional second level.

Contents: [1 Problem](#1-the-problem) · [2 Who and how](#2-who-it-serves-and-how-it-is-used) ·
[3 Inventory](#3-inventory-every-shift-combination-in-the-firmware) · [4 Designs](#4-designs) ·
[5 Recommendation](#5-recommendation) · [6 Open questions](#6-open-questions-for-the-owner) ·
[7 Implementation](#7-implementation-sketch) · [8 Reproduce](#8-how-the-pictures-were-made)

**About the pictures.**
- Every screen picture is a real render from the host renderer (`tests/ui_render.c`, through `tools/screens/library.py`), shown at 2x.
- The current map comes from this branch's firmware (ux/research at 7a98bf9).
- The proposals come from prototype patches in [patches/](patches/), applied to that firmware.
- The D4 pictures are **composites of two real renders**: the page's own render with the prototype's band laid over it (see D4).
- The timeline is a hand-drawn SVG.

---

## 1. The problem

### 1.1 What the map is today

Hold HOME alone for 250 ms and SHIFT's map replaces the page's graph and footer. The page's cards stay at the top, and the header says SHIFT. The code is in `firmware/src/ui_layer.c`:
- `shift_map()` fills 12 cells, each with a key and a job.
- `draw_shift()` draws them as 4 rows of 3 cells.

Each cell is a control (top line) and its job (bottom line). Cells come in three kinds:
- **Lit (white):** a SHIFT combo (`+ SAVE / TAKE`).
- **Bright text:** this page's own job for a plain control (`PRESETS / STEP`).
- **Grey:** a job that is the same everywhere (`ALGO / TRACK`).

The footer says `LET GO: MENU` and the page's name.

![The page and its SHIFT map, ENV and SONG](img/current-page-vs-map.png)

*Real renders, current firmware. Left pair: ENV (2.1.1) and its map (2.1.2). Right pair: SONG's timeline (10.5.1)
and its map (10.5.2). The map takes the whole graph: the envelope and the timeline are gone while HOME is held.*

### 1.2 Every variant

The screen library has 46 SHIFT states. Hashing their map area gives **15 distinct maps**:
- 27 states share one map: HOME, ENV, LFO, FX, the engines' EDIT pages, GLO, ARP, MIXER, PRESETS…
- 14 pages each have their own.

![Every distinct SHIFT map](img/current-variants.png)

*Real renders, current firmware. Read left to right, top to bottom:*
1. *Row 1: ENV (2.1.2, the common map), NOTES (10.1.2), FEEL (10.2.2), SONG playing (10.5.2).*
2. *Row 2: SONG stopped (10.5.19), DRUM LANES (6.31.2), DRUM-X SOUND (6.32.2), FM6 OPERATOR (6.29.2).*
3. *Row 3: SLICES (6.34.2), DELAY (4.6.2), INSERT (4.3.2), PATTERN (10.3.2).*
4. *Row 4: PATTERNS (8.3.2), USER (8.2.2), AUTOMATION (10.4.2), HOME (1.1.15).*

What changes from page to page:

| Cell | Varies how | Pages |
|---|---|---|
| PRESETS / … | SOUND, or the page's own: STEP, BAR, DIR, MODE, MIX, SLOT, PATTERN, ROW, SLICE, DRUM, OPERATOR | most |
| SELECT / … | TEMPO (BPM LOCK off), PAGE, ROWS (sheet pages), GLO + SELECT TEMPO (HOME, BPM LOCK on) | sheet pages, settings |
| KEYS / … | NOTES, DRUMS, PICK (NOTES) | NOTES, drum tracks |
| OCT / … | OCT- + OCTAVE, or OCT+ DO IT on action pages | SLICES, PATTERNS, USER, PROJECT, AUTOMATION |
| PLAY / … | STOP or START, what it would do now | all |
| Row 3 | BUTTONS PAGES, HOLD ONE ITS LAYER, HOLD SAVE UNDO; NOTES/FEEL: + PRESETS RANGE, + OCT- COPY, + OCT+ PASTE | |
| Row 4 | + SAVE TAKE, + REC REC SET, + BUTTON LOCK; NOTES/FEEL: + EDIT DELETE | |
| SONG | 7 of its own combos push out TAKE, REC SET, LOCK, KEYS, OCTAVE | SONG |

### 1.3 What is wrong

1. **Most of the map is not about SHIFT.**
   - On the common map, 9 of the 12 cells say what a control does *without* SHIFT: PRESETS, SELECT, ALGO, KEYS, OCT, PLAY, the page buttons.
   - Or they describe other holds: HOLD ONE, HOLD SAVE.
   - Only 3 cells are SHIFT combos: TAKE, REC SET, LOCK.
   - The map answers "what does the panel do?" while the user asked "what does SHIFT do?". This is the owner's *too much reading*.
2. **The loudest cells are the least relevant.**
   - Lit cells are white, the brightest thing on the screen.
   - On 11 of the 15 maps the lit cells are the same three generic ones.
   - The page's own cells (`PRESETS / STEP`) are only brighter text in a grey cell, so they don't stand out.
   - This is the owner's *too little relevance*.
3. **The grammar is cryptic.**
   - "+ SAVE" means SHIFT + SAVE, but nothing says so.
   - "OCT- +" is two keys.
   - "HOLD ONE / ITS LAYER": one of what?
   - "BUTTONS / PAGES".
   - "EDIT + REC / CLEAR" reads like a chord. It is really EDIT tapped while REC is *armed*.
   - "KEYS + REC / WRITE" works the same way.
4. **It is not complete, and space decides what is left out.**
   - SONG's seven combos push out TAKE, REC SET and LOCK, which still work there.
   - NOTES and FEEL drop HOLD SAVE UNDO, which is the natural partner of DELETE and PASTE.
   - Some combos are never shown: SONG's REC + EDIT (delete an entry), OCT+ held (INSERT), LFO held + knobs (MOMENTARY), a step held + knob (lock), GLO + PLAY (restart).
   - See the inventory in section 3.
5. **The footer is wrong for part of the hold.**
   - The map shows at 250 ms. MENU only arms at MENU > HOLD, which is 400 ms by default.
   - Letting go between the two is a HOME tap: it goes HOME, or switches the scope on HOME.
   - The map says `LET GO: MENU` the whole time.

![HOME held: what letting go does](img/home-hold-timeline.svg)

   *Hand-drawn from `ui_input.c` (2297-2308, 2475-2493) and `panel.c:121`.*

6. **The map invites traps.**
   - It lists plain controls as if they were SHIFT's: `PRESETS / SOUND`, `ALGO / TRACK`.
   - Under SHIFT they do their plain job. PRESETS loads a sound, and the map stays up.
   - When HOME is then let go, the MENU opens, or HOME's tap fires.
   - So someone who reads the map and tries a cell can end up in MENU with a different sound.
7. **It hides the page.** The graph is replaced by the map. On NOTES and SONG you lose sight of the very selection that COPY, PASTE and CUT act on. The first real combo hides the map again, so you only see the result afterwards.
8. **It flashes on the way to MENU.** Every visit to MENU passes through the map, for at least 150 ms of noise. Visits are frequent: MENU is a hold of HOME.
9. **SMK-37: names only partly translated.**
   - The map renames PRESETS, SELECT, ALGO, SAVE, REC, EDIT and GLO.
   - It doesn't rename "+ KNOB 3": SMK37_UX question 10 says K7.
   - It doesn't rename OCT- / OCT+ either: the SMK prints OCTAVE- / OCTAVE+.
10. **The docs disagree with the code.**
    - DESIGN.md's combo table still lists SONG's old SHIFT + EDIT CLEAR and SHIFT + PLAY FROM HERE.
    - SMK37.md:211 does too.
    - `ui_layer.c:1472-1476` keeps a dead branch for them (`SKIFF_TL` is 1).
    - DESIGN.md's rule "every SHIFT combo has to appear on the SHIFT map" holds only by luck of space.

## 2. Who it serves and how it is used

**Who.**
- The owner first: an experienced user of the unit and of FL Studio, who wants muscle memory and little reading.
- Then anyone picking up Skiff, guided by the footer's `HOLD HOME: SHIFT` and the free-take hint (`SHIFT + SAVE: FREE TAKE`).

**How it is used (flows).**

| # | Flow | What they need from the map | Today |
|---|---|---|---|
| F1 | **Beginner looking for a shortcut:** "how do I copy these steps?" | find the word COPY, then the key | COPY is one of 12 cells, behind "+ OCT-" |
| F2 | **Expert confirming on an unfamiliar page:** "is OCT- copy on SONG too?" | a glance at one control | read the cells until "+ OCT-" turns up |
| F3 | **What's special here?** "does this page have any tricks?" | the page's own combos, apart from the rest | page's own and everywhere's are mixed, the generic ones loudest |
| F4 | **On the way to MENU** (hold HOME, let go) | nothing: no flash, no noise | a full-screen map flashes every time |
| F5 | **Live, mid-take:** hold HOME, press SAVE | not to lose the page | the page is replaced for a moment |
| F6 | **Expert who knows it all** | nothing in the way | the map covers the graph at 250 ms |

**Requirements drawn from the flows** (the designs are judged on these):
- **R1 Relevance first:** what is special about *this* page comes first and stands out.
- **R2 Only SHIFT:** the map is SHIFT's. Other gestures are explained where they act, or on a second level.
- **R3 Little reading:** a job word plus a control name. No sentences, no "ONE", no "IT".
- **R4 Complete:** every real SHIFT combo of the page is on it, whatever the space.
- **R5 Keep the page:** see the selection or the graph the combo will act on (F1, F5).
- **R6 Truthful:** the footer and the map never promise what letting go or a control won't do.
- **R7 Quiet:** cheap for F4 and F6.
- **R8 The SMK-37:** its printed names, from the same table.

## 3. Inventory: every SHIFT combination in the firmware

Read from the code (`ui_input.c`, `ui_layer.c`, `ui.c`, `song_tl.c`, `bank.c`); key claims spot-checked.

**How SHIFT works.**
- **What counts as SHIFT:** HOME held (`ui.home_t0`), or KNOB BANK on the SMK-37 (`shift_held()`, ui_input.c:2230).
- **Real combos:** a real combo calls `shift_mark()`, which cancels HOME's tap and the MENU.
- **Anything else:** acts plainly, and HOME's release still fires.
- **No push, no double-press:** the encoders have no push, and there are no double-press gestures.

**Real SHIFT combos** (lit on the map today):

| Combo | Where | Does | Code | On today's map | Use |
|---|---|---|---|---|---|
| SHIFT + SAVE | everywhere | TAKE (playing); FREE TAKE (stopped, notes played since the stop); keep, in FREE TAKE's picker | ui_input.c:2310 | yes, not on SONG | occasional, the core of jamming |
| SHIFT + FX SEL EDIT GLO SEQ ARP | everywhere (EDIT: not NOTES, FEEL, SONG) | lock that layer open (FX locked: latch) | ui_input.c:2358 | "+ BUTTON LOCK", not NOTES, FEEL, SONG | occasional; FX latch frequent live |
| SHIFT + REC | everywhere | REC layer locked: REC SET (clear, click, count-in, level, feel) | same | "+ REC REC SET", not SONG | occasional |
| SHIFT + PRESETS | NOTES, FEEL | RANGE: stretch the selection | ui_input.c:2747 | yes | frequent |
| SHIFT + OCT- / OCT+ | NOTES, FEEL | COPY / PASTE the selection (DRUM: the lane; OCT- again: all lanes) | ui_input.c:2664 | yes | frequent |
| SHIFT + EDIT | NOTES, FEEL | DELETE the selection | ui_input.c:2345 | yes | frequent |
| SHIFT + PRESETS | SONG | BARS: a range of bars | ui_input.c:2748 | yes | occasional |
| SHIFT + OCT- / OCT+ | SONG | COPY the bars / PASTE at the cursor | ui_input.c:2376 | yes | occasional |
| SHIFT + EDIT | SONG | CUT the bars | ui_input.c:2352 | yes | occasional |
| SHIFT + PLAY | SONG | FROM BAR | ui_input.c:2624 | yes | occasional |
| SHIFT + ALGO | SONG | ZOOM the timeline | ui_input.c:2757 | yes | occasional |
| SHIFT + KNOB 3 | SONG | LENGTH a step at a time (BY STEP) | ui_input.c:2817 | yes | rare |

**SHIFT + anything else does its plain job**, then HOME's release fires (the trap in 1.3, point 6):
- ENV, LFO.
- SELECT.
- KNOB 1-4 (KNOB 3 off SONG).
- The piano keys.
- PLAY off SONG.
- ALGO, PRESETS and OCT off NOTES, FEEL and SONG.

**The other modifiers.** These are holds, not SHIFT. Today's map shows three of them; the rest are missing.

| Gesture | Where | Does | On today's map |
|---|---|---|---|
| SAVE held | everywhere | UNDO (then OCT- further back, OCT+ redo, in the undo window) | "HOLD SAVE UNDO", not NOTES, FEEL |
| FX GLO SEL EDIT SEQ ARP held | everywhere | its layer, which shows its own map | "HOLD ONE ITS LAYER", not NOTES, FEEL, SONG |
| layer button held + HOME | everywhere | lock that layer (= SHIFT + button) | no |
| GLO + SELECT | everywhere | tempo (needed with BPM LOCK on) | only on HOME with BPM LOCK on |
| GLO + PLAY | GLO held | RESTART | no (GLO's footer) |
| LFO held + KNOB 1-4 | sound, FX pages, HOME, MIXER | MOMENTARY: values snap back; OCT+ keeps them | **no** |
| step key held + KNOB | NOTES | lock a value on that step | no |
| step key held + EDIT | NOTES | clear that step's locks | no |
| EDIT with REC armed | NOTES | clear the cursor step | "EDIT + REC CLEAR" |
| keys with REC armed | NOTES | write steps (stopped) / record (playing) | "KEYS + REC WRITE" |
| REC held + EDIT | SONG | delete the entry, the rest pulled in | **no** |
| OCT+ held | SONG | INSERT | **no** |
| black key 9 held | DRUM grid | white keys toggle accents | no |
| OCT- + OCT+ | everywhere | octave back to 0 | no |
| HOME tap on HOME | HOME | tracks / scope | no (footer) |

**Same gesture, different meanings.**
- SHIFT + EDIT: DELETE (NOTES, FEEL), CUT (SONG), or lock EDIT's layer (elsewhere).
- SHIFT + OCT±: copy and paste of steps or of bars, or a plain octave.
- SHIFT + PRESETS: RANGE, BARS, or loading a sound.
- "EDIT + REC": an armed-state tap on NOTES, but REC *held* on SONG.

These are kept: each design here shows, on each page, what the gesture means there. That is the point of a page-aware map.

**The SMK-37.**
- KNOB BANK is a second SHIFT. Let go alone, it does nothing: no HOME, no MENU. Its map footer says SHIFT.
- The map renames through a table: K2 SELECT, K3 ALGO, K4 PRESETS, BT SAVE, PARA EDIT, SEQ REC REC, GLOBE GLO.
- Not renamed: + KNOB 3 (should be K7), and OCT± (the SMK prints OCTAVE±).
- The SMK's panel layout is different (design/mockups/smk37_panel.png). This matters for D2.
- The host renderer doesn't build for the SMK today: `-DBOARD_SMK37=1` fails in `ui_input.c:379`. So there are no SMK renders here.

## 4. Designs

All four share one new data model, so each is only a different drawing.
- `shift_map()` returns a job per control (21 controls: the three encoders, OCT±, KNOB 1-4 and the 12 buttons), or none.
- It also marks each job as the page's own or everywhere's.
- **Only real SHIFT combos go in.** That is requirement R2.
- The holds are dealt with separately: see the recommendation.
- The table lives in [patches/](patches/) as `common` code at the top of each patch.

The side-by-side below compares today and the four designs on ENV (nothing of its own), NOTES (4 combos of its own)
and SONG (7 combos of its own):

![Today and the four designs on ENV, NOTES, SONG](img/compare.png)

*Real renders (D4's: composites, see D4). Columns: today, D1, D2, D3 (its first tab), D4. Rows: ENV, NOTES, SONG
playing.*

### D1: Only SHIFT, as a list

**What it is.**
- Gone: the plain controls, the holds and the grid.
- The top lists the page's own combos, one a row: the job first in the larger face, then its control right-aligned. An accent tick marks them.
- At the bottom, always in the same place, two quiet lines give the ones that are the same everywhere: `SAVE: TAKE  REC: REC SET` / `FX SEL EDIT GLO ARP SEQ: LOCK`. They use the footer's own grammar, KEY: JOB.
- A page with nothing of its own says so: `NOTHING OF ITS OWN ON ENV`.
- SAVE's job is what it would do now: TAKE playing, FREE TAKE stopped.

![D1 prototype](img/d1-list.png)

*Real renders, patch [d1.patch](patches/d1.patch). Top: ENV, NOTES, SONG stopped. Bottom: DRUM LANES, FEEL, USER.*

- **Pros**
  - The fewest words of the full-screen designs.
  - Job first answers F1: scan for COPY.
  - The page's own are first and marked (R1).
  - The rows grow, so SONG's 7 fit with the everywhere lines (R4).
  - Says plainly when a page has nothing.
- **Cons**
  - Still replaces the page (R5, F5) and still flashes on the way to MENU (R7). On most pages it is a big, mostly empty screen.
  - The list order is the task's order, not the panel's, so F2 is a read, not a glance.
  - SONG's 7 rows are tight (13 px).
- **Cost:** small. About a day: the table, a new `draw_shift`, and tests.
- **Risks:** low. A page with more than 7 combos would need a smaller face or two columns.

### D2: The panel

**What it is.**
- The controls drawn where they sit on the FM-1:
  - the 12 buttons in their two rows of six (FX SEL ENV LFO EDIT GLO / HOME SAVE ARP SEQ PLAY REC);
  - under them, the left side's SELECT, PRESETS, ALGO, OCT- and OCT+;
  - the knobs under their own cards, when one has a job (SONG's BY STEP under LENGTH).
- Each control shows its name and its SHIFT job.
- Cell styles:
  - the page's own: lit (white);
  - everywhere's: a grey well;
  - nothing: an outline and a dim name;
  - HOME: accent, SHIFT, the key you hold.

![D2 prototype](img/d2-panel.png)

*Real renders, patch [d2.patch](patches/d2.patch). Top: ENV, NOTES, SONG stopped. Bottom: DRUM LANES, FEEL, USER.*

- **Pros**
  - Spatial: F2 and F6 are a glance at where the button is, which is muscle memory (the owner's point 4).
  - Shows what does *nothing* (dim), which today's map can't.
  - Fixed positions: the same cell is in the same place on every page.
- **Cons**
  - 40 px a button leaves 5 letters. DELETE is cut to "DEL…", and REC SET and FROM BAR need two lines.
  - The left encoders can't sit at the left of the buttons as on the unit: the screen is too narrow, so they become a row underneath.
  - The most to read of the four, and mostly dim noise on pages with nothing of their own.
  - Replaces the page (R5) and flashes (R7).
  - The SMK-37 needs a second layout (its buttons are ARP LFO SEL ENV GLO SAVE / HOME EDIT FX SEQ PLAY REC, plus K5-K8 and the extra buttons).
- **Cost:** medium. About 2 days with the SMK layout; more if job words are shortened to fit.
- **Risks:** words that don't fit; and later combos on controls outside the grid (keys, MASTER) have no place.

### D3: Two levels (this page, everywhere)

**What it is.**
- Two tabs; SHIFT + SELECT moves between them. This is a new combo: SELECT under SHIFT does nothing useful today.
- **The page's tab** has everything special to this page: its SHIFT combos (lit) and its own holds (grey). On NOTES: STEP+KNOB LOCK, STEP+EDIT UNLOCK, ARMED KEYS WRITE, ARMED EDIT CLEAR. On SONG: REC + EDIT DELETE, HOLD OCT+ INSERT.
- **EVERYWHERE** has the three everywhere combos and the holds that work on every page: HOLD SAVE UNDO, HOLD GLO.. SHORTCUTS, GLO+SELECT TEMPO, GLO + PLAY RESTART, LFO + KNOB MOMENTARY, OCT- OCT+ OCTAVE 0.
- It opens on the page's tab, or on EVERYWHERE when the page has nothing of its own.
- It keeps today's cell look, so it is the most familiar.

![D3 prototype](img/d3-tabs.png)

*Real renders, patches [d3.patch](patches/d3.patch). The second tab was rendered by defining `SM_LVL 1`: there is
no SHIFT + SELECT in the prototype. Top: NOTES (its tab), NOTES (EVERYWHERE), ENV (opens on EVERYWHERE). Bottom: SONG,
SONG (EVERYWHERE), FEEL.*

- **Pros**
  - Complete: every gesture in section 3 has a home (R4).
  - Lit means "you can do it now, while holding". Grey means "let go first". That fixes the trap's confusion.
  - Relevance first, since the page's tab opens first (R1).
  - A reference without a manual.
- **Cons**
  - The most reading in total.
  - A new combo to learn (SHIFT + SELECT), and SELECT is also tempo when BPM LOCK is off.
  - Replaces the page (R5) and flashes (R7).
  - Holds need a "how" ("ARMED", "STEP+") that is hard to say in 10 letters.
  - On ENV it opens on a screen of nine cells that are the same on every page: today's problem, tidied.
- **Cost:** medium. About 2 days: the table of holds, tabs, SHIFT + SELECT with `shift_mark`, and tests.
- **Risks:** the tab is state that must reset each hold. A combo-of-a-combo (SHIFT + SELECT) must never change tempo or page.

### D4: The page stays; a band says what SHIFT changes

**What it is.**
- SHIFT doesn't replace the page. A band rises over the foot of the graph, in the footer's own grammar (KEY: JOB):
  - the page's own combos, two a row, bright;
  - under a thin line, one quiet row of everywhere's: `SAVE: TAKE  REC: SET  FX GLO..: LOCK`.
- An accent rule on top of the band says "SHIFT is on".
- The header already says SHIFT. The footer keeps `LET GO: MENU` and the page's name.
- On a page with nothing of its own, the band is one row (22 px): the page is almost untouched.

![D4 prototype](img/d4-band.png)

*Composites of real renders: the prototype ([d4.patch](patches/d4.patch)) paints only the band; `tools/overlay.py`
lays it over the same page's render without SHIFT. The firmware would have to keep the page drawn under the band
(see section 7). Top: ENV, NOTES, SONG. Bottom: DRUM LANES, FEEL, MIXER.*

- **Pros**
  - The least reading. One line on most pages (R3, the owner's point 3).
  - The page stays: the selection you are about to COPY, the timeline you are about to CUT (R5, F1, F5).
  - Quiet on the way to MENU: a band, not a full-screen flash (R7, F4).
  - Relevance by size: a page with tricks has a tall band, a page without has a thin one (R1, F3).
  - The same grammar as every footer hint (KEY: JOB), so nothing new to learn (owner's point 4).
  - Complete for SHIFT on every page, SONG included (R4).
  - The SMK needs only the name table.
- **Cons**
  - The page under the band is hidden at the bottom. SONG's band covers about two thirds of the timeline's lanes.
  - Job-after-key (OCT-: COPY) favours "what does this key do?" (F2) over "how do I copy?" (F1). With at most 8 short items, both are a glance.
  - No room for the holds (by design: see the recommendation).
- **Cost:** medium, about 3 days.
  - The band itself is small.
  - Keeping the page drawn and live under it needs a row clip in `cv_blit` and a change in `ui_draw.c`'s SHIFT branch.
  - A cheaper first step: freeze the page as it was when HOME went down, and only paint the band. The LCD keeps the pixels, and the map disappears at the first combo anyway.
- **Risks:**
  - Pages whose graph draws in several canvases must all respect the clip. Check all of them, starting with the scope, the timeline and the mixer.
  - Flicker if a graph redraw and the band race. Draw the band last in the same frame, inside the clip.

### Considered, not built

- **Icon-led cells.** A copy, paste, take or lock glyph instead of a word, in today's grid or on D2's panel.
  - New icons would be needed: there is no COPY, PASTE or TAKE in `ui_icons.h`, and the icon generator needs Pillow, which this machine lacks.
  - At 9-12 px, copy and paste glyphs are easy to confuse, and the owner's complaint is about meaning, not about letters.
  - Worth a second look only on top of D2, where words don't fit.
- **SHIFT on the cards.** The knob cards relabel themselves under SHIFT, so the K3 card reads BY STEP. Only SONG has a knob combo, so this is a detail any design can borrow, not a design.
- **A later map.** Show the map only after MENU's HOLD, or after 600-800 ms. This fixes F4 and the false footer, but makes F1 wait. Any design can take it: see open question 3.
- **The map in MENU** (a HELP tab). Good for the holds in section 3, as a reference. Bad for the moment of need. It goes well with D4: see the recommendation.

### The designs against the requirements

| | D1 list | D2 panel | D3 two tabs | D4 band |
|---|---|---|---|---|
| R1 relevance first | good | fair (lit vs dim) | good | **best** (band size) |
| R2 only SHIFT | yes | yes | no (holds too, marked) | yes |
| R3 little reading | good | poor (21 cells) | poor | **best** |
| R4 complete (SHIFT) | yes | yes (cut words) | yes, and holds | yes |
| R5 keeps the page | no | no | no | **yes** |
| R6 truthful | footer fix needed | footer fix needed | footer fix needed | footer fix needed |
| R7 quiet | no | no | no | **yes** |
| R8 SMK | names | second layout | names | names |
| F1 "how do I copy?" | **best** (job first) | fair | good | good |
| F2 "what does OCT- do here?" | fair | **best** | fair | good |
| Cost | ~1 day | ~2 days | ~2 days | ~3 days (1 if frozen) |

## 5. Recommendation

**Build D4.**
- It is the only design that answers both halves of the owner's complaint. Less reading: one line on most pages, a short band on the busy ones. More relevance: the band's size and brightness are the page's own combos.
- It also keeps the page in view, so you see what you are about to act on.
- It quiets the walk to MENU.
- It speaks the footer's language, so SHIFT becomes "the footer, shifted" instead of a second screen to learn.

Ship it with:

1. **The new table** (`shift_map()` as the prototypes have it): only real SHIFT combos, a job per control, own or everywhere.
   - DESIGN.md's rule "every SHIFT combo on the map" then holds by construction.
   - A test can walk every page and check that every `shift_mark()` path has a job in the table.
2. **A truthful footer:** `LET GO: MENU` only once MENU is armed. Before that, `LET GO: HOME`, or nothing.
3. **No traps.** A control with no SHIFT job does nothing under SHIFT, and still cancels HOME's tap and the MENU. That is: swallow and mark it.
   - Then the map is the whole truth: what's not on it doesn't happen.
   - This changes behaviour: SHIFT + PRESETS no longer loads a sound off NOTES, FEEL and SONG. See open question 1.
4. **The holds live where they act, not on SHIFT's map.**
   - Holding a layer button already shows that layer's own map, so "HOLD ONE / ITS LAYER" is redundant.
   - UNDO is already said by the TAKE and undo boxes (`[SAVE] HOLD TO UNDO`).
   - GLO + SELECT TEMPO and GLO + PLAY RESTART belong on GLO's layer map; RESTART is already in its footer.
   - LFO has no layer, so holding LFO shows nothing today. LFO's MOMENTARY needs a hint while LFO is held, for example a header line `KNOBS: MOMENTARY`.
   - NOTES' step-held gestures and SONG's REC + EDIT and OCT+ held go in those pages' own footers or hint lines.
   - If the owner still wants one place with everything: D3's EVERYWHERE tab as a MENU › HELP page, or as a second level on SHIFT + SELECT (open question 2).
5. **The SMK-37:** names through one table, completing the missing ones (K7 for KNOB 3, OCTAVE- / OCTAVE+).
6. **Clean-up:**
   - Remove the dead SONG branch (`ui_layer.c:1472-1476`).
   - Update DESIGN.md's combo table and SMK37.md:211.

**Why not the others.**
- D1 is the right *content* and the safe fallback, but it hides the page for a three-line message.
- D2 is the most elegant idea for experts, but 240 px can't hold 21 controls' names and jobs, and the SMK needs its own drawing.
- D3 is complete but rebuilds the reference the owner found too much to read. Its value is as a second level, not as the map.

**A staged path:**
1. D4 with a frozen page (about 1 day) to try on the unit.
2. Then the live page under the band.
3. Then the behaviour fixes (2, 3) once the owner has felt it.

## 6. Open questions for the owner

1. **Swallow non-combos under SHIFT?**
   - Today SHIFT + PRESETS loads a sound on ENV, and SHIFT + ALGO picks a track, and then the MENU opens.
   - Should a control with no SHIFT job do nothing, so the map is the whole truth? Recommended: yes.
   - Or should it act plainly and just not open MENU?
2. **Where do the holds go?**
   - Spread over the layer maps, footers and boxes as in the recommendation?
   - Or also gathered in one reference: D3's EVERYWHERE as a MENU › HELP tab, or as a SHIFT + SELECT second level?
3. **When should the map appear?** At 250 ms (today), at MENU's HOLD (400 ms), or later? A later band is quieter for MENU trips (F4) but makes a beginner wait.
4. **Key first or job first in the band?** `OCT-: COPY` (the footer's grammar, as prototyped) or `COPY: OCT-`, which finds the job first (D1)?
5. **SAVE's word:** TAKE playing and FREE TAKE stopped, as prototyped (what it would do now)? Or always TAKE?
6. **Lock wording:** `FX GLO..: LOCK` lists the buttons. Is "LOCK" clear enough, or should it be `KEEP OPEN`? (A word, not an overhaul.)
7. **SONG's band covers most of the timeline.** Acceptable while HOME is held, or should SONG's band be two columns of short words (BARS COPY PASTE CUT / FROM BAR ZOOM BY STEP) without the keys, relying on the panel?
8. **Same gesture, different meaning** (SHIFT + EDIT: DELETE, CUT or LOCK). The map now says it per page. Is that enough, or should EDIT's lock move so SHIFT + EDIT always means "remove"?

## 7. Implementation sketch

Files and functions (for D4, the recommendation):

| Where | What | Effort |
|---|---|---|
| `firmware/src/ui_layer.c` `shift_map()` | the table: a job per control (21), own or everywhere; one name table per board (FM-1, SMK) instead of the string rewrite | 0.5 day |
| `firmware/src/ui_layer.c` `draw_shift()` | the band: own combos two a row, the everywhere row, the accent rule; the footer as now but truthful | 0.5 day |
| `firmware/src/ui_draw.c` (the `ui.layer \|\| ui.shift` branch, ~line 1410) | under SHIFT: draw the page as normal (header, cards, graph), then the band. Step 1: skip the graph (frozen), paint the band once | 0.5 day (frozen) / 1 day (live) |
| `firmware/src/gfx.c` `cv_blit`, `cv_blit_from` | a screen-row clip (`cv_clip_y`): rows at or below the band's top are not sent while SHIFT is held | 0.5 day, plus a check of every graph |
| `firmware/src/ui_input.c` | footer truth: expose `home_long` or the hold time to the map. Non-combos under SHIFT: `shift_mark()` and swallow (open question 1) | 0.5-1 day |
| `firmware/src/ui_layer.c` layer maps, page footers | the holds where they act: GLO's TEMPO and RESTART, LFO's MOMENTARY, SONG's REC + EDIT and OCT+ held, NOTES' step + knob | 0.5-1 day |
| `DESIGN.md`, `SMK37.md` | the combo table as the code; the map's rule | 0.25 day |

**About 3-4 days in all.** D1 instead: about 1 day plus the behaviour fixes.

**Tests to update.**
- **`tests/ui_test.c:8505-8526`** (U5 A1) reads `m[0].job == "SOUND"`, `m[9]` TAKE, `m[6]` RANGE and so on from the old 12 cells. Rewrite it against the table:
  - `job[C_SAVE] == "TAKE"`;
  - on NOTES, `job[C_OCTM] == "COPY"`, own;
  - on ENV, no own jobs.
  - Add: the footer doesn't say LET GO: MENU before HOLD.
- **`tests/ui_test.c:9599`** ("(2.5) SONG's SHIFT map") checks the dead branch's `+ PLAY FROM HERE` and `+ EDIT CLEAR`, which the timeline (`SKIFF_TL` 1) doesn't show. Rewrite it for FROM BAR and CUT, or drop it with the dead branch.
- **`tests/smk_ui_test.c:829`**: the SMK names (K4 RANGE, K7 BY STEP, OCTAVE-).
- **New:** a walk over every page with each control pressed under SHIFT. Every `shift_mark()` path must have a job in the table, and every job must have one. This makes "every combo on the map" a test, not a rule.
- **`tests/ui_render.c`:**
  - the SHIFT scenes (`S_SHIFT_ENV/STEP/HOME/SONG`) need the page drawn under the band. The renderer must draw the page, then set `ui.shift`, then draw again;
  - fix the stale comment at line 1253 (`+ PLAY FROM HERE, + EDIT CLEAR`).
- **`tests/ui_golden.txt`:** the four `SKIFF_shift_*` hashes and every `shift_<engine>_<page>` picture the library writes will change. Regenerate.
- **`tools/screens/numbers.tsv`:** the SHIFT states keep their numbers.

**Applying a prototype:**
- `git apply research/07-firmware/design/shift-map/patches/d4.patch` (or d1, d2, d3), then `python3 tools/screens/library.py`.
- The patches are against ux/research at 7a98bf9 and change only `firmware/src/ui_layer.c`.
- They drop the SMK name block, and they will break the `shift_map` tests above, which use the old cell array.
- d3.patch draws the page's tab. Add `#define SM_LVL 1` before it for EVERYWHERE.

## 8. How the pictures were made

- **The current renders:** `python3 tools/screens/library.py` writes build/screens/ppm/. This needs build/gen, the generated headers; they were copied from the main checkout, and the palette and pixel-font headers were checked to regenerate identically.
- **Each prototype:** its patch was applied, library.py run again, and the SHIFT renders kept (build/design/<d>/). Then the code was restored.
- **[tools/sheet.py](tools/sheet.py):** makes the PNG sheets (2x, no Pillow; it uses library.py's `rppm` and `write_png`). Example: `python3 tools/sheet.py build/design/d1 out.png --cols 3 shift_analog_env shift_analog_notes`. An id may be `DIR:id` to mix folders.
- **[tools/overlay.py](tools/overlay.py):** D4's composites. It takes the header, cards, band and footer from the SHIFT render, and the graph above the band from the page's render.
- **[img/home-hold-timeline.svg](img/home-hold-timeline.svg):** drawn by hand from the code.

Not done in this version:
- No SMK-37 renders: the host renderer doesn't compile with `BOARD_SMK37`.
- No icon mockups: they need new icon art and Pillow.
- D4's live page under the band is not prototyped. The pictures are composites.
- D3's SHIFT + SELECT is not wired: its second tab is a compile-time switch.
