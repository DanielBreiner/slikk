# Action cards: a design document (first version, 2026-12-05)

Topic from [to-rethink.md](../../to-rethink.md) ("Action cards") and the UI review
([ui-review-2026-12.md](../../ui-review-2026-12.md), P9 and P10). Written while the owner was away, for the owner to
review and then pick up with us. Nothing here is in the firmware: the prototypes are patches, and the firmware and
tests in this branch are unchanged.

**How to read the pictures.** Every picture says what it is:
- *Real render* is the firmware as it is today (this branch, `ux/research` at 7a98bf9), drawn by the host renderer
  (`tests/ui_render.c`, through `tools/screens/library.py`).
- *Real render, prototype* is the firmware with one of the patches in this folder applied, drawn the same way.
  These are real screens of working code, not paintings, but the code is quick prototype code.
- *Drawing* is a diagram written by hand (the flows, in Mermaid).

Each sheet is read left to right, top to bottom. The screens are shown at 2x.

## Contents

1. [Summary](#1-summary)
2. [Every action page and card today](#2-every-action-page-and-card-today)
3. [The problem](#3-the-problem)
4. [How actions are used today (flows)](#4-how-actions-are-used-today)
5. [Limits any design must live with](#5-limits-any-design-must-live-with)
6. [Rules shared by every design](#6-rules-shared-by-every-design)
7. [Design A: the card names its object](#7-design-a-the-card-names-its-object)
8. [Design B: one action strip](#8-design-b-one-action-strip)
9. [Design C: buttons, and the graph shows what happens](#9-design-c-buttons-and-the-graph-shows-what-happens)
10. [Design D: an action menu](#10-design-d-an-action-menu)
11. [Side by side](#11-side-by-side)
12. [Recommendation](#12-recommendation)
13. [Open questions for the owner](#13-open-questions-for-the-owner)
14. [Implementation sketch](#14-implementation-sketch)
15. [Files in this folder, and how to make the pictures again](#15-files-in-this-folder)

## 1. Summary

On the action pages a card's value is the key that runs it ("OCT+"), or "--" when the action is not picked. The card
never says what the action will work on. Six pages work this way, and between them they use four different ways to
pick an action and four different looks for "picked".

Four designs were prototyped in the firmware and rendered on every action page:

- **A, object cards.** The card keeps its verb as the label. Its value names what the verb works on ("LOAD / MY BASS",
  "SPLIT / AT 0.631", "DELETE / 3 UNUSED"). A picked card is outlined. The key is only in the footer. A variant,
  **A2**, names the object only on the picked card.
- **B, action strip.** The action cards merge into one wide tile. Its first line lists the page's verbs, with the
  picked one inverted; its second line says the whole action ("OVER U04 MY BASS"). One knob steps through the verbs.
- **C, buttons with a preview.** Action cards become buttons that show only the verb. The page's graph shows what
  will happen: a tag on the list row ("DELETE", "LOAD ONTO T1"), a dashed marker where SPLIT cuts, pattern tiles
  outlined in red when they will go.
- **D, action menu.** There are no action cards. OCT+ opens a short list of what can be done to the picked thing;
  a knob moves through it and OCT+ runs it.

**Recommendation: A2, with C's graph previews later on SLICES and PATTERNS.** It fixes the review's complaint where
it happens, keeps every knob where it is, and changes no input code. Every action page follows one rule. See
[section 12](#12-recommendation).

## 2. Every action page and card today

"Action page" means a page where `act_cols()` (ui.c) is not 0. OCT+ runs the picked action there, and OCT- cancels
it or goes HOME. There are six, and they show actions in four different ways:

| Page (library no.) | Knobs | The action cards | How an action is picked | What the card shows |
|---|---|---|---|---|
| SAVE › USER (8.2) | SLOT, LOAD, DELETE, SAVE | K2 LOAD, K3 DELETE (one detent further: NAME), K4 SAVE | Turn the card's knob right; turn it left to drop the pick. K3 is a two-step ladder. SAVE is picked when the page opens (`ui.act = 4`, ui.c:926) | "--" when not picked; "OCT+" when picked (theme colour if ready, dim if not) |
| SAVE › PROJECT (8.4) | SLOT, DELETE, LOAD, SAVE | K2 DELETE (→ NAME), K3 LOAD → NEW → CLEAR SONG → CLEAR TRACKS (an empty slot starts at NEW), K4 SAVE | As USER. K3 is a four-step ladder, and its label changes on every step | "--" or "OCT+"; on CLEAR SONG and CLEAR TRACKS the card says "CLEAR / SONG" in the accent colour |
| SAVE › PATTERNS (8.3) | PATTERN, LENGTH, USED, ACTION | K4 ACTION, whose values are DELETE, CLEAR, UNUSED | Always picked (`act_col()` returns 4). K4 chooses the verb | The verb as a value ("UNUSED" means "delete the unused ones"); theme colour if ready, dim if not |
| EDIT › SLICES (6.34, SLICE tracks) | SLICE, POS, SPLIT, JOIN | K3 SPLIT, K4 JOIN | Turn right to pick, left to drop | "--" or "OCT+" |
| SEQ › AUTOMATION (10.4) | top row: ROW, PLAY, (none), CLEAR. A record's row: ROW, STEP, PARAM, VALUE | top row: K4 CLEAR. A record: K4 turned below the lowest value becomes DELETE | Top row: turn right to pick. Records: OCT+ always acts (ADD, LOCK ↔ AUTO); K4 below its lowest value turns into DELETE | "--" or "OCT+"; DELETE shows "OCT+" in the accent colour. The K4 label changes (VALUE, AUTO, LOCK, DELETE) |
| SEQ › SONG (10.5) | ENTRY, PATTERN, LENGTH, SONG | none. The verbs are values in K2's list: after the patterns come NEW, COPY, COPY+, CLEAR, SOUND, NO SOUND (only those that apply) | K2's value is the pick. With no pick, OCT+ plays the entry | The verb as K2's value ("COPY"); the footer says the whole action ("OCT+: COPY F TO H AT 6TH") |

Code: `act_cols`, `act_col`, `act_name`, `bank_act_name`, `song_act_name`, `proj_k3`, `act_ready` (ui.c 2517–2690);
`draw_act_column`, `foot_hint`, the action branch of `draw_foot`, and the cards of each page in `draw_columns`
(ui_draw.c); `draw_column_blocks` (ui_blocks.c) draws every card; `act_do` and the knob code (ui_input.c 1617–1650 and
1747–1865); `ev_oct` and `ev_knob` (ui_events.c); `slice_act` (ui_slice.c).

Other places where a key runs an action, outside this topic but they should use the same words:
MENU's action rows (CALIBRATION, ABOUT, MIDI LEARN start and LEARN CLEAR, RESET SETTINGS: OCT+ runs them), the SEQ
TOOLS layer (keys run CLEAR, REVERSE, SHIFT, RANDOM, COOK, EUCLID…), the EDIT layer's RESET SOUND, PERFORM's scene
store, the FREE TAKE picker (OCT+ KEEP, OCT- DROP), SONG's INSERT (OCT+ PUT IN, OCT- CANCEL), MIDI LEARN (OCT+ DONE),
the undo box (OCT- UNDO, OCT+ REDO) and the NAME screen. The SHIFT map advertises "OCT+ / DO IT" on every action page
(ui_layer.c:1449).

Destructive actions open the dialog that the review's P10 made into one template (ui_blocks.c `draw_confirm_blocks`).
It shows the question "VERB OBJECT?", then up to three rows saying what goes or stays, then either "hold SAVE: undo" or
"can't be undone" in red. Its buttons are CANCEL (OCT-) and the verb (OCT+).

## 3. The problem

### 3.1 The pages as they are

![Real render. USER: nothing picked; LOAD picked; K3 one detent past DELETE (NAME); an empty slot with SAVE picked. PROJECT: DELETE picked; LOAD; NEW; CLEAR TRACKS](img/current-1-user-project.png)

*Real render (today).* Top row, SAVE › USER: nothing picked, LOAD picked, NAME (one detent past DELETE), and an empty
slot U05 with SAVE picked. Bottom row, SAVE › PROJECT on slot B "DEMO SONG": DELETE, LOAD, NEW and CLEAR TRACKS
picked.

![Real render. PATTERNS: ACTION DELETE, CLEAR, UNUSED. SLICES: nothing picked, SPLIT, JOIN](img/current-2-patterns-slices.png)

*Real render (today).* Top row, SAVE › PATTERNS with K4 ACTION on DELETE (pattern W), CLEAR (pattern U, which 4
entries use) and UNUSED. Bottom row, EDIT › SLICES on a user sample, slice 3 of 8: nothing picked, SPLIT picked, JOIN
picked.

![Real render. AUTOMATION: the top row with CLEAR picked; a record (OCT+ AUTO); K4 below its lowest (DELETE). SONG: no pick (PLAY); COPY; CLEAR](img/current-3-automation-song.png)

*Real render (today).* Top row, SEQ › AUTOMATION: its own top row with CLEAR picked; a record selected (OCT+ turns
the LOCK into AUTO); K4 turned below its lowest value (DELETE). Bottom row, SEQ › SONG: no pick (OCT+ plays the 3rd
entry), K2 on COPY, K2 on CLEAR.

![Real render. The dialogs: OVERWRITE U07, DELETE U07, DELETE PATTERN W, CLEAR ALL TRACKS, CLEAR T4 AUTOMATION, CLEAR 3RD ENTRY](img/current-4-dialogs.png)

*Real render (today).* The dialogs these actions open (P10's template): OVERWRITE U07?, DELETE U07?, DELETE
PATTERN W?, CLEAR ALL TRACKS?, CLEAR T4 AUTOMATION?, CLEAR 3RD ENTRY?.

![Real render. Just after a knob was turned: the tile is filled with the accent](img/current-5-just-turned.png)

*Real render (today).* Just after a knob is turned, its card is filled with the accent colour for a moment: SLICES
(POS turned, SPLIT picked), PROJECT (K3 on CLEAR SONG), PATTERNS (ACTION), SONG (PATTERN on COPY). This is a
fifth look a picked action can have, but it lasts only a moment.

### 3.2 What is wrong

1. **The value is an instruction or a placeholder.** A picked action card says "OCT+", the key, and an unpicked one
   says "--". Neither is a value. The review's P9 called this "instructions shown as values". On USER, three of the
   four cards say "--" most of the time.
2. **What the action works on is not on the card, and sometimes not on the screen at all.** LOAD does not say what
   it loads; you have to read the list row. SPLIT cuts the slice at its middle (`slc_man_split`), not at POS, and no
   part of the screen says so. (The example in to-rethink.md, "AT 0.513 S", is POS, which is the slice's start.
   The cut would really be at 0.631 s.) JOIN merges the slice into the one before it, and the screen does not say
   that either. On SONG the object is only in the footer ("COPY F TO H AT 6TH"), and the card says "COPY+".
3. **Four ways to pick an action:**
   - one knob for each verb, turned right to pick it (USER, PROJECT K2 and K4, SLICES, AUTOMATION's CLEAR);
   - one knob that steps through a ladder of verbs, its label changing as it goes (USER K3: DELETE → NAME; PROJECT
     K2: DELETE → NAME; PROJECT K3: LOAD → NEW → CLEAR SONG → CLEAR TRACKS);
   - a verb as a value that is always picked (PATTERNS' ACTION);
   - verbs mixed into a value list (SONG's PATTERN: COPY, NEW, CLEAR, SOUND among the pattern numbers;
     AUTOMATION's VALUE, which turns into DELETE below its lowest value).

   AUTOMATION's records and SONG's PLAY add a fifth case, where OCT+ does the default with no card at all.
4. **Five looks for "picked":** "OCT+" in the theme colour (USER), "OCT+" in the accent (AUTOMATION's DELETE), the
   object in the accent with no key (PROJECT's CLEAR SONG), a verb that is always shown (PATTERNS), and the accent
   tile, which lasts only while the knob was just turned. "Not ready" is a dim "OCT+" or a dim verb.
5. **Verbs are hidden.** NAME is one detent past DELETE and is shown nowhere until you get there. On PROJECT, the K3
   card is labelled LOAD, and turning it further turns it into a destructive CLEAR TRACKS.
6. **The footer repeats the card and is cut short.** "OCT+: SAVE" sits under a card that says "OCT+". The footer
   line runs out of room: "OCT+: CLEAR TRACKS  OCT-" and "OCT+: DELETE 3 UNUSED  OCT-" lose OCT-'s word (see the
   renders above).
7. **The words don't line up.** PATTERNS' card says UNUSED (an adjective) while its footer says DELETE 3 UNUSED.
   SONG's card says COPY+ while its footer says COPY F TO V AT 6TH. The footer's "CLEAR U" sits under a card that
   says CLEAR. PROJECT's slot is "2" on the SLOT card but "B" in the list and the badge (the review noted this too:
   "slot named three ways").

These pages all do the same job: turn a knob to choose, press OCT+ to run. They should look alike, and the card should
say what will happen.

## 4. How actions are used today

*Drawing.* The flow every action page shares (ui_input.c, the action branch of the main loop and `act_do`). The
OCT LEDs follow it: OCT- is lit, and OCT+ breathes while the picked action would do something (`act_ready`).

```mermaid
flowchart LR
  P["Action page<br>nothing picked<br>cards: --<br>footer: OCT- HOME"] -->|"turn an action knob right"| A["Picked<br>card: OCT+<br>footer: OCT+ VERB · OCT- CANCEL<br>OCT+ LED breathes if ready"]
  A -->|"turn that knob left"| P
  A -->|"OCT-"| P
  P -->|"OCT-"| H["HOME"]
  A -->|"OCT+, can't now"| R["refusal in the header<br>STOP TO SAVE, NOTHING TO DELETE…"]
  A -->|"OCT+, harmless"| D["done; a message<br>(a LOAD stays picked)"]
  A -->|"OCT+, loses data"| Q["dialog: VERB OBJECT?<br>what goes · undo or not"]
  Q -->|"OCT+"| D
  Q -->|"OCT-"| P
```

*Drawing.* Saving a sound, the action used most often (USER opens with SAVE already picked):

```mermaid
flowchart LR
  S["tap SAVE<br>USER, SAVE picked"] -->|"KNOB 1: a slot"| S
  S -->|"OCT+, slot empty"| N["NAME screen"]
  S -->|"OCT+, slot used"| O["OVERWRITE U04?"]
  O -->|"OCT+"| N
  N -->|"OCT+"| K["SAVED"]
  S -->|"OCT+ while playing"| X["STOP TO SAVE"]
```

*Drawing.* The ladders: one knob, several verbs, and the label changes on each step (PROJECT K3; USER K3 and PROJECT K2
are the same with DELETE → NAME):

```mermaid
flowchart LR
  z["K3: LOAD / --<br>(not picked)"] -->|right| l["LOAD / OCT+"] -->|right| n["NEW / OCT+"] -->|right| s["CLEAR / SONG"] -->|right| t["CLEAR / TRACKS"]
  t -->|left| s -->|left| n -->|left| l -->|left| z
```

*Drawing.* The two SEQ pages, where verbs and values share a knob:

```mermaid
flowchart TB
  subgraph SONG["SEQ › SONG"]
    e["K1 ENTRY"] --> p["K2 PATTERN: 01 … 64, REST,<br>then NEW · COPY · COPY+ · CLEAR · SOUND · NO SOUND"]
    p -->|"no pick: OCT+"| play["PLAY the entry"]
    p -->|"a pattern: OCT+"| set["SET 07"]
    p -->|"a verb: OCT+"| verb["COPY F TO H · NEW V · CLEAR → dialog"]
  end
  subgraph AUTO["SEQ › AUTOMATION"]
    r["K1 ROW"] -->|"top row, K4 right"| c["CLEAR → dialog"]
    r -->|"+ ADD LOCK: OCT+"| add["ADD"]
    r -->|"a record: OCT+"| tog["LOCK ↔ AUTO"]
    r -->|"a record, K4 below its lowest"| del["DELETE: OCT+"]
  end
```

Why this matters: these pages handle the user's data (sounds, projects, patterns, slices, automation, the song).
Several actions can't be undone (DELETE U04, DELETE PROJECT, CLEAR TRACKS, DELETE PATTERN). Before pressing a key that
loses data, the user should be able to read what will happen. And six pages that do the same job should look the same,
so learning one teaches the others.

## 5. Limits any design must live with

- **The card.** 57 × 44 px, four across (`CARD_X`, ui.c). It has a label line in S (about 9 capitals) and a value line
  in M (about 7 capitals; it falls back to S, about 10, then cuts with "…"). A unit in S can sit at the right end of
  the value line (that is how "3 UNUSED" fits in design A).
- **The keys.** Four knobs (detents left and right), OCT- and OCT+. Their LEDs: OCT- lit, OCT+ breathing when ready.
  No touch.
- **The footer** is one line of 224 px, shared with the page's title and its position ("2/4").
- **The hot tile.** Turning a knob fills its card with the accent colour for a moment (`ui.hot_col`). The review's
  P1 says the accent already means too many things.
- **Flash writes happen only while stopped.** So "ready" depends on the transport, and the user must see that.
- **The dialog template** (P10) stays as it is. It asks the question; the card's verb should be the same word as the
  dialog's button.
- **Code size.** The firmware has a size budget (tests/target_budget.py). Strings like "SPLIT AT 0.631 S" cost bytes.

## 6. Rules shared by every design

Whichever design is picked, these rules apply. Each follows from the problems above.

1. **The card's verb, the footer's verb and the dialog's button are the same word.** The words are P10's: DELETE
   removes a thing from its slot or list, CLEAR empties its content and keeps the slot, RESET puts it back to the
   default, NEW makes an empty one, plus LOAD, SAVE, NAME, SPLIT, JOIN, COPY, ADD, PLAY. SAVE over a used slot
   asks "OVERWRITE U04?", which is the effect rather than a new verb (open question 6).
2. **A card value is never a key and never an instruction.** The key appears only in the footer (and on the dialog's
   buttons).
3. **The object is named as the rest of the UI names it:** a sound by its name ("MY BASS"), a slot by its label
   ("U05", "SLOT C"), a pattern by its letter ("W"), an entry by its ordinal ("3RD"), a slice by its number.
4. **Dim means "would do nothing now"** (P6): playing for a flash write, an empty slot to LOAD, the first slice to JOIN.
5. **Picked has one look** on every page.
6. **The footer says what OCT- does** in words that fit ("OCT- CANCEL", "OCT- HOME"). When the line is short of room,
   the page title gives way first, not OCT-'s word.

## 7. Design A: the card names its object

**Idea.** Keep everything the knobs do. Change only what the cards show:
- **label** = the verb (as now; on a ladder the label still changes);
- **value** = what the verb works on, in the colour for "read, not turned" (MID), or DIM when there is nothing to
  work on;
- **picked** = the card is outlined, 2 px, in the accent colour while OCT+ would act, in DIM while it would not. The
  value turns bright. No "OCT+".
- **footer**: unchanged ("OCT+ SPLIT · OCT- CANCEL").

On SONG, a verb picked on K2 takes the label, and its object becomes the value ("COPY / F TO H", "NEW / V",
"CLEAR / 3RD"). PATTERNS' ACTION card becomes the verb ("DELETE / W", "CLEAR / U", "DELETE / 3 UNUSED").

| Page | Card values in A |
|---|---|
| USER | LOAD / MY BASS · DELETE / MY BASS (NAME / MY BASS) · SAVE / U04 (an empty slot: U05; LOAD and DELETE dim "--") |
| PROJECT | DELETE / DEMO SONG · LOAD / DEMO SONG, NEW / EMPTY, CLEAR / SONG, CLEAR / TRACKS · SAVE / SLOT B |
| PATTERNS | DELETE / W · CLEAR / U · DELETE / 3 UNUSED |
| SLICES | SPLIT / AT 0.631 (the slice's middle) · JOIN / WITH 2 (the first slice: dim "--") |
| AUTOMATION | CLEAR / ALL 6 · DELETE / LOCK 07 |
| SONG | COPY / F TO H · NEW / V · CLEAR / 3RD · SOUND / STRINGS |

![Real render, prototype A](img/design-a-object-cards.png)

*Real render, prototype A* (`design-a-object-cards.patch`, `AC_DESIGN 1`). USER with LOAD, SAVE and DELETE picked;
PROJECT with CLEAR TRACKS; PATTERNS with DELETE 3 UNUSED; SLICES with SPLIT; AUTOMATION with CLEAR; SONG with COPY.

![Real render, prototype A, more states](img/design-a-more.png)

*Real render, prototype A, more states:* USER with nothing picked; an empty slot (LOAD and DELETE dim); PROJECT LOAD;
PROJECT NEW; PATTERNS CLEAR U; SLICES JOIN; AUTOMATION DELETE; SONG NEW.

**Variant A2: only the picked card names its object.** In A, the unpicked cards repeat the object: on USER, "MY BASS"
appears on the list, on LOAD and on DELETE. A2 leaves an unpicked action card with its verb alone (DIM when it would
do nothing). Only the picked card gets the object and the outline, so there is one thing to read.

![Real render, prototype A2](img/design-a2-armed-only.png)

*Real render, prototype A2* (the same patch, `AC_DESIGN 5`), the same eight states as A.

**With the dialog and the footer.** Nothing changes in the dialog. The card's verb is the dialog's OCT+ button, and
the card's object is the question's object ("DELETE / MY BASS" → "DELETE U04?" with "MY BASS" under it). The footer
could drop its verb, since the card says it, but keeping it costs nothing and helps on SONG. The SHIFT map's
"OCT+ / DO IT" stays.

**Pros**
- It fixes P9's complaint exactly where it appears, and every page follows the same rule.
- Knobs, ladders, `act_do` and the tests' input sequences do not change. Muscle memory stays.
- Unpicked actions show what they would work on, so the page is readable before a knob is turned (A). A2 is calmer.
- SPLIT and JOIN finally say where they cut and what they merge.
- It is cheap: one function that names the object, one new look for a card, and a few branches.

**Cons**
- The verbs stay hidden on the ladders (NAME, CLEAR SONG, CLEAR TRACKS). The label still changes as the knob turns.
- The card is small. Names are cut ("DEMO S…" in A), and "AT 0.631" sits at the edge.
- In A, the same object repeats across cards on USER and PROJECT.
- The accent outline is one more use of the accent (P1). It differs from the filled hot tile, but it is the same
  colour.
- SONG's K2 changes its label from PATTERN to COPY or NEW while turning. The review dislikes this on AUTOMATION
  (labels that change).

**Cost.** About 1 day: `ac_obj` (≈ 90 lines), the armed look (≈ 10 lines in ui_blocks.c), branches in five card
places, the UI golden, the manual. **Risks:** small. The object strings must stay in step with what `act_do` really
does (SPLIT's middle, JOIN's target); a test can check that.

## 8. Design B: one action strip

**Idea.** The page's action cards merge into one wide tile, the strip. Its first line lists all the page's verbs, with
the picked one inverted. Its second line names the whole action ("OVER U04 MY BASS", "AT 0.631 S", "3 PATTERNS NOTHING
USES"). One knob (the rightmost) steps through the verbs, and one verb is always picked (USER starts on SAVE as
today). The strip is outlined in the accent when OCT+ would act. The value cards stay where they are. OCT- always
goes HOME, because there is nothing to drop.

| Page | Strip over | Verbs |
|---|---|---|
| USER | K2–K4 | LOAD · SAVE · NAME · DELETE |
| PROJECT | K2–K4 | LOAD · NEW · SAVE · NAME · DELETE · CLEAR SONG · CLEAR TRACKS (a window that scrolls) |
| PATTERNS | K2–K4 (LENGTH and USED move into the sentence) | DELETE · CLEAR · DELETE UNUSED |
| SLICES | K3–K4 | SPLIT · JOIN |
| AUTOMATION (top row) | K3–K4 | CLEAR |
| AUTOMATION (records), SONG | no strip: four value cards are in use. The footer keeps the sentence | |

![Real render, prototype B](img/design-b-action-strip.png)

*Real render, prototype B* (`design-b-action-strip.patch`, `AC_DESIGN 2`), the same eight states as A.

![Real render, prototype B, more states](img/design-b-more.png)

*Real render, prototype B, more states:* USER with nothing picked (shown as SAVE, the page's default); NAME; PROJECT
LOAD; PROJECT NEW (the verbs scroll, "<" marks more to the left); PATTERNS DELETE; SLICES JOIN; and AUTOMATION and
SONG unchanged.

**With the dialog and the footer.** The strip's sentence is the dialog's question without the "?". The footer could
shrink to "OCT+ · OCT- HOME", or drop the hint altogether, because the strip says it.

**Pros**
- Every verb is visible: NAME and CLEAR TRACKS are no longer hidden.
- There is room for a real sentence, so names aren't cut.
- One knob, one model, and the label doesn't change (the strip shows the list).
- PATTERNS already works this way (an always-picked ACTION knob), so B generalises what exists.

**Cons**
- It moves knobs: on USER, SAVE is K4 turned to SAVE instead of K4 itself, and LOAD is two detents left of it. That
  changes the knob code, `act_do`, the SHIFT map, the manual and the tests' input sequences.
- One verb is always picked, so OCT+ always does something. A careless OCT+ after a turn could DELETE; the dialogs
  guard against that, but NAME and LOAD have no dialog when the project hasn't changed.
- It doesn't cover AUTOMATION's records or SONG, where all four knobs hold values. Those two keep the footer
  sentence, so it is not quite "one design for every page".
- The verb line uses small text; seven verbs on PROJECT need a scrolling window.
- It breaks the four-card grid that every other page has.

**Cost.** 2–3 days: a new strip drawing (≈ 60 lines), new knob code for five pages, `act_do` reading the strip's
verb, ui_test's ACTIONS section rewritten, the SHIFT map, the manual. **Risks:** the change in muscle memory; a
destructive verb one detent from a harmless one.

## 9. Design C: buttons, and the graph shows what happens

**Idea.** Action cards become buttons: the verb alone, centred, inside a rounded frame (two words go on two lines).
A picked button is filled with the accent while OCT+ would act, and outlined in DIM while it would not. The object is
shown where it already lives, on the page's graph:
- **USER, PROJECT:** a tag at the end of the selected row: "LOAD ONTO T1", "SAVE OVER", "SAVE HERE", "NAME", or
  "DELETE" / "CLEAR TRACKS" in red.
- **SLICES:** SPLIT draws a dashed marker labelled NEW where the cut will be; JOIN crosses out, in red, the marker
  that will go.
- **PATTERNS:** each tile that will go (or be cleared) is outlined in red; DELETE UNUSED outlines all of them.
- **AUTOMATION:** each record that will go is struck through in red.
- **SONG:** not prototyped. The timeline could show COPY's target as a ghost clip and CLEAR's entry struck through
  (open question 4). Until then the footer keeps the sentence.

![Real render, prototype C](img/design-c-buttons-preview.png)

*Real render, prototype C* (`design-c-buttons-preview.patch`, `AC_DESIGN 3`), the same eight states as A.

![Real render, prototype C, more states](img/design-c-more.png)

*Real render, prototype C, more states:* USER with nothing picked (four quiet buttons); SAVE HERE on an empty slot;
PROJECT DELETE; PATTERNS DELETE W; PATTERNS CLEAR U; SLICES JOIN (the marker that goes, crossed out); AUTOMATION
DELETE (the record struck through); SONG CLEAR (no preview yet).

**With the dialog and the footer.** The red preview is the dialog's "what goes" row, shown before asking. The dialog
stays, since it is the last check. The footer is unchanged.

**Pros**
- It shows the result rather than describing it. SPLIT's cut point and the patterns that DELETE UNUSED removes are
  much clearer drawn than written.
- The buttons say clearly "this is an action, not a value". Unpicked buttons are calm.
- Knobs and input code are unchanged (like A).
- Red previews warn before the dialog does.

**Cons**
- Every graph needs its own preview code. SONG's timeline would be the hardest, and it is not done.
- The filled accent button looks exactly like the hot tile (the knob just turned). P1 gets worse, not better.
- Hidden verbs on the ladders stay hidden (as in A).
- Two places to look: the verb on the card, the object on the graph.
- Each new action page needs its own preview drawing.

**Cost.** 2 days for the five prototyped pages, plus 1–2 for SONG. **Risks:** the previews must match what
`act_do` does exactly. A wrong red outline is worse than none.

## 10. Design D: an action menu

**Idea.** No action cards. The cards show only values; freed cards are quiet, empty tiles (P14). OCT+ opens a small
menu over the graph. Its title is the picked thing ("U04 MY BASS", "SLICE 3", "3RD ENTRY"), and its rows are what can
be done to it, written in full ("LOAD ONTO T1", "SAVE OVER IT", "SPLIT AT 0.631 S", "DELETE 3 UNUSED"). Destructive
rows are red. A knob moves through it, OCT+ runs the row (destructive ones still open the dialog), and OCT- closes it.
The footer says "OCT+ ACTIONS · OCT- HOME" when the menu is closed, and "OCT+ VERB · OCT- CLOSE" when it is open.
On SONG the K2 list holds patterns only, and the verbs move to the menu (PLAY first).

![Real render, prototype D](img/design-d-action-menu.png)

*Real render, prototype D* (`design-d-action-menu.patch`, `AC_DESIGN 4`), the same eight states as A, each with its
menu open on the matching row.

![Real render, prototype D, more states](img/design-d-more.png)

*Real render, prototype D, more states:* USER closed ("OCT+ ACTIONS"); an empty slot's menu (SAVE HERE); PROJECT's
seven actions; PATTERNS; SLICES closed; SLICES JOIN; AUTOMATION closed; SONG CLEAR.

**With the dialog and the footer.** Menu, then dialog: a destructive action needs OCT+, choose, OCT+, OCT+. The
dialog could be folded into the menu (a second OCT+ on a red row asks inside the menu), but that would split P10's
template into two.

**Pros**
- One model everywhere, including SONG and AUTOMATION's records, and including MENU's action rows if wanted.
- Every verb is visible with its whole object, and there is room for long names.
- Any number of verbs fits (PROJECT has seven).
- It frees K2–K4 on USER and PROJECT for information (the stored sound's engine, the project's date or size…).

**Cons**
- It is slower. Saving a sound becomes SAVE, OCT+ (menu), OCT+ (SAVE), the NAME screen, OCT+. Deleting is four
  presses.
- It hides the graph (the list, the waveform) while open, and that is what you are acting on.
- The knob that moves the menu has to be chosen (PRESETS? any?), and that is a new convention.
- The biggest change to input code, tests and manual; muscle memory is lost on every action page.
- Freed cards stay empty unless more design work finds something for them.

**Cost.** 3–4 days: the menu (≈ 120 lines), new input state, every page's verbs as a list, SONG's K2 list cut
down, the tests rewritten, the manual. **Risks:** speed complaints from users who save often; the overlay and the
dialog stacked.

## 11. Side by side

![Real render: SLICES with SPLIT picked, today and in A, B, C, D](img/compare-slices-split.png)

*Real render, today then prototypes A, B, C, D:* SLICES, slice 3, SPLIT picked.

![Real render: USER with DELETE picked, today and in A, B, C, D](img/compare-user-delete.png)

*Real render, today then A, B, C, D:* USER, U04 MY BASS, DELETE picked.

![Real render: PATTERNS DELETE UNUSED, today and in A, B, C, D](img/compare-pool-unused.png)

*Real render, today then A, B, C, D:* PATTERNS, DELETE UNUSED.

![Real render: PROJECT CLEAR TRACKS, today and in A, B, C, D](img/compare-proj-clear.png)

*Real render, today then A, B, C, D:* PROJECT, K3 on CLEAR TRACKS.

| | A / A2 object cards | B action strip | C buttons + preview | D action menu |
|---|---|---|---|---|
| Says what it works on | on the card | in a sentence | on the graph | in the menu |
| No key as a value | yes | yes | yes | yes |
| Covers every page (incl. SONG, AUTOMATION's records) | yes | no (footer for two) | partly (SONG not drawn) | yes |
| Hidden verbs shown (NAME, CLEAR TRACKS) | no | yes | no | yes |
| Knobs unchanged | yes | no | yes | no |
| Key presses for SAVE / DELETE | same | same, after turning to it | same | +1 |
| Adds to the accent's meanings (P1) | an outline | an outline | a fill, the same as the hot tile | no |
| Code | ≈ 150 lines | ≈ 250 + input | ≈ 200 + per page | ≈ 300 + input |
| Effort | 1 day | 2–3 days | 2 days (+1–2 SONG) | 3–4 days |

## 12. Recommendation

**Ship A2 as the one design for every action page. Then add C's graph previews where the object is a place on the
screen (SLICES and PATTERNS first).**

Why:
1. **It answers the question asked.** The owner's note (to-rethink.md) is A, almost word for word: "name what the
   action works on ... the key only in the footer". The prototype shows it works on all six pages, SONG and
   AUTOMATION's records included, which B can't cover.
2. **No input changes.** Knob mapping, `act_do`, ladders, LEDs, the dialogs and the tests' key sequences stay as they
   are. Users lose no muscle memory, and the change is rendering only, so it is easy to review and to revert.
3. **A2 rather than A.** One outlined card that names its object is easier to read than three cards repeating
   "MY BASS". Unpicked cards that show their verb only, dimmed when they would do nothing, follow P6 ("dim = no
   effect now") and remove every "--" placeholder.
4. **C's previews where words fail.** "AT 0.631" is correct but abstract; a dashed NEW marker on the waveform is
   obvious. The same goes for the red outlines of the patterns DELETE UNUSED removes. These can come after A2 and
   don't conflict with it, as long as they use an outline or red and not the hot tile's fill.
5. **B and D are kept as fallbacks** if the hidden verbs (NAME, CLEAR TRACKS) turn out to matter more than muscle
   memory. Open question 1 asks the owner. If it does, B is the better of the two for speed, and D for coverage.

Together with A2, fix the words (section 6): PATTERNS' card says the verb ("DELETE / 3 UNUSED", no more "UNUSED" as a
value), SONG's says "COPY / F AT 6TH" rather than "COPY+", PROJECT's SLOT card says "B", and the footer never cuts
OCT-'s word.

## 13. Open questions for the owner

1. **Hidden verbs.** Is it acceptable that NAME stays one detent past DELETE (USER K3, PROJECT K2), and CLEAR SONG /
   CLEAR TRACKS past NEW on PROJECT K3? If not, A2 could add a small mark after the label (for example "DELETE ›")
   on a knob that has more verbs, or the verbs could be spread differently (NAME on SAVE's knob, one detent left?).
   Or this is the reason to choose B.
2. **The picked look.** A 2 px accent outline (prototype), or another mark that is not the accent, given P1 (white
   and the accent mean too much)? The answer should match whatever P1's decision gives the "one active thing".
3. **Unpicked cards: object (A) or verb only (A2)?** The prototype shows both.
4. **SPLIT's cut.** SPLIT cuts at the slice's middle. Should it cut at a point you can move (a third knob value),
   which is what "AT 0.513 S" in to-rethink.md seemed to expect? That changes what SPLIT does, not only how it looks.
5. **SONG's label changes.** In A, SONG's K2 label becomes COPY, NEW, CLEAR while a verb is picked. Keep that, or
   keep "PATTERN" as the label and write "COPY F→H" as the value?
6. **SAVE vs OVERWRITE.** The card says SAVE and the dialog's button says OVERWRITE. Keep both words (the dialog names
   the effect), or make the card say "SAVE OVER" on a used slot?
7. **The footer.** Once the card says the verb and the object, should the footer drop the verb ("OCT+ · OCT- CANCEL")
   to make room for OCT-'s word and the page position?
8. **The other action places** (MENU rows, SEQ TOOLS, FREE TAKE, INSERT, MIDI LEARN): bring their words in line in
   the same change, or later?

## 14. Implementation sketch

For the recommendation (A2, then C's previews on SLICES and PATTERNS). The prototype patch
`design-a-object-cards.patch` is a working starting point, but it is quick code (a compile switch, two looks) and
should be rewritten, not merged.

**Files and functions**
- `firmware/src/ui.c`
  - `act_obj(c, buf)` (the prototype's `ac_obj`): the object of column c's action as the page names it. Next to
    `act_name`, so the verb and object stay together. Pages: USER, PROJECT, PATTERNS, SLICES, AUTOMATION (top row and
    a record's DELETE), and SONG through `song_act_name` (split into verb and object).
  - The card's value kinds: add `VR_ARMED` and `VR_ARMED_OFF`, plus `card_armed` next to `card_warn`.
  - `act_name` for PATTERNS: the verb ("DELETE", "CLEAR"); `bank_act_name` keeps the footer's long form.
- `firmware/src/ui_draw.c`
  - `draw_act_column`: label = verb; value = `act_obj` when picked (A2: empty otherwise); kind ARMED, ARMED_OFF, MID
    or DIM. Drop `[OCT+]`.
  - `draw_column`: map the new kinds to colours and to the cache key (the prototype's changes).
  - `draw_columns`: PROJECT K3's CLEAR branch, PATTERNS' ACTION card, AUTOMATION's DELETE card, and SONG's PATTERN
    card all go through `draw_act_column` (or the same look).
  - `draw_foot` / `foot_hint`: give OCT-'s word priority over the page title (`foot_hint_r`), so "OCT-" alone never
    shows.
- `firmware/src/ui_blocks.c` `draw_column_blocks`: the armed outline (as `card_warn`'s, in the chosen colour).
- Later, C's previews: `ui_graph.c` `graph_slices` (dashed NEW marker, crossed-out marker) and `graph_bank` (red
  outlines). The prototype's code in `design-c-buttons-preview.patch` shows the drawing.
- `firmware/src/ui_slice.c`: nothing, unless question 4 changes SPLIT.
- `firmware/src/ui_layer.c` SHIFT map: "OCT+ / DO IT" stays (the SHIFT map overhaul will decide its words).

**Tests to update**
- `tests/ui_golden.txt`: every action page's state changes: 8.2.x, 8.3.x, 8.4.x, 6.34.x, 10.4.x, 10.5.x (about 60
  states). Regenerate and review the renders.
- `tests/ui_test.c`, the ACTIONS section (≈ lines 924–990): it checks `foot_hint` strings ("OCT+ DELETE", "OCT- HOME"),
  `act_col()` and the LEDs. These stay valid under A2. Add checks that `act_obj` names the right thing: SPLIT's point
  equals the split `slice_act` makes, JOIN's target is the slice before, DELETE UNUSED's count equals what
  `pool_clear_unused` removes.
- `tests/ui_render.c`: add the steady-state scenes from `scenes.patch` (`scene_ac_*`) to the library, so every
  action page has a "nothing just turned" state; number them in `tools/screens/numbers.tsv`.
- The text lint (the `GFX_HOOK` checks in the renderer): object strings must fit the card. Names are free text and
  get "…"; others must fit.
- `tests/target_budget.py`: check the size (the prototype adds roughly 0.5–1 KB).

**Docs.** README.md (the manual): the lines on action pages ("On action pages and in dialogs, OCT+ does it…"),
SAVE › PATTERNS' ACTION, SEQ › SONG's picks, and saving a sound.

**Effort.** A2 about 1 day including golden and tests; C's two previews about 1 more day.

## 15. Files in this folder

| File | What |
|---|---|
| `README.md` | this document |
| `img/current-*.png` | real renders of today's action pages, dialogs and the hot tile |
| `img/design-*.png` | real renders of the four prototypes (A, A2, B, C, D), eight states each, plus "more" sheets |
| `img/compare-*.png` | one state, today and in A, B, C, D |
| `scenes.patch` | `tests/ui_render.c`: 24 scenes `scene_ac_*`, every action page in its steady states (nothing just turned) |
| `design-a-object-cards.patch` | A and A2, behind `AC_DESIGN` 1 and 5 (ui.c, ui_draw.c, ui_blocks.c) |
| `design-b-action-strip.patch` | B, `AC_DESIGN 2`, applies on top of A's patch |
| `design-c-buttons-preview.patch` | C, `AC_DESIGN 3`, on top of B's (ui_draw.c, ui_graph.c) |
| `design-d-action-menu.patch` | D, `AC_DESIGN 4`, on top of C's |
| `sheet.py` | makes the contact sheets from PPM renders |

The prototype patches are drawing-only: the knobs and keys still work as today, and each scene sets the state a
design would show (for example "menu open" in D is the state where an action is picked).

**To make the pictures again** (from the repo root, on `ux/research` at 7a98bf9; `build/gen` must exist, from a
firmware build or copied from one):

```sh
git apply research/07-firmware/design/action-cards/scenes.patch
for p in a-object-cards b-action-strip c-buttons-preview d-action-menu; do
  git apply research/07-firmware/design/action-cards/design-$p.patch; done
# pick a design: edit "#define AC_DESIGN 0" in firmware/src/ui.c (0 today, 1 A, 5 A2, 2 B, 3 C, 4 D), then
python3 tools/screens/library.py          # renders build/screens/ppm/SKIFF_scene_ac_*.ppm
mkdir -p build/design/a && cp build/screens/ppm/SKIFF_scene_ac_* build/design/a/
python3 research/07-firmware/design/action-cards/sheet.py out.png 4 build/design/a:scene_ac_user_load ...
git checkout -- firmware tests tools/screens/numbers.tsv   # afterwards
```

With `AC_DESIGN 0` the patched firmware renders every scene the same as without the patches (checked: all 24
`scene_ac_*` renders are identical).
