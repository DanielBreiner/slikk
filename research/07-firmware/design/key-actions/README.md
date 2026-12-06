# The keys as buttons: drawing them where they are (design, first version, rounds 2 to 5, 2026-12-05)

**Status: implemented in the firmware (2026-12-05).** Round 5 as approved, with the owner's answers to R5-1..R5-5
and the R2 rules: the key map widget (`firmware/src/ui_keys.c`), the DRUM grid, NAME's keypad (two groups of six,
F3..A#3 and F4..A#4), FX GLO SEL EDIT SEQ TOOLS, SHIFT's map (D2's panel and a strip), MENU on SHIFT + F#5, DELETE
COPY PASTE on SHIFT + G5 E5 F5, the R2.5 LED grammar. Not done: EDIT's black keys on a melodic track (R2's
operator / glide / voice) have no job yet. REC SET unchanged. The `-DKA=` prototypes below stay as the record.

A new pattern for every screen where the piano keys act as buttons. The owner's request: *"Right now it is not
clear at all which key does what: the screen just says 'C' or 'F' and you have to find the key yourself. The worst
case is the keyboard for typing a project's name."* The owner likes the SHIFT map's design D2, "the panel"
([../shift-map/README.md](../shift-map/README.md)), because its cells follow the unit's physical layout. The SHIFT
map is likely to be rebuilt on the pattern found here. The owner approved moving actions to other keys where that
makes the layout clearer.

This document is about the **FM-1**: its 27 keys (F3..G5) and its 14 buttons. The SMK-37 gets one short closing
section (section 11).

**In short.**
- Today the keys act as buttons on 12 kinds of screen. The screen names them four different ways: a letter ("F"),
  a black key's name ("F#"), a pill with no name at all, or a word in the footer ("WHITE:", "KEYS:"). None of them
  shows *where* the key is. Letters repeat: "F" is F3, F4 and F5.
- The fix is to **draw the keys as keys**: black keys in a row above white keys, offset by half a key, each with its
  job. The eye then maps the screen to the hand the way it does with a real keyboard.
- Four concepts were prototyped in the firmware and rendered with the real renderer:
  - **K1, the strip:** the whole keyboard to scale. 240 px / 16 white keys = 15 px a key.
  - **K2, the halves:** two rows of 8 white keys, each under its black keys, with room for 3 letters. This is D2's
    idea applied to the keys.
  - **K3, the zoom:** only the keys in use, or one octave when a job repeats in every octave.
  - **K4, named keys:** today's cells with the octave in the name ("F3", "F4").
- **Recommendation:** one "key map" widget with three sizes: **K2** for maps of actions, **K1** where the keys are a
  row of steps or slots, **K3** for small maps. Add four rules: one grammar of key states, fixed home positions, a
  clear "keys are buttons now" signal, and footers that point at the drawing. K4 is not recommended.
- The SHIFT map: D2's panel with a K1 keyboard row under it. That makes it one picture of the whole unit.
- **Round 2** (section R2, the owner's feedback): **one keyboard map** built on the labels printed on the black keys.
  OP1..OP6 = the six tracks, MONO / POLY = ◀ ▶, the unlabelled 11th key = HOLD FOR MORE (and SHIFT + it = MENU),
  G5 = DELETE. Letting go of HOME never opens MENU. SHIFT + a layer button always LOCKS; DELETE, COPY, PASTE move to
  SHIFT + G5, E5, F5. The LEDs say the same as the screen, and breath marks only the one key to press next.
- **Round 3** (section R3, show more with less): fold the drawn keyboard **at F, one octave a row**, so every row has
  the same shape; draw only the keys with a job; drop the printed-label row; **tap again** (T9) for NAME's letters;
  EDIT shows all 14 engines in two octave rows with its sound row back; the DRUM grid keeps its lane names with a
  keyboard at the grid's own pitch under it. This replaces round 1's sizes and K2.
- **Round 4** (section R4, the owner's notes per screen): NAME is a **phone keypad** on three groups of three keys;
  EDIT and REC are **keys over lists** (tap again down the list); speakers and numbers are back on every MUTE and
  SOLO; the **printed labels** are on every map in a 3 x 5 pixel font; the DRUM grid is round 2's strip with the lane
  names. **Before / after of every changed screen: [compare/](compare/README.md).**
- **Round 5** (section R5, the owner's notes on round 4): NAME is **all keypad**, full height, with SPACE, the mode and
  DELETE as its bottom row; in EDIT and SEL **a key's list is one button**; INIT SOUND is its own button; FX and GLO
  put every word on **one baseline** under a fixed box for the icon or number; SEL gets the scale back as groups;
  SEQ TOOLS puts CLEAR on G5 and SHIFT on MONO / POLY. REC SET stays as today (its own design document).

Contents: [1 Today](#1-today-where-the-keys-are-buttons) · [2 Problems](#2-the-problems) ·
[3 How it is used](#3-how-it-is-used) · [4 Rules for every design](#4-rules-for-every-design) ·
[5 Concepts](#5-the-concepts) · [R2 Round 2](#r2-round-2-the-owners-feedback) · [R3 Round 3](#r3-round-3-show-more-with-less) · [R4 Round 4](#r4-round-4-the-owners-notes-per-screen) · [R5 Round 5](#r5-round-5-all-in-on-the-keypad-one-button-per-key) · [Before / after](compare/README.md) · [6 Comparison](#6-comparison) · [7 Recommendation](#7-recommendation) ·
[8 Open questions](#8-open-questions-for-the-owner) · [9 Implementation](#9-implementation-plan) ·
[10 Bugs found](#10-bugs-and-oddities-found-on-the-way) · [11 SMK-37](#11-the-smk-37-an-afterthought) ·
[12 Files](#12-files-and-how-to-reproduce)

**Picture labels.** Every picture is one of three kinds:
- **Real render, firmware today:** the screen library's renderer (`tests/ui_render.c`) on the code as it is (ux/research
  at deb6eeb). Shown at 2x.
- **Real render, prototype:** the same renderer with [patches/key-actions.patch](patches/key-actions.patch) applied,
  compiled with `-DKA=1..8` to pick the concept (5 = round 2, 6 = round 3, 7 = round 4, 8 = round 5). These are the real fonts, colours and pixels of the 240x240 screen.
- **Drawing:** an SVG made by hand (from code, [tools/drawings.py](tools/drawings.py)). It explains an idea. It is not a
  screen.

---

## 1. Today: where the keys are buttons

### 1.1 The keyboard

![The screen is the keyboard](img/drawing-screen-is-keyboard.svg)

*Drawing. The FM-1's 27 keys, F3..G5: 16 white keys and 11 black keys. On the unit all keys are the same colour. The
black keys are a separate row of pads above the white ones, in groups of 3 (F# G# A#) and 2 (C# D#). The screen sits
above the keys. One lucky fact: the screen is 240 px wide and there are 16 white keys, so **15 px a white key** puts the
keyboard on the screen to scale.*

Two more facts from the code that every design can use:
- **Every key has an LED** (`ui_input.c` `key_leds`). On a map, a key with a job breathes or is lit, and a key with
  no job is dark. The screen and the LEDs can tell the same story.
- **The keys never play while they are buttons.** In a layer, NAME and the DRUM grid, `seq.c` `keyboard_block` makes
  every key silent, including the keys with no job (section 2, problem 6).

### 1.2 Inventory

Read from `ui_input.c`, `ui_layer.c`, `ui_name.c`, `ui_tools.c`, `ui_draw.c`, `ui_graph.c` and `seq.c`. A key's
"place" is its index among the keys of its colour: white 0..15 (F3..G5), black 0..10 (F#3..F#5).

| Screen | Keys used | What they do | How the screen names the keys | LEDs |
|---|---|---|---|---|
| **NAME** (SAVE > USER, PROJECT) | all 27 | white: letter groups AB CD .. 0-. (tap again: the next letter); black, by name in every octave: F# ◀, G# SPACE, A# ▶, C# DELETE, D# ABC/123 | 16 pills of letters, no key names; 5 cells "F# G# A# C# D#" | all lit, the cycling key breathes |
| **FX** (FX held / latched) | white F3..E5, black F#3..F#4 | 14 effects while held; MUTE T1..T6 (hold: cut) | 2 rows of 7 cells, letters "F G A B C D E" **twice**; "F#".."F#" | can: breathe, held: lit; black: lit when sounding |
| **GLO SET** | white F3..G4, black F#3..F#4 | SOLO T1..T6 while held, ALL, FILL, TAP; MUTE T1..T6 | letters F..D, then E, F, G; "F#".."F#" | breathe / lit |
| **SEL SET** (scale) | all 27 | ROOT = the key's note name, in any octave | "KEYS: ROOT" and a 4x4 grid of **scale names**, which no key picks | root lit, scale breathes |
| **EDIT SET** | white F3..F5; black F#3..A#4 on a DRUM track | 14 engines, INIT; lane MUTE 1..8 | engine tiles 4 a row, **no key names**; "KEYS: ENGINE" | current lit, others breathe |
| **SEQ TOOLS** | white F3..E5 (some); black F#3..A#4 on a DRUM track | CLEAR, REVERSE, SHIFT ◀ ▶, RANDOM, COOK, EUCLID, x2, /2 (+ BEAT and 4 lane tools on DRUM); lane select | letters "F G A B / C D E F / G A B C", repeated | tools breathe, lane lit |
| **REC SET** (SHIFT + REC) | white F3, G3, A3, B3 | CLEAR (hold), CLICK, COUNT-IN, CLICK LVL | rows "F CLEAR", "G CLICK", "A COUNT-IN", "B CLK LVL" | lit when on, else breathe |
| **PERFORM** (ARP held) | white F3..G5, black F#3..F#4 | entry 1..16 of the track, or scene 1..16 (SAVE + white: store); MUTE T1..T6 | cells numbered 1..16 in the rows; footer "WHITE: PATTERN / BLACK: MUTE" | current lit, kept breathe |
| **DRUM grid** (NOTES on a DRUM track) | white F3..G5; black all 11 | steps 1..16 of the page; lanes 1..8 (and they play), **C#5 ACC held, D#5 / F#5 page** | "KEYS: STEPS"; lanes by name; **ACC and the page keys are never named** | hits lit, beats at mid level |
| **NOTES** (melodic) | all | play **and** pick the notes in the selection; with REC: write | "KEYS: PICK" / "KEYS: WRITE"; SHIFT map "KEYS + REC WRITE" | the cursor step's notes |
| **SLICES** | all | play and select the slice played | nothing | the selected slice's keys |
| **SHIFT map** (HOME held) | none (the keys play) | — | cells "KEYS / NOTES", "KEYS / PICK", "KEYS + REC / WRITE" | — |
| Calibration, SCREEN OFF | any | cancel; wake (the press is swallowed) | "ANY KEY: CANCEL"; nothing | — |

Everywhere else (menus, dialogs, SONG, the TAKE picker) the keys play notes, and only OCT- / OCT+ act.

### 1.3 How it looks today

![NAME today](img/today-name.png)

*Real render, firmware today. NAME (15.1.1, 15.1.2, 15.1.3): the white keys are two rows of 8 pills with no key names.
The black keys are five cells, "F# G# A# C# D#", that stand for 11 keys.*

![The layers today](img/today-layers.png)

*Real render, firmware today. Top: FX (12.1.1), GLO (12.2.2), SEL (12.3.2), EDIT (12.4.1). Bottom: SEQ TOOLS (12.5.1),
SEQ TOOLS on a DRUM track (12.5.2), REC SET (12.6.2), PERFORM scenes (12.7.2).*

![The DRUM grid, NOTES and SHIFT today](img/today-notes.png)

*Real render, firmware today. The DRUM grid (10.1.4) and a step held (10.1.19): "KEYS: STEPS", lanes by name, no word for
ACC or the page keys. NOTES (10.1.23): "KEYS" is a keycap word, and the footer's second hint is cut ("SHIFT + EDIT:…").
SHIFT's map on NOTES (10.1.2): "KEYS / PICK", "KEYS + REC / WRITE".*

![Footers today](img/today-footers.png)

*Real render, firmware today, the footers only. NAME, FX, GLO, SEL / EDIT, SEQ, the DRUM grid, PERFORM. Keys are named
as "KEYS", "WHITE", "BLACK", or not at all (GLO).*

## 2. The problems

1. **No screen shows where a key is.** "F" is a letter, not a place. The player has to count keys from the left. On
   FX the second row starts again at "F", so "F" is F3 *and* F4 (and on SEQ TOOLS also F4, the EUCLID key, while F3 is
   CLEAR).
2. **The black keys are the hardest.** A black key's name ("C#") is a music word. On the FM-1 the black keys are pads
   with no printing, all the same colour as the white ones. "G#" asks the player to know that G# is the middle key of
   the group of three.
3. **NAME is the worst case.** The player types with 27 keys on a screen that shows 16 pills and 5 cells:
   - The pills are in two rows of 8, but the keys are one row of 16. Nothing says that the second row starts at G4.
   - The 5 black-key cells stand for 11 keys: each function repeats in every octave. That rule is not shown.
   - The cells have the same shape for white and black keys, so the black/white geometry is lost.
4. **Four ways to name a key.** Letter, black-key name, nothing (pills, EDIT tiles, PERFORM numbers), or a footer word.
   Even layers with the same job differ: FX's footer says "WHITE: EFFECTS", GLO's says nothing about its keys.
5. **Things that look like keys but are not.** SEL SET draws 16 scale tiles in a grid of white-key cells. No key
   picks a scale: the keys set the ROOT, KNOB 2 picks the scale.
6. **Silent dead keys.** In a layer every key with no job is swallowed with no sound and no message: on GLO 12 of the
   27 keys, on REC SET 23. The LEDs are dark, but the screen doesn't show those keys at all.
7. **Hidden keys.** The DRUM grid's ACC (C#5) and page keys (D#5, F#5) are never named. You learn them from the manual.
8. **The pairs don't line up.** On GLO a track's SOLO and MUTE should sit together. T1..T3 do (F3 / F#3 ..), but T4's
   SOLO is B3 while its MUTE is C#4, and T6's SOLO is D4 while its MUTE is F#4.
9. **No visible "the keys are buttons now".** The header changes (FX HOLD, GLO SET), but nothing on screen says "the
   keys don't play notes now". Only the LEDs do, and only if you look down.

## 3. How it is used

**Flows.**

| # | Flow | What the player does | The question they have today |
|---|---|---|---|
| F1 | **Naming a project** | SAVE, PROJECT, OCT+; types LIVE 2026 | "Which key is IJK? Where is DELETE? Which black key is G#?" |
| F2 | **Editing drums** | NOTES on a DRUM track; picks a lane with a black key, toggles steps with white keys, holds ACC | "Which black key is the clap? Where is accent? How do I get to steps 17..32?" |
| F3 | **A live effect** | holds FX, holds a white key for a filter sweep, taps a black key to mute T2 | "Is LPF the 5th key or the 12th? Which black key is track 4?" (no time to count) |
| F4 | **Picking an engine** | holds EDIT, presses the key of FM6 | "Which key is FM6?" (the tiles have no key names) |
| F5 | **Solo and mute on GLO** | holds GLO, holds T4's solo | "T4's mute is C#4, its solo B3?" |
| F6 | **Setting the click** | SHIFT + REC, taps G3 | "Is G the second key?" |
| F7 | **Learning SHIFT** | holds HOME | "What do the keys do now?" |

**What the player needs** (the designs are judged on these):
- **N1 Where:** see at a glance which physical key does a job, without counting or knowing note names.
- **N2 What:** read the job on the key itself, not in a legend elsewhere.
- **N3 Mode:** know whether the keys play notes or act as buttons right now.
- **N4 Dead keys:** see which keys do nothing (and are silent).
- **N5 Same job, same key:** a key that means BACK, DELETE, or "track 3" on one screen means it on the others.
- **N6 Fits:** 240 px wide, the layer's knob cards stay, the footer stays.
- **N7 One grammar:** one way to draw a key's state (has a job, is on, is the active one), shared with D2's panel.

## 4. Rules for every design

These rules hold whichever drawing is picked. They are as important as the drawing.

### 4.1 Keys are drawn as keys

- Black keys sit in a row **above** the white keys, **centred on the gap** between their two white keys, as on the
  unit. The gaps B-C and E-F have no black key, so the groups of 3 and 2 show up by themselves. They are the
  landmarks the hand already knows.
- Left on the screen is left on the keyboard. Always.
- Black and white keys are **not** drawn black and white. On the FM-1 they are the same colour, and on this UI white
  fill already means "selected". The row tells them apart.

### 4.2 One grammar of states (shared with D2's panel)

| State | Looks like | Means | Example |
|---|---|---|---|
| DEAD | an outline, empty | no job here; the key does nothing and is silent | GLO's A4..G5 |
| IDLE | a SURF tile (RAISE on a SURF panel), the word in TEXT | a job you can do | a tool, a letter group |
| ON | THEME fill, INK word | a state that is on | a hit, a muted track, the cycling letters |
| HOT | ACCENT fill | the one active thing | the selected lane, the root, the effect held now |
| DIM | a tile, the word DIM | a job that can't be done now | TAP with an external clock |

ACCENT stays "the one active thing". At most one key is HOT, except that keys held together are all HOT. The LEDs
follow the same states: DEAD dark, IDLE breathing, ON and HOT lit. That is close to today's LED rules
(`ui_input.c` `layer_leds`).

### 4.3 Keys play notes, or they are buttons: the screen says which

- **When the keys are buttons, the key map is on screen.** If no key map is drawn, the keys play notes. The drawing is
  the signal. No extra word is needed.
- When the keys play notes, nothing is drawn. A footer may say what playing does when it is special
  ("KEYS: PICK" on NOTES).
- Keys outside the map are DEAD outlines, so the player sees that they are silent, not broken.

### 4.4 OCT- and OCT+ while the keys are buttons

- They keep today's rule: **OCT- is BACK, CANCEL or UNDO; OCT+ is OK, DO IT or KEEP.** They never shift the octave
  while the keys are buttons. (Today FX lets them shift the octave, which changes nothing the player can hear in the
  layer; see the open questions.)
- On the unit OCT- and OCT+ sit above-left of the keyboard. The footer keeps naming them as keycaps, as today.

### 4.5 Home positions: the same key for the same job

![Home positions](img/drawing-home-positions.svg)

*Drawing. A proposal. Most of it already holds by accident; the rule makes it a promise.*

> **Round 2 revises this** (section R2.2): ◀ ▶ move to C#5 D#5 (printed MONO POLY), HOLD moves to F#5 (no label),
> and G5 becomes DELETE.

- **Black keys 1..6 (F#3 G#3 A#3 C#4 D#4 F#4) are the six tracks.** FX, GLO and PERFORM already mute there.
- **Black keys 1..8 (F#3..A#4) are the lanes on a DRUM track.** The grid, EDIT and SEQ TOOLS already pick or mute
  lanes there.
- **White keys are the page's content, left to right:** steps, letters, effects, scenes, engines, tools.
- **C#5 is a "hold for the second meaning" key** (the grid's ACC today).
- **D#5 and F#5 are ◀ and ▶** (the grid's page keys today).
- **A small map starts at F3**, the left end, so the zoom (K3) always shows the left end.

**Moving actions to better keys** (the owner approved this). Examples, cheapest first:
1. **GLO: pair each track's SOLO with its MUTE.** SOLO T*n* goes on the white key left of MUTE T*n*'s black key:
   F3 G3 A3 / C4 D4 / F4. ALL, FILL and TAP move to G4 A4 B4. Then a track is a column of two keys. Rendered below
   (K2, "moved").
2. **NAME's cursor on the home ◀ ▶ too.** Keep the per-octave black keys (they are good: the nearest DELETE is always
   near the hand), but also show D#5 / F#5 as ◀ ▶ like every other screen. Optionally swap C# and D#, so that DELETE
   is the right key of the group of two, where backspace is on a computer.
3. **PERFORM and the DRUM grid** already follow the rule (white keys 1..16, black keys tracks or lanes).
4. **SEQ TOOLS on a DRUM track:** keep it. The black keys pick the lane and the white keys' tools act on that lane.
   The rule doesn't need everything to move.

### 4.6 Footers and messages

- The footer **points at the drawing**: "WHITE: EFFECTS", "BLACK: MUTE", "C#5 HELD: ACCENT". The key map shows where.
- In messages and hints that appear with no key map on screen (for example "[REC] WRITE STEPS" on NOTES), name the
  **job**, not the key letter.
- "KEYS:" keeps meaning "the keys as a whole" ("KEYS: PICK").
- Never a single letter for a key ("F"). If a key must be named in text, use its full name with the octave ("C#5").

## 5. The concepts

Every concept draws the same data: a job and a state for each of the 27 keys (`ka[27]` in the prototype,
`firmware/src/ui_keys.c` in the patch). Only the drawing differs. So the screens could mix them.

### K1. The strip: the whole keyboard to scale

**What it is.** The 16 white keys at 15 px each (14 px tile, 1 px gap): the screen's width *is* the keyboard. The black
keys are 13 px tiles in a row above, centred on their gaps. Each key carries a short word, an icon (12 px), or letters
stacked top to bottom. It goes at the **bottom of the panel**, because the keys are below the screen.

![NAME: today, K1, K2, K3; and 123 mode](img/name-concepts.png)

*Real renders. Top: NAME today (15.1.2), **K1**, **K2**. Bottom: **K3**, then the 123 mode in K1 and K2.*

![The DRUM grid: today, K1, K4](img/drum-concepts.png)

*Real renders. The DRUM grid (10.1.4): today, **K1**, **K4**. In K1 each step's column stands right over its white
key. The lanes' names move onto the black keys that pick them (BD on F#3 .. CB on A#4). ACC (the accent icon) and the
page arrows show on C#5, D#5 and F#5. The selected lane's hits are lit on the white keys, as their LEDs are.*

![FX: today, K1, K2, K4](img/fx-concepts.png)

*Real renders. FX held, REPEAT 1/16 and LPF held, track 2 cut (12.1.2): today, **K1**, **K2**, **K4**. In K1 the panel above
the strip says what is on ("REPEAT 1/16 + LOW-PASS").*

- **Pros**
  - Exact: key *n* on the screen is key *n* under the hand. N1 is a glance.
  - The DRUM grid becomes "the steps over their keys": the best answer for F2. PERFORM's 16 slots would work the same
    way.
  - Small (60..80 px tall). The panel keeps room for a graph or a readout.
  - The DEAD keys show at once (N4).
- **Cons**
  - 14 px per key: one letter, or two narrow ones, or an icon. Words are stacked ("D/O/W/N") or cut. FX's words
    don't fit: you need the icons.
  - NAME's stacked groups are readable but unusual.
  - The DRUM grid loses its lane names at the left. The rows are named by the black keys, so you read the row's
    name by its order, not beside it.
  - Icons are only 12 px. Some FX icons exist only at 24 px.
- **Cost:** about 1 day for the widget, then about half a day per screen.
- **Risk:** low. Dense pages (SONG under SHIFT) have little height left for it.

### K2. The halves: D2's panel for the keys

**What it is.** The keyboard in two bands, each a row of black keys over a row of white keys. The left half is
F3..F4, the right half is G4..G5. White keys are 26 px wide, 28 px apart, and the black keys are 24 px wide. That
leaves room for **3 letters or a 16 px icon**. F#4 sits between the halves, at the right end of the first band. This is
D2's idea (draw the controls as they sit) applied to the keys. The two rows of 8 also match today's NAME pills, so NAME
keeps its shape and gains the black keys over them.

![GLO: today, K1, K2, K2 with the pairs moved](img/glo-concepts.png)

*Real renders. GLO held, T3 soloed, T2 muted (12.2.2): today, **K1**, **K2**, **K2 with SOLO moved next to MUTE**
(`-DKA_GLO_MOVE=1`). In K2 the misalignment shows at once: T4's solo (B3) is not under T4's mute (C#4). Moved, each
track is a pair, and the B3 and E4 gaps line up with the keyboard's own gaps.*

- **Pros**
  - Words fit: "IJK", "DEL", "123", "LPF", "REV", "ALL", "TAP". Most jobs need no icon.
  - It reads like D2's panel. Both use tiles in the layout of the hardware, so the SHIFT map and the layers would
    share one look.
  - Black keys are clearly between white keys. NAME's 11 black keys show their 5 jobs in place: ◀ ␣ ▶ over
    AB CD EF, ⌫ 123 over IJK LM. The rule "the same in every octave" becomes visible without being said.
  - NAME's change is small: the pills stay, the black keys move above them.
- **Cons**
  - The fold: the player must learn that the second band continues the first. The bands are aligned and the black
    key F#4 sits at the end of band 1, but it is still a fold.
  - Uses most of the panel (about 120 px). There is no room for a graph under it: fine for layers and NAME, wrong for
    the DRUM grid.
  - A map that uses only the left half (GLO, REC) leaves a band of DEAD outlines. That is honest, but noisy.
- **Cost:** about 1 day for the widget, then half a day per screen.
- **Risk:** low.

### K3. The zoom: only the keys in use, or one octave

**What it is.** Two cases:
- **Few keys:** draw just the span in use, as wide as the screen. REC SET uses F3..B3, so four keys 57 px wide, with
  the job and the value over each. A locator line under it (16 ticks, the shown span lit) says "the left end of the
  keyboard".
- **A job by note name:** when a key's job is its pitch class (SEL SET's root, NAME's black keys), draw **one octave**,
  C..B, big, with "the same in every octave".

![SEL and REC: today and K3](img/zoom-concepts.png)

*Real renders. SEL SET, D# minor (12.3.2): today, then **K3**: one octave with every note named, the root D# in ACCENT,
the scale's notes lit, and no scale tiles (KNOB 2's card already shows MIN). REC SET (12.6.2): today, then **K3**: the
four keys in use, big.*

- **Pros**
  - The biggest and clearest keys of all the concepts. Room for whole words and values.
  - SEL SET finally says what its keys do: "press any D# for D#". This fixes problem 5.
  - For REC SET it shows the keys' black neighbours as DEAD, so "the second key" is unmistakable.
- **Cons**
  - The player must see the locator to know *which* end of the keyboard it is. It is weaker than K1/K2's literal
    position.
  - Only fits small maps (8 white keys or fewer) and pitch-class maps.
  - REC SET's rows today are quite clear already ("G CLICK OFF REC ON"). The gain there is small.
- **Cost:** half a day on top of K1/K2's widget.
- **Risk:** low.

### K4. Named keys: today's cells, the octave in the name

**What it is.** The smallest change. Every cell names its key with the octave ("F3", "F4", "F#3"), and a single key in
a footer gets a **locator glyph**: a 47 x 7 px keyboard with the key lit.

The renders are in the FX and DRUM pictures above (the last columns): FX's cells read F3..E4 / F4..E5, and the DRUM
footer reads [D#5 F#5] PAGE 1/2 [C#5] ACC.

- **Pros**
  - No two keys share a name (fixes problem 1 in words).
  - Almost no layout work: a different string in the same cells.
- **Cons**
  - Still asks the player to *translate* a name into a place. "C#4" is no help to someone who doesn't read music,
    and the FM-1's keys are not printed.
  - The locator glyph is too small to read on the device (3 px a key at about 200 ppi). It needs a magnifier.
  - Names take room: FX's "F3" pushes out the REPEAT's 16 / 32, and GLO's "F#3" pushes out the speaker icon.
- **Cost:** half a day.
- **Risk:** none, but it doesn't answer the owner's complaint. It is shown so the choice is clear.

### The SHIFT map on the pattern: D2's panel plus the keys

**What it is.** D2's panel (the 12 buttons in their two rows, the left encoders, OCT- and OCT+), with **the keyboard
under it as a K1 strip**, in the same state grammar. The SHIFT map becomes one picture of the whole unit: buttons at
the top, keys at the bottom, where they are.

What do the keys do under SHIFT? Today: nothing special, they play. The prototype shows a **proposal**: SHIFT + black
key 1..6 = **select that track**. This follows the home position (black keys 1..6 are the tracks) and gives SHIFT a fast
track pick. The white keys are DEAD outlines (no SHIFT job). See open question 4.

![SHIFT: today, D2, D2 with the keys](img/shift-concepts.png)

*Real renders. Top: SHIFT on NOTES (10.1.2), today; **D2** (from [../shift-map](../shift-map/README.md)); **D2 with the
keys**: black keys 1..6 = tracks, T1 selected (ACCENT). Bottom, D2 with the keys: ENV (2.1.2), DRUM LANES (6.31.2),
SONG (10.5.2). On SONG, D2's extra knob row leaves only 9 px for the black keys: there it would need a shorter panel.*

- **Pros:** one grammar for buttons and keys. The map answers "what does every control do under SHIFT?", with every
  control in its place. A key with nothing to do is visibly DEAD, not missing.
- **Cons:** D2's cons stay: cut words, the most to read of the SHIFT designs. On SONG the panel is too tall.
- **Cost:** after D2 (about 2 days in the SHIFT document), the keys add about half a day; SHIFT + black key = track
  adds half a day with tests.

## R2. Round 2: the owner's feedback

The owner read the first version and asked for five things:
1. Use the **key LEDs** to help the hand find the key, together with the screen.
2. **One keyboard map** for the whole unit: the same key does the same job everywhere.
3. Use the **labels printed on the black keys** (OP1 .. POLY) as landmarks.
4. Move **easy actions onto the keys**. Fix two traps: SHIFT + EDIT means LOCK on some pages and DELETE on others, and
   holding HOME too long opens MENU by accident.
5. New prototypes for all of it, a table of every action that moves, and an updated recommendation, questions and
   plan.

This section answers them. Where it differs from sections 4.5, 7, 8 and 9, this section wins; those sections now
point here. The prototype is **KA 5** (`-DKA=5`) in the same patch.

**In short.**
- The black keys get their jobs **from their printed labels**. OP1..OP6 are the six tracks (and the six FM
  operators in EDIT). MONO and POLY, the pair of two at the right, are **◀ ▶**. The 11th key has no label: it is
  **HOLD FOR MORE**, and **SHIFT + it opens MENU**. G5, the last key, is **DELETE**.
- **Letting go of HOME never opens anything.** MENU moves to SHIFT + the unlabelled key.
- **SHIFT + a layer button always LOCKS it, EDIT too.** DELETE, COPY and PASTE move to SHIFT + G5, E5, F5.
- **LEDs say the same as the screen:** dark = no job, mid = can press, lit = on, and breath is kept for the **one**
  key to press next. A muted track glows instead of going dark.

### R2.1 The printed black-key labels

![The master map with the printed labels](img/drawing-master-map.svg)

*Drawing. The master map. Grey, above the black keys: the labels printed on the unit. On each key: its job in round 2.*

**What is printed.** Left to right over the 11 black keys:

| Black key | F#3 | G#3 | A#3 | C#4 | D#4 | F#4 | G#4 | A#4 | C#5 | D#5 | F#5 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Printed | OP1 | OP2 | OP3 | OP4 | OP5 | OP6 | PIT | GLO | MONO | POLY | (none) |
| Group on the unit | 3 | 3 | 3 | 2 | 2 | 3 | 3 | 3 | 2 | 2 | 3 (alone) |

**Where they come from.** They are the **stock M-VAVE firmware's** jobs for the black keys while you edit a sound:
- OP1..OP6 pick the FM operator. Community research confirms this: a Felucca user "liked the stock firmware's
  operator row" (Felucca #49, [requests.md](../../../02-community/requests.md)), and Skiff #62 asks for black keys
  OP1–OP6 to pick operators "as on stock" ([pain-points.md](../../../02-community/pain-points.md)).
- MONO and POLY set the voice mode. Skiff has the same parameter (`params.c` `N_VOICE`: POLY, MONO, LEG, UNI).
- GLO is almost surely glide (portamento); Skiff has `P_GLIDE`. PIT is probably pitch (a pitch envelope or bend
  range). **Neither is confirmed**: there is no stock manual in the repository. See open question R2-2.
- On the unit "GLO" is also the name of a **button** (Skiff's global layer). The key's GLO and the button's GLO mean
  different things. Round 2 never uses the GLO key for anything global, so the clash stays harmless.

**How they are used today.** Not at all. No Skiff screen gives a black key its printed job. EDIT on a melodic track
swallows all 11 black keys (bug 8). The community calls this out: "Assignments ignore the printed labels" is a
frequent complaint (pain-points 4.8, 7 users), and a user keeps the FM-1 "in a drawer" because firmwares ignore the
labels. Skiff's printable key strip (`docs/keystrip.pdf`) covers the keys' Skiff jobs, but it hides the labels.

**How round 2 uses them.**
- **As names.** The key map draws the label over each black key, as on the unit (the grey row in every KA 5
  render). The eye matches "OP4" on screen to "OP4" on the pad.
- **As landmarks.** OP1..OP6 is a run of six: tracks 1..6. MONO POLY is the only pair of two at the right end:
  easy to feel, and a pair is a natural ◀ ▶. The unlabelled key sits alone at the far right: easy to find without
  looking.
- **As jobs, where the job fits.** EDIT gives them their printed meaning: OP1..OP6 open the operator page on an FM6
  track, GLO turns glide on and off, MONO and POLY set the voice. That is the one place where MONO / POLY are not
  ◀ ▶ (rule R2.2.3).

### R2.2 One keyboard map

**The rules.** Every screen where the keys are buttons follows them. A screen may leave a key with no job; it may
never give a key a different job.

1. **OP1..OP6 = the six tracks.** In a layer: mute (hold: cut), as FX, GLO and PERFORM do today. Under SHIFT: select
   the track. In EDIT on an FM6 track: the operator 1..6.
2. **OP1..GLO (black 1..8) = the eight drum lanes** on a DRUM track. As today on the grid, EDIT and SEQ TOOLS.
3. **MONO / POLY (C#5 D#5) = ◀ ▶**: pages, the cursor. Exception: EDIT, where they set the voice as printed.
4. **The unlabelled key (F#5) = HOLD FOR MORE**: the white keys' second meaning (the grid's ACCENT, NAME's digits).
   **SHIFT + it = MENU.**
5. **G5, the last key = DELETE**: NAME's backspace, SEQ TOOLS' CLEAR, REC's CLEAR (hold). **SHIFT + G5 = delete /
   cut** the selection. Exception: where the white keys are a row of 16 (the DRUM grid, PERFORM), G5 is slot 16.
6. **White keys = the page's content from F3**, left to right. A small map starts at F3.
7. **OCT- = back / cancel / undo, OCT+ = OK / keep.** Unchanged.
8. **SHIFT + a layer button = LOCK it.** Every layer button, EDIT included, on every page.

Compared with round 1's home positions (section 4.5): ◀ ▶ move from D#5 F#5 to C#5 D#5, and HOLD moves from C#5 to
F#5. Round 1 chose by position only; the labels make the pair of two the obvious arrows and leave the 11th key free.

**Per-screen maps.** "—" = no job (dark and silent).

| Screen | White keys | OP1..OP6 | PIT | GLO | MONO / POLY | F#5 (none) | G5 |
|---|---|---|---|---|---|---|---|
| **NAME** | F3..C5 letters, D5 SPACE, E5 F5 punctuation | — | — | — | ◀ ▶ cursor | 123 (digits) | DELETE |
| **DRUM grid** | steps 1..16 | lanes 1..6 | lane 7 | lane 8 | ◀ ▶ page | ACC (hold) | step 16 |
| **FX** (held) | 14 effects F3..E5 | mute T1..T6 | — | — | — | — | — |
| **GLO SET** | SOLO under each MUTE (F3 G3 A3 C4 D4 F4); ALL FILL TAP on G4 A4 B4 | mute T1..T6 | — | — | — | — | — |
| **EDIT SET** | engines from F3, INIT next | operator 1..6 (FM6); DRUM: lane mute 1..6 | DRUM: lane 7 | glide on / off; DRUM: lane 8 | MONO / POLY voice (not on DRUM) | — | — |
| **SEQ TOOLS** | tools from F3 | DRUM: lane | DRUM: lane | DRUM: lane | — | — | CLEAR |
| **REC SET** | F3 CLICK, G3 COUNT-IN, A3 CLICK LVL | — | — | — | — | — | CLEAR (hold) |
| **PERFORM** | entries or scenes 1..16 | mute T1..T6 | — | — | — | — | slot 16 |
| **SEL SET** | the root by note name: the keys are notes here, the map is off | | | | | | |
| **SHIFT** (HOME held) | E5 COPY, F5 PASTE | select T1..T6 | — | — | — | **MENU** | DELETE / CUT |
| **NOTES, SLICES** | the keys play: no map | | | | | | |

![SHIFT in round 2](img/drawing-shift-map.svg)

*Drawing. SHIFT's keys in round 2.*

### R2.3 SHIFT, LOCK, DELETE and MENU

**The two traps today.**
- **SHIFT + EDIT** is LOCK on most pages but DELETE on NOTES and FEEL, and CUT on SONG (`ui_input.c` ~2345). The
  same press locks a layer on one page and deletes notes on the next. The SHIFT map shows it, but the hand learns
  the wrong habit.
- **Holding HOME is SHIFT, but holding past the HOLD time (400 ms by default) and letting go opens MENU**
  (`home_long`, `ui_input.c` ~2300 and ~2479). The SHIFT map appears at 250 ms; nothing on screen changes at 400 ms.
  So the owner holds SHIFT to read the map, lets go without pressing anything, and lands in MENU.

![Holding HOME, before and after](img/drawing-home-menu.svg)

*Drawing. Holding HOME today and in round 2.*

**The fix.**
- **LOCK = SHIFT + a layer button, always.** EDIT becomes like the other seven.
- **DELETE = SHIFT + G5** (SONG: CUT). The last key, at the right end, like backspace at the top right of a computer
  keyboard. The same key is DELETE in NAME and CLEAR in SEQ TOOLS and REC.
- **COPY = SHIFT + E5, PASTE = SHIFT + F5.** They sit next to DELETE: the editing corner. SHIFT + OCT- / OCT+ go
  back to plain OCT- / OCT+ (rule 7).
- **MENU = SHIFT + the unlabelled key (F#5).** Letting go of HOME **never** opens anything. The map's footer says
  "COG KEY: MENU", and the key's cell shows the cog.
- **Under SHIFT the keys are buttons:** the ones with a SHIFT job act, the rest are silent. Today the keys play
  while HOME is held.

**Other ways to open MENU,** looked at and not chosen:

| Way | Good | Bad |
|---|---|---|
| **SHIFT + F#5** (chosen) | deliberate; shown on the map; a key, so no timing | two hands (HOME is on the panel, F#5 at the right) |
| Double tap of HOME | one hand | invisible; the first tap already goes HOME, so MENU opens over a page change |
| A long hold (1.5 s) that opens MENU **while held**, with a bar filling | one button; letting go still does nothing | still a timing gesture; reading the map for 1.5 s opens it |
| SHIFT + OCT+ | one hand, near HOME | OCT+ means OK; "SHIFT + OK = MENU" is not obvious |

![SHIFT in round 2, real render](img/r2-shift.png)

*Left: real render, firmware today (SHIFT on NOTES, 10.1.2). Then real render, prototype KA 5: SHIFT on NOTES, SONG,
DRUM LANES. D2's panel on top (EDIT now says LOCK, OCT- and OCT+ are empty), the keys under it: tracks 1..6 on
OP1..OP6 (the selected one lit), the cog on F#5, and COPY, PASTE, DELETE (SONG: CUT, the bin) on E5 F5 G5. They are
dim when nothing is selected. The footer: "COG KEY: MENU".*

### R2.4 Every action that moves

| Action | Today | Round 2 | Why |
|---|---|---|---|
| MENU | let go of HOME after the hold | SHIFT + F#5 | no MENU by accident; a key you mean to press |
| LOCK the EDIT layer | SHIFT + EDIT, except on NOTES, FEEL, SONG | SHIFT + EDIT, everywhere | one meaning per button |
| DELETE notes / steps (NOTES, FEEL) | SHIFT + EDIT | SHIFT + G5 | G5 is DELETE everywhere |
| CUT a song entry (SONG) | SHIFT + EDIT | SHIFT + G5 | the same |
| COPY (NOTES, FEEL) | SHIFT + OCT- | SHIFT + E5 | OCT- stays BACK; the editing corner |
| PASTE (NOTES, FEEL) | SHIFT + OCT+ | SHIFT + F5 | OCT+ stays OK; the editing corner |
| Select a track | ALGORITHM (stays) | also SHIFT + OP1..OP6 | the labels; one press, no turning (new) |
| NAME cursor ◀ ▶ | F# keys / A# keys (every octave) | MONO / POLY | the arrows' pair everywhere |
| NAME SPACE | G# keys | D5 (white) | the black keys keep one job each |
| NAME DELETE | C# keys | G5 | DELETE everywhere |
| NAME ABC / 123 | D# keys | F#5 | "for more" |
| NAME digit groups (123 456 789 0-.) | D5..G5 | 123 mode only (F#5); in ABC mode those keys are SPACE, -._ , /#+ , DELETE | 12 letter keys, then the editing keys |
| DRUM grid ACC | C#5 (held) | F#5 (held) | "for more" |
| DRUM grid page ◀ ▶ | D#5 / F#5 | MONO / POLY | the arrows' pair |
| GLO SOLO T1..T6 | F3..D4 | F3 G3 A3 C4 D4 F4 (under its MUTE) | a track is a column of two keys (round 1) |
| GLO ALL FILL TAP | E4 F4 G4 | G4 A4 B4 | out of the way of the pairs (round 1) |
| SEQ TOOLS CLEAR | its first tool key | G5 | DELETE everywhere |
| REC SET CLEAR (hold) | F3 | G5 (hold) | DELETE everywhere; CLICK, COUNT-IN, CLICK LVL move up to F3 G3 A3 |
| EDIT, melodic track: black keys | swallowed | OP1..6 operator, GLO glide, MONO / POLY voice | the printed labels (new jobs) |

Nothing else moves. FX, PERFORM and the DRUM grid's steps and lanes stay where they are.

### R2.5 The LEDs

**What the FM-1 can do.** One single-colour LED under every key and every button (`hal/fm1_input.h`). Five levels a
key, and the UI sets them every frame:

| Level | How (fm1_input.h) | Looks |
|---|---|---|
| dark | none | off |
| glow | `fm1_led_dim`, a short pulse (DIM HI ~3%, DIM LO less) | barely on |
| mid | `fm1_led_mid`, lit 1 frame in 8 (DIM LO: 12) | steady, ~12% |
| breath | `fm1_led_breath`, dark .. ~60% and back, ~1.1 s, **all breathing keys in step** | slow pulse |
| lit | `fm1_led` | full |

A blink is free: the UI can switch a key between lit and dark at any rate (the stock firmware blinks OCT to show the
octave, and a Sloop user asked for it, Sloop #134 in [requests.md](../../../02-community/requests.md)). Per-LED levels
(0..64) exist only in the power-on sweep (`hal/fm1_led_anim.h`), which runs once at boot for ~0.7 s.

**What Skiff does today.**
- While the keys play: every key glows (DIM HI), so the keyboard is visible in the dark.
- Layers (`layer_leds`): a key that "can" breathes, a key that is "on" is lit, the rest are dark. FX has 14 breathing
  keys, EDIT up to 15.
- NAME: all 27 keys lit; the key cycling letters breathes.
- The DRUM grid: hits lit, beats mid, the page keys lit when there is more than one page.
- SCALE LEDS: the root lit, the scale's notes mid.

**The problems.** Breath means "you can press me" on a dozen keys at once, so it stops meaning anything. NAME lights
every key, so the LEDs say nothing. A muted track's key goes dark, the same as a key with no job (bug 1). The ACC and
page keys are lit as if they were on.

**The design: the LED says the same as the cell.**

![The LEDs per screen](img/drawing-leds.svg)

*Drawing. LED levels for NAME, the DRUM grid, FX and SHIFT in round 2. Compare each with its render: NAME and the grid
in R2.6, FX in R2.6, SHIFT in R2.3.*

| Cell on screen (`ka_cell`) | LED | Example |
|---|---|---|
| DEAD: an outline | dark | GLO's unused keys |
| a job that is off (a muted track, an empty lane) | **glow** | track 3 muted on FX |
| IDLE: a raised tile | **mid** | an effect you can hold |
| ON / HOT: inverted or coloured | **lit** | the effect playing, the selected track |
| the one key to press next | **breath** | NAME's cycling key ("tap again: next") |
| a key that keeps time | **blink** on the beat | GLO's TAP |

**Landmarks.** On every map, the right-hand cluster (MONO, POLY, the unlabelled key, G5) is at mid when it has a job,
and the track keys are mid or lit. Since these keys are always in the same place with the same job, the hand learns
to look for a lit key at the right end and a run of six on the left.

**Groups by function.** One colour means groups can be told apart only by level and by place. Two ways:
- By place, as the master map does: tracks are always OP1..OP6, the arrows always MONO POLY.
- **A sweep when a map opens** (optional): the boot animation run over the map's keys for ~150 ms, left to right, so
  the eye sees the active zone. Cost: the sweep engine runs only at boot today; it would have to run at any time,
  and the keys show no state while it runs. See open question R2-6.

**While the keys play** (NOTES): keep today's glow on all keys. Option: the selected track's black key at mid, as a
"you are on track 2" landmark (open question R2-7).

### R2.6 The screens in round 2

![NAME in round 2](img/r2-name.png)

*Real render, firmware today (NAME typing, 15.1.2); real render, prototype KA 2 (round 1); real render, prototype KA 5
(round 2), typing and in 123 mode. In KA 5 the labels OP1 .. POLY are drawn over the black keys. The 12 letter keys are
F3..C5. SPACE, two punctuation keys and DELETE sit on D5..G5. MONO / POLY are the cursor, the unlabelled key is 123.
The other black keys are empty (dark).*

![The DRUM grid in round 2](img/r2-drum.png)

*Real render, firmware today (10.1.4); real render, prototype KA 1 (round 1); real render, prototype KA 5 (round 2).
KA 5 is KA 1 with ACC on the unlabelled key and the page arrows on MONO / POLY.*

![FX in round 2](img/r2-fx.png)

*Real render, firmware today (FX held); real render, prototype KA 2 (round 1); real render, prototype KA 5
(round 2). Nothing moves on FX; KA 5 adds the printed labels, so "OP3" is the key that mutes track 3.*

![GLO in round 2](img/r2-glo.png)

*Real render, firmware today (12.2.2); real render, prototype KA 2 with the move (round 1); real render, prototype KA 5
(round 2): each track's SOLO under its MUTE, ALL FILL TAP on G4 A4 B4, the labels drawn.*

![EDIT in round 2](img/r2-edit.png)

*Real render, firmware today (EDIT, 12.4.1); real render, prototype KA 5, peek and active. Engines on the white keys
from F3 with their icons (the current one blue), INIT after them. The black keys get their printed jobs: OP1..OP6 the
FM6 operators (grey: this track is not FM6 in the peek), GLO glide OFF, MONO lit "ON" (the current voice). PIT has
no job.*

**What the prototype does not do.** It draws only. No LEDs, no input: MENU, the SHIFT keys, GLO's move and EDIT's
black keys are not wired. SEQ TOOLS, REC SET and PERFORM were not rendered in KA 5; the table in R2.2 gives their
maps.

## R3. Round 3: show more with less

The owner liked round 2 but asked for one more round:
1. **The keyboard is still hard to navigate.** The eye still struggles to match a cell on screen to a key on the unit.
2. **The drawn keyboard and the printed labels take too much room.** Screens lost information. Example: EDIT SET's
   engine change. Audit every round-2 screen against today.
3. **Show more with less.** Consider old phone keypads (T9): one key carries several letters or choices, and you tap
   again for the next.
4. **Consider other ideas too:** a slim strip, a map shown only for a moment, a mini-map glyph, a mark on the item
   itself, one octave per screen, the LEDs carrying the map, press to preview, zones.
5. **Compare them** on space, findability, speed and learning, and update the recommendation.

The prototype is **KA 6** (`-DKA=6`, plus `-DKA_EDIT_ROWS=1` for EDIT's second option).

**In short.**
- **Fold the keyboard where it repeats.** Round 2 folded after 8 white keys, so its two rows had different shapes.
  Round 3 folds at F: **7 white keys a row, one octave a row**, so every row has the same shape and every column is the
  same note. The cells grow from 26 to 32 px wide.
- **Draw only the keys with a job.** A key with no job is a 2 px tick, and a black row with no job takes no room. The
  printed-label row goes: the labels repeat what the unit already shows.
- **Two zones:** the content starts at F3, and the right end (◀ ▶, MORE, DELETE) is one fixed small group.
- **Tap again (T9)** works for NAME: 26 letters on 7 keys. It does not work for live keys (FX, DRUM, GLO). For EDIT,
  two octave rows show all 14 engines with one tap each, and this is better than tap again.
- **The DRUM grid** goes back to today's grid with lane names. Under it sits a small keyboard **at the grid's own
  pitch** (12 px a key): each step's column is right over its key, without the full-width strip.
- **Space:** EDIT gets its sound row back, NAME uses 13 keys instead of 19, and FX and GLO lose their empty boxes and
  regain their words and big icons. Every map is the same height as today's or smaller.

### R3.1 What makes a key findable

On a real keyboard nobody counts 27 keys. The hand uses a few landmarks:
- **The ends.** F3 and G5 are found without looking. Keys near an end are fast: "the last key" is DELETE.
- **The black groups.** Groups of 3 and 2 repeat every octave. Players find C as "left of the 2" and F as "left of the
  3".
- **The octave.** The pattern repeats every 7 white keys, so "the 3rd key of the 2nd octave" is easy to find.
- **Few lit keys.** If only 7 keys glow, the eye goes straight to them.
- **The same place every time.** A job that never moves is found by habit.

**Why round 2 was still hard.**
- K2 folds after **8** white keys (F3..F4, then G4..G5). The two rows have **different shapes**: row 1 starts under
  a group of 3, row 2 under a group of 2. Column 1 is F3 in row 1 and G4 in row 2. The eye has to unfold the screen.
- It draws **all 27 keys** on every map. NAME has 8 empty black keys and FX has 7 empty boxes, so the jobs are hidden
  among non-jobs.
- The **printed-label row** (OP1 .. POLY) costs 11 px a band, and on most maps it labels keys that do nothing.

![Where to fold the keyboard](img/drawing-octave-rows.svg)

*Drawing. The unit (top), round 2's fold after 8 white keys (middle), round 3's fold at F (bottom). In round 3 every
row has the same shape: column 1 is always an F under the group of 3.*

![Two zones](img/drawing-zones.svg)

*Drawing. Two zones on every map: the content from F3 and the right end. Only keys with a job are lit (NAME shown).*

### R3.2 Audit: what round 2 lost

| Screen | Today shows | Round 2 lost | Round 3 |
|---|---|---|---|
| **EDIT SET** | 14 engines with icon and name, 4 a row; the sound row ("05 ACID", FAV ★) | **the sound row**; 9 of 14 engine names (icons only); 9 black keys of controls nobody asked for | all 14 named, one tap each, in two octave rows; **sound row back** (KA_EDIT_ROWS). Or tap again: 7 keys, the family named in full |
| **NAME** | 16 letter groups, 5 black-key cells, the cycling row | little; it added 8 empty black keys and a label row over keys that do nothing | 7 letter keys, 2 black keys and the right end: **13 keys instead of 19**; letters in 32 px cells |
| **FX** | 14 effects in octave rows with 24 px icons and values; a mute row | the 24 px icons (16 px now); 7 empty boxes; the label row | **the 24 px icons back**; the mute row becomes the black keys over the effects; no empty boxes |
| **GLO SET** | SOLO cells with big track numbers, ALL FILL TAP, a mute row | the word SOLO; 13 empty boxes | SOLO words back; each track a pair (SOLO under its MUTE); empty keys are ticks |
| **DRUM grid** | lane names at the left, 16 px rows, no keys shown | **the lane names** (stacked letters on 13 px keys); 12 px rows | **lane names back**, 14 px rows, a keyboard under the grid at its own pitch |
| **SHIFT** | D2's panel; the page's own key jobs ("KEYS / PICK") | the page's key jobs; 26 px rows (REC's 3 lines cramped) | as round 2, keys with no job as ticks; open question R3-6 |

### R3.3 The ideas, one by one

| Idea | How | Space | Findability | Speed | Learning | Verdict |
|---|---|---|---|---|---|---|
| **Octave rows** | fold at F, 7 keys a row, 32 px cells | as today or less | **high**: same shape every row, column = note | — | one shape to learn | **yes, the base layout** |
| **Only keys with a job** | dead keys are ticks; no empty black row | saves 10..20 px a map | **high**: the jobs stand out | — | — | **yes** |
| **Two zones** | content from F3, the right end fixed | — | **high**: two places to look | — | learned once | **yes** (the master map's right end) |
| **Tap again (T9)** | one key, several choices, tap again | **~half** of the keys | high (few keys) | slower: 2.4 taps a letter vs 1.5; 0.8 s wait for a double | phones taught it | **NAME yes**; EDIT optional; live keys **never** |
| **Strip at the content's pitch** | the keyboard under a grid, at the grid's 12 px | ~20 px | **high** for grids: column over key | — | — | **yes for DRUM**; PERFORM too |
| **Printed labels row** (round 2) | OP1 .. POLY over the black keys | 11 px a band | low: mostly over keys with no job | — | — | **drop**; use the label only where the job is the label (track *n* on OP*n*) |
| **Map only for a moment** | the map 1 s when a screen opens, then content only | 0 px later | low for beginners: gone when needed | fast for experts | hard | **no as default**; maybe with HINTS OFF (R3-5) |
| **Map while SHIFT / a key is held** | content only; hold to see the keys | 0 px | medium | one more press | medium | **no** (SHIFT already has a map) |
| **Mini-map glyph** | a 47 x 7 keyboard glyph in the footer (K4's `ka_loc`) | 7 px | low: too small to read | — | — | **no** |
| **Mark on the item** | a tiny key mark in each cell | ~0 px | medium | — | — | not needed: in octave rows the cell's place *is* the mark |
| **One octave per screen** | every map fits F3..E4 | **smallest** | **highest** | — | — | yes where it fits (NAME with T9, EDIT with T9); FX, GLO, EDIT rows need 2 |
| **LEDs carry the map** | the screen lists the content in key order; the LEDs light the keys | 0 px | high on the unit, nothing on screen | — | needs both eyes and LEDs | **yes, as a partner** (R2.5), not alone: LEDs are hard to see in daylight |
| **Press to preview** | press shows the job, release does it | 0 px | high | slower; no use for live keys | easy | **only for rare, destructive keys**: INIT, CLEAR, DELETE (hold) |
| **Zones by hand** | left hand content, right hand navigation | — | — | — | — | the right end already is the right hand's |

![Tap again](img/drawing-tap-again.svg)

*Drawing. Tap again: what the screen shows while a key cycles, and the costs.*

**Tap again, in more depth.**
- **Where it fits:** choices you make once, and can watch while making: letters, an engine, a list of options.
- **Where it doesn't:** keys you play live. An effect, a step, a solo must happen on the first press.
- **Ambiguity:** two letters on one key ("ST" in STUV) need the 0.8 s wait or ▶. Today's NAME already works this way
  with `NM_TAP_MS` 800.
- **What the screen must show:** the key's choices, the one typed, and the next one (today's cycling row does this).
  The key's cell shows the current choice; for EDIT, dots under the cell, one per engine.
- **Groups for NAME:** ABCD EFG HIJK LMN OPQR STUV WXYZ fit one octave. The phone's 8 groups (ABC .. WXYZ) would need
  F3..F4, one key more than an octave (R3-1).
- **EDIT with tap again** loads each engine as you pass it. You hear it, and OCT- undoes it, as today. The families
  in the prototype are placeholders.

### R3.4 The screens in round 3

![EDIT in round 3](img/r3-edit.png)

*Real render, firmware today (EDIT, 12.4.1). Real render, prototype KA 5 (round 2). Real render, prototype KA 6 with
KA_EDIT_ROWS (round 3): all 14 engines in two octave rows (F3..E4, F4..E5), icon and name, INIT alone on F5, the sound
row back. Real render, prototype KA 6 with tap again: 6 family keys and INIT on one octave. The current family is
named in full under the row ("ANALOG PHASE TRIO"), with dots under each key, and the sound row is back.*

![NAME in round 3](img/r3-name.png)

*Real render, firmware today (15.1.2). Real render, prototype KA 5 (round 2). Real render, prototype KA 6 (round 3),
typing and in 123 mode. The letters sit on one octave, F3..E4, in 32 px cells. SPACE and the marks are on the first two
black keys. The right end is drawn as itself (◀ ▶, 123, DELETE), and the keys with no job are ticks. The cycling row
shows S T U V: S typed, T next.*

![FX in round 3](img/r3-fx.png)

*Real render, firmware today (FX held). Real render, prototype KA 5 (round 2). Real render, prototype KA 6 (round 3).
The effects are in today's octave rows with today's 24 px icons, without the key letters. The mutes are the black keys
over them: 1..5 over the first row and 6 over the second, where OP6 is on the unit. The separate mute row is gone.*

![GLO in round 3](img/r3-glo.png)

*Real render, firmware today (12.2.2). Real render, prototype KA 5 (round 2). Real render, prototype KA 6 (round 3):
each track's SOLO under its MUTE, pairs 1..5 in the first octave and pair 6 with ALL FILL TAP in the second. B3 and E4
have no job and show as ticks.*

![DRUM in round 3](img/r3-drum.png)

*Real render, firmware today (10.1.4). Real render, prototype KA 5 (round 2). Real render, prototype KA 6 (round 3),
and with a step held (10.1.19). The grid is today's, with the lane names. Under it, a small keyboard at the grid's
pitch: each step's column is over its key, the lanes' black keys are in the lanes' order (SD blue), and the right end's
three black keys are the page and ACC. It is not to scale but it is in order, and it costs 20 px.*

![SHIFT in round 3](img/r3-shift.png)

*Real render, prototype KA 5 (round 2). Real render, prototype KA 6 (round 3) on NOTES and SONG: the same map, but
the keys with no SHIFT job are ticks, so the 6 tracks, MENU, COPY, PASTE and DELETE stand out.*

### R3.5 Comparison

The map's height is measured in panel pixels: from the first key to the last, plus whatever the map displaced.

| Screen | | Today | Round 2 | Round 3 |
|---|---|---|---|---|
| **EDIT SET** | map height | 104 px + sound row | 125 px, **no sound row** | **82 px + sound row** (rows) / 72 px + sound row (tap again) |
| | keys with a job | 15 | 24 | 15 (rows) / 7 (tap again) |
| | findability | poor (4 a row: no key shape) | fair (fold at 8) | **good** (octave rows) |
| | speed | 1 tap | 1 tap | 1 tap (rows) / up to 3 (tap again) |
| **NAME** | map height | 86 px | 102 px | **78 px** |
| | keys with a job | 27 | 19 | **13** |
| | findability | poor (no key names) | fair | **good** (one octave + the right end) |
| | speed | 1.5 taps a letter | 1.5 | 2.4 |
| **FX** | map height | ~124 px | 125 px | 128 px |
| | icons | 24 px | 16 px | **24 px** |
| | findability | fair (letters) | fair (fold at 8) | **good** (octave rows, mutes on their keys) |
| **GLO SET** | map height | ~124 px | 125 px | 132 px |
| | findability | fair | fair | **good** (pairs in octave rows) |
| **DRUM grid** | lane names | yes | **no** | **yes** |
| | step ↔ key | no | yes (to scale) | **yes** (in order, at the grid's pitch) |
| | map height | 128 px (grid only) | ~138 px | 132 px |
| **SHIFT** | keys row | none | 44 px | 44 px, only the jobs drawn |

Learning: round 3 has one rule to learn ("a row is an octave, the right end is fixed"), against two shapes in round 2.
Cost: octave rows replace K2 in the widget (`ka_span`, about the same code). Tap again in NAME is today's engine with
other groups.

### R3.6 Recommendation (round 3)

This replaces the size table in section 7. The master map (R2.2), SHIFT (R2.3) and the LEDs (R2.5) stay.

| Screen | Round 3 |
|---|---|
| NAME | **one octave with tap again** (7 letter keys), SPACE and marks on OP1 OP2, the right end |
| EDIT SET | **two octave rows, all engines, one tap** (KA_EDIT_ROWS), the sound row back. Tap again only if the owner wants one octave everywhere |
| FX, GLO, SEQ TOOLS, PERFORM scenes | **octave rows**; the black keys' jobs over their row; no separate mute row |
| DRUM grid | **today's grid + a keyboard at its pitch** under it (round 3's KA 6) |
| REC SET, SEL SET | one octave row (REC: 3 keys + DELETE on the right end; SEL: the 12 notes) |
| SHIFT | D2's panel + the strip with **only the jobs drawn** |

**Rules added to section 4:**
1. Fold at F: 7 white keys a row, one octave a row.
2. Draw only keys with a job. Ticks for the rest; no black row without a job.
3. No printed-label row. A label is used as a word only where the job is the label (track *n* on OP*n*).
4. Tap again only for choices, never for keys you play.
5. The LEDs light only the keys with a job (R2.5), so the screen and the unit show the same few keys.

**What is dropped from round 2:** K2's fold after 8 keys, the label row, and drawing all 27 keys on every map. EDIT's
black-key jobs (operators, glide, mono / poly) go too: EDIT is the engine change. MONO / POLY are then the arrows
everywhere, which closes R2-1. Skiff #62's wish (OP1..OP6 pick the operator, as on stock) then belongs on FM6's
own sound pages, where the keys play notes: that needs its own design.

### R3.7 Open questions (round 3)

- **R3-1. NAME's groups:** 7 groups on one octave (ABCD EFG HIJK LMN OPQR STUV WXYZ), or the phone's 8 (ABC .. WXYZ)
  on F3..F4, which a phone user already knows?
- **R3-2. EDIT:** all engines in two rows (recommended), or tap again in one octave with families? If families, which
  ones?
- **R3-3. The DRUM grid's keyboard is in order but not to scale** (12 px a key, while the strip in round 2 was 15 px, the screen's full width). Is that
  readable, or should the grid go to 15 px columns (round 2) and lose the lane names?
- **R3-4. The printed labels on screen:** drop them (recommended), or keep them only on SHIFT's keys?
- **R3-5. With HINTS OFF,** should maps shrink to content only (LEDs and habit do the rest)?
- **R3-6. SHIFT on NOTES** lost "KEYS / PICK" and "KEYS + REC / WRITE" in round 2. Put them back as a line, or are they
  known by then?
- **R3-7. Press to preview** for INIT, CLEAR and DELETE (press shows what it will do, release does it): worth it?

### R3.8 Plan changes

| Where | What | Effort |
|---|---|---|
| `ui_keys.c` | `ka_span` (octave rows, any pitch), `ka_tick`, `ka_end` (the right end), `ka_strip_at` (a strip at a grid's pitch) replace `ka_halves` and `ka_print` | same as K2: 1 day |
| `ui_name.c` | tap-again groups on 7 keys (`NM_ABC`, `nm_group`, `nm_key`); the cycling row as today | 0.5 day |
| `ui_layer.c` `layer_edit` | two octave rows, the sound row kept | 0.25 day |
| `ui_layer.c` `layer_fx`, `layer_glo`, `layer_seq`, `layer_perf` | octave rows; mutes on the black keys over their row | 1.5 days |
| `ui_graph.c` `graph_grid` | today's grid, rows 14 px, the keyboard at 12 px under it | 0.5 day |
| `ui_layer.c` `draw_shift` | ticks for keys with no job | in round 2's 1 day |

About **the same total as round 2**, because octave rows replace K2 rather than adding to it. Tests: NAME's key tests
(`tests/ui_test.c` 2681-2740) change for the new groups; `ui_golden.txt` is regenerated; a test that a map never draws
a black row with no job.

## R4. Round 4: the owner's notes per screen

The owner said "We're getting there" and gave a note for each screen. The prototype is **KA 7** (`-DKA=7`). Every
screen the design changes is shown before and after in **[compare/](compare/README.md)**.

**In short.**
- **EDIT:** the engines are a list again, close to today's grid. Each of five keys carries a column of engines; tap
  again to move down the column.
- **NAME:** a phone keypad, used as it is. Keys 1..9 sit on three groups of three white keys, one key left out between
  the groups. The right end holds the cursor, 123, SPACE and DELETE.
- **FX and GLO:** the speakers and the track numbers are back on every MUTE and SOLO. The colour never stands alone.
- **The printed labels are on every map, at low cost:** a 3 x 5 pixel font, 7 px a row, over every black key. A key
  with a job has a MID label; a key without one has a faint label.
- **DRUM:** round 2's strip, which the owner liked, with today's lane names at the left. The grid moves to 14 px a
  step so both fit.
- **SEL, REC SET and SEQ TOOLS** are now prototyped too. REC is keys over lists, like EDIT.
- **SHIFT:** rendered on the busy pages, with the labels over its keys. It gets its own design round later.

### R4.1 EDIT: keys over their lists

![EDIT in round 4](img/r4-edit.png)

*Real render, firmware today (12.4.1). Real render, prototype KA 6 with rows (round 3). Real render, prototype KA 7
(round 4), peek and on an FM6 track.*
- **Layout:** five columns, one per key: F3 G3 A3, then a gap, then C4 D4. These are the same groups of three as NAME.
  Each column lists its engines with icon and name, as today's grid does. The bar over a column is its key, accent
  when the current engine is in that column.
- **Tap again:** moves down the column. The current engine is accent; the next one has blue text ("WHEEL" under FM6).
- **INIT** goes to G5, the right end's DELETE key. The sound row ("05 ACID") stays.
- **Groups of three** are placeholders: ANLG PHAS TRIO · FM6 WHEL VOCL · SMPL SLCE GRAN · PHYS LOFI NOIS · DRUM DRMX
  (R4-1).

### R4.2 NAME: the phone keypad

![NAME as a phone keypad](img/drawing-phone.svg)

*Drawing. Keys 1..9 on three groups of three white keys (F G A, C D E, G A B) and the right end.*

![NAME in round 4](img/r4-name.png)

*Real render, firmware today (15.1.2). Real render, prototype KA 6 (round 3). Real render, prototype KA 7 (round 4),
typing and in 123 mode.*
- **Keypad:** the screen shows the phone's 3 x 3, digit and letters on each key: 1 -._/, 2 ABC .. 9 WXYZ. The cycling
  row stays (P Q R **S**).
- **Not a copy of the keyboard:** the keypad does not try to look like the keyboard. Only the right end is drawn as
  keys: MONO / POLY = ◀ ▶, the unlabelled key = 123 / ABC, F5 = SPACE (a phone's 0), G5 = DELETE.
- **123 mode:** one tap, one digit. 1..9 are on the keypad and 0 is on F5.
- **Lost:** "#" and "+" are no longer on a key (KNOB 2 still sets them) (R4-2).
- **Speed:** a phone's groups take 2.2 taps a letter (today 1.5, round 3 2.4). Phone users already know where each
  letter is.

### R4.3 FX and GLO: icons and numbers back, labels everywhere

![FX in round 4](img/r4-fx.png)

*Real render, firmware today (FX held). Real render, prototype KA 6 (round 3). Real render, prototype KA 7 (round 4).*

![GLO in round 4](img/r4-glo.png)

*Real render, firmware today (12.2.2). Real render, prototype KA 6 (round 3). Real render, prototype KA 7 (round 4).*
- **Mutes:** every MUTE shows the speaker beside the track's number, in the track's colour. Short cells now put the
  icon beside the word (`ka_side`).
- **Solos:** every SOLO shows the track's number big over the word (`ka_num`). A colour-blind player reads "3 SOLO",
  not "the orange one".
- **GLO:** ALL, FILL and TAP keep their icons.
- **Printed labels:** OP1 .. POLY in a 3 x 5 pixel font (`ka_micro`), one 7 px row over each octave row. Round 2's
  label row cost 11 px. Labels over keys with no job are faint, so they still serve as landmarks.

### R4.4 DRUM: round 2's strip with the names

![DRUM in round 4](img/r4-drum.png)

*Real render, firmware today (10.1.4). Real render, prototype KA 5 (round 2), the owner's favourite. Real render,
prototype KA 6 (round 3). Real render, prototype KA 7 (round 4).*
- **What it keeps:** round 2's strip, with the lane names on the black keys and the arrows and ACC at the right end.
- **What it adds:** round 3's lane names at the left (16 px).
- **The cost:** 14 px a step instead of 15. The strip is drawn at 14 px too, so the column over a key stays exact.
- **Dropped:** the beat numbers on the white keys. They do not fit 13 px, and the grid's brighter dots already mark
  the beats.

### R4.5 SHIFT on the busy pages

![SHIFT in round 4](img/r4-shift.png)

*Real render, prototype KA 7 on NOTES, SONG, FEEL and ARP.*

The same map on every page. The labels sit over the keys, and the keys with no job are ticks. More pages are in
[compare/](compare/README.md). This is a draft: SHIFT gets its own round.

### R4.6 The other screens: SEL, REC, SEQ TOOLS

![SEL, REC, SEQ TOOLS in round 4](img/r4-more.png)

*Real render, prototype KA 7: SEL SET, REC SET, SEQ TOOLS, SEQ TOOLS on a DRUM track.*
- **SEL:** one octave of note names (the 12 notes). The root is accent, and the scale's notes are blue. The scale's
  tiles go: KNOB 2's card shows the scale.
- **REC:** three keys over their value lists, like EDIT. Tap again for the next value, as today. CLEAR moves to G5,
  held.
- **SEQ TOOLS:** octave rows with the labels. On a DRUM track the lanes are on their black keys. CLEAR stays on F3 in
  the prototype; the master map would move it to G5 (R4-4).

### R4.7 Recommendation (round 4)

This updates R3.6.

| Screen | Round 4 |
|---|---|
| NAME | **the phone keypad**: 9 keys in three groups of three, the right end (◀ ▶, 123, SPACE, DELETE) |
| EDIT SET | **keys over lists**: five keys, tap again down each column, INIT on G5, the sound row |
| REC SET | keys over lists, CLEAR on G5 held |
| FX, GLO, SEQ TOOLS | octave rows; speakers and numbers on every MUTE and SOLO |
| SEL SET | one octave of note names |
| DRUM grid | round 2's strip at 14 px, with the lane names at the left |
| PERFORM, NOTES, SLICES | unchanged |
| SHIFT | D2's panel + the strip with labels (its own round later) |

**Rules (added to R3.6):**
1. **Groups of three keys, one left out between groups,** when a screen has choices rather than live keys (NAME, EDIT,
   REC): a key carries a list, and tap again moves down it.
2. **Never colour alone:** every track's cell carries its number.
3. **The printed labels on every map,** in the 3 x 5 font. Faint over keys with no job, MID over keys with one.

### R4.8 Open questions (round 4)

- **R4-1. EDIT's groups of three:** which engines go together? The prototype's groups are placeholders.
- **R4-2. NAME:** symbols on key 1, as on a phone (prototype), or on the right end as the owner suggested? "#" and "+"
  have no key now.
- **R4-3. DRUM:** is 14 px a step (one less than the full width) fine for the owner's eye?
- **R4-4. SEQ TOOLS CLEAR:** move it to G5, as the master map says, or keep it on F3, where it is today?
- **R4-5. The 3 x 5 font:** is it readable on the unit? It is at the limit of a 240 px screen, and should be checked
  on hardware.

**Plan changes:** `ka_micro` (the 3 x 5 font, 16 glyphs), `ka_side` and `ka_num` in `ka_cell`. A "keys over lists"
helper for EDIT and REC (0.5 day). NAME's groups (`NM_ABC` → the phone's) and its key places. The DRUM grid's x offset
and pitch. About **1.5 days more** than round 3.

## R5. Round 5: all in on the keypad, one button per key

The owner's notes on round 4, screen by screen. The prototype is **KA 8** (`-DKA=8`): round 4's KA 7 with the changes
below. KA 7 still renders, so each sheet shows today, round 4 and round 5. The before / after page
**[compare/](compare/README.md)** now shows round 5.

**In short.**
- **NAME:** "go all in". The panel is now only the phone keypad, 4 rows of 3, full height. The bottom row is the
  phone's: SPACE, the mode (ABC / 123) and DELETE. The cycling row and the hint are gone. The typed letter is boxed
  inside its key.
- **EDIT:** a key's engines now sit in **one button**, not three cells. INIT SOUND is its own button.
- **FX:** every effect has its big icon high in the key and its name under it.
- **GLO:** every word on one baseline; every number or icon centred in the same box above it.
- **SEL:** the scale is back. The first octave sets the root; the second picks the scale from six group buttons.
- **SEQ TOOLS:** CLEAR on G5 (DELETE), SHIFT on MONO / POLY (◀ ▶), as the master map says. Big icons, words on one
  baseline. **Recommended over round 4.**
- **Unchanged:** DRUM (the bolt on F#5 is **ACC**, the accent key: `ICON_ACCENT` in the prototype), the SHIFT screens,
  and REC SET (it has its own design document, so it is out of this design and out of compare/).

### R5.1 NAME: the keypad, full height

![NAME in round 5](img/r5-name.png)

*Real render, firmware today (15.1.2). Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5),
typing and in 123 mode.*
- **The keypad is the panel:** 4 rows of 3 keys, each 64 px wide and 30 px high. Rows 1..3 are keys 1..9 (F3 G3 A3,
  C4 D4 E4, G4 A4 B4, as in round 4). Row 4 is the phone's bottom row: **SPACE** (F5, a phone's 0), **ABC / 123**
  (F#5, the unlabelled key) and **DELETE** (G5).
- **Room for the letters:** the letters are in the medium font, centred, with a small digit at the top left. "PQRS"
  and "WXYZ" fit with space to spare; no digit touches a letter.
- **Tap again, shown in the key:** the key being tapped is lit. The letter typed now is boxed, and the next one is
  blue (in "PQRS", S is boxed and P is blue). The cursor in the name row also shows it, as today.
- **The mode key** shows both words, the mode in use in blue: "**ABC** 123" or "ABC **123**".
- **At the side:** only the cursor's arrows on MONO and POLY, small, with their printed labels.
- **Dropped:** the cycling row (P Q R **S**), "AGAIN: NEXT", the ABC / 123 word at the top right and the hint "3 GROUPS
  OF 3, AS A PHONE".

### R5.2 EDIT: one button per key

![EDIT in round 5](img/r5-edit.png)

*Real render, firmware today (12.4.1). Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5),
peek and on an FM6 track.*
- **One shape per key:** each key is one rounded button, 36 x 104 px, holding its three engines (icon over name)
  with thin lines between them. Five buttons: F3 G3 A3, a small gap, C4 D4.
- **The key now** has a blue edge. Its engine now is filled blue; the next one (a tap away) is in blue text.
- **INIT SOUND** is its own button on G5, at the right end, 38 px wide and as tall as the others. It has a red edge
  and the warning sign, as the dialog it opens. Today's grid calls the same cell **RESET**; round 4 called it INIT.
  It is one job: reset this track's sound to the engine's start. The new name says both: "INIT SOUND".
- **The sound row** ("05 ACID") stays.

### R5.3 FX: big icons, the name under them

![FX in round 5](img/r5-fx.png)

*Real render, firmware today (FX held). Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5).*
- **Every effect at 24 px:** REVERSE, LOW-PASS, HIGH-PASS, STOP and FREEZE were drawn at 12 px in round 4. All 14
  effects have a 24 px icon, so all now use it.
- **Icon high, name under it:** the icon sits in a fixed box at the top of the key. The name sits 4 px off the foot:
  1/8 1/16 1/32 REV LPF HPF STOP, FRZ UP DOWN GATE DUB FLNG VNYL.
- **The rows** are 2 px shorter (42 px) so both fit the panel with their names.
- **How:** a new mode in the key widget, `ka_big`. It is shared with GLO and SEQ TOOLS.

### R5.4 GLO: one baseline

![GLO in round 5](img/r5-glo.png)

*Real render, firmware today (12.2.2). Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5).*
- **One baseline:** SOLO, ALL, FILL and TAP all sit on the same line, 4 px off the foot of the key.
- **One box above:** the track's number (medium font, in its colour) and the icons (speaker, drum, metronome) are
  each centred in the same box above the word.

### R5.5 SEL: the root and the scale, an octave each

![SEL in round 5](img/r5-sel.png)

*Real render, firmware today. Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5).*
- **Round 4 lost the scale.** Round 5 brings it back.
- **First octave, the root:** F3..E4 and their black keys, by note name, as in round 4. The root is blue, the scale's
  notes are lit. Only this octave sets the root now, so the header says "BY NOTE NAME" instead of "ANY OCTAVE".
- **Second octave, the scale:** as EDIT's engines. Six group buttons on F4 G4 A4 and C5 D5 E5 (B4 left out, as in
  NAME's groups). Tap again moves down the group. The groups:

  | Key | Scales |
  |---|---|
  | F4 | MAJ LYD MIX (major) |
  | G4 | MIN DOR PHRY (minor) |
  | A4 | HARM MEL LOC |
  | C5 | PEN MPEN BLUES (pentatonic) |
  | D5 | WHOLE DIMHW DIMWH (symmetric) |
  | E5 | CHR |

- **The cost:** the root row is lower (22 px keys), and the scale names fill their 38 px buttons ("BLUES"). The
  footer should say "KEYS: ROOT, SCALE" (not in the prototype).

### R5.6 SEQ TOOLS: CLEAR on G5, SHIFT on the arrows

![SEQ TOOLS in round 5](img/r5-seq.png)

![SEQ TOOLS on a DRUM track in round 5](img/r5-seq-drum.png)

*Real render, firmware today. Real render, prototype KA 7 (round 4). Real render, prototype KA 8 (round 5). Above: a
synth track. Below: a DRUM track.*
- **The master map, applied:** CLEAR moves to **G5** (DELETE, the same key as NAME's DELETE and EDIT's INIT SOUND).
  SHIFT ◀ ▶ move to **MONO / POLY** (C#5 D#5), the arrows on every screen.
- **The first octave** is now the pattern's tools, with no gap: REVERSE, RANDOM, COOK, BEAT (a DRUM track only),
  EUCLID, x2, /2.
- **The second octave** is the lane's tools on a DRUM track (CLEAR, REVERSE, FILL, RANDOM on F4..B4), then the right
  end (C5..G5) at a smaller pitch. On a synth track F4..B4 have no job and their place stays empty (no note: your call after the first build).
- **The lanes** stay on their black keys (OP1..GLO), the selected one blue.
- **Bigger labels:** every key now uses `ka_big`: a bigger icon (16 or 24 px) high in the key and the word on one
  baseline. The words are still the small font. A key is 32 px wide, and that holds 4 letters ("RAND", "EUCL"). A
  bigger font or full words ("REVERSE") would need wider keys, so a row would no longer be one octave.
- **What moves:** CLEAR (F3 → G5), SHIFT ◀ ▶ (A3 B3 → C#5 D#5), and so every tool after them. This is a change to the
  key map, not only to the drawing. The prototype draws it only.
- **Recommendation:** **round 5 (KA 8).** It is the only SEQ TOOLS where CLEAR, ◀ and ▶ are on the same keys as
  everywhere else, and the screen is calmer: one tools row, one lane row. Round 4 is a good fallback: it keeps
  today's key places, so nothing has to be re-learned.

### R5.7 Recommendation (round 5)

This updates R4.7.

| Screen | Round 5 |
|---|---|
| NAME | **the phone keypad, full height**: 1..9, then SPACE, ABC / 123, DELETE; the arrows on MONO POLY |
| EDIT SET | **one button per key** holding its engines (tap again down it); INIT SOUND its own button on G5; the sound row |
| FX, GLO | octave rows; **a fixed box for the icon or number, the word on one baseline**; speakers and numbers on every MUTE and SOLO |
| SEL SET | the root on the first octave, **the scale in six group buttons** on the second |
| SEQ TOOLS | **CLEAR on G5, SHIFT on MONO POLY**, the tools in one octave row, the lane's tools in the next (KA 8) |
| DRUM grid | round 4, unchanged |
| REC SET | **today's**: out of this design (its own design document) |
| PERFORM, NOTES, SLICES | unchanged |
| SHIFT | round 4, unchanged (its own round later) |

**Rules (added to R4.7):**
1. **A key with a list is one button.** Its items sit inside one shape. The key now has an accent edge, its item now
   is filled, and the next item (a tap away) is in accent text.
2. **One baseline per row.** In a row of keys, every word sits on the same line, and every icon or number is centred in
   the same box above it.
3. **G5 is the destructive key on every map:** DELETE in NAME, INIT SOUND in EDIT, CLEAR in SEQ TOOLS.

### R5.8 Open questions (round 5)

- **R5-1. Groups:** EDIT's engine groups and SEL's scale families are still placeholders. Which go together?
- **R5-2. SEL's root:** the root is now set only on the first octave. Is that fine, or should the second octave's
  black keys (F#4 G#4 A#4) also set it?
- **R5-3. INIT SOUND's red:** red is the REC colour. Is it right for a destructive key, or should it be the warning
  sign alone on a normal button?
- **R5-4. SEQ TOOLS:** take round 5 (CLEAR and SHIFT move) or keep round 4 (today's places)?
- **R5-5. NAME's mode key:** both words with the mode in use lit, or only the mode the key switches to (a phone shows
  the target)?

**Plan changes:** `ka_big` (the fixed box and baseline) and `ka_group` (one button holding a list) in the key
widget, about 0.5 day. NAME's panel becomes one 4 x 3 grid (simpler than round 4). SEL needs the scale's groups and
a tap-again state, like EDIT's. SEQ TOOLS needs its key map changed in `ui_tools.c` (and its undo names). About
**1 day more** than round 4.

## 6. Comparison

| | Today | K1 strip | K2 halves | K3 zoom | K4 named |
|---|---|---|---|---|---|
| N1 where (glance) | no | **best** (to scale) | good (one fold) | fair (locator) | no (translate a name) |
| N2 what (on the key) | yes, letters cryptic | poor (14 px: icons, stacked) | **good** (3 letters, 16 px icons) | **best** (words and values) | as today |
| N3 mode signal | header only | the map is the signal | the map is the signal | the map is the signal | header only |
| N4 dead keys shown | no | **yes** | yes (noisy for half-maps) | yes, near the span | no |
| N5 home positions | partly, by accident | shows them | shows them | shows them | names them |
| N6 fits | yes | **yes, 60..80 px** | uses the panel (~120 px) | uses the panel | yes |
| N7 D2's grammar | no | yes | **yes, closest** | yes | no |
| NAME (F1) | poor | fair (stacked) | **good** | fair (blacks only) | — |
| DRUM grid (F2) | poor (hidden keys) | **best** (steps over keys) | doesn't fit | — | fair (footer) |
| FX live (F3) | fair | good (icons) | **good** | — | fair |
| EDIT engine (F4) | poor (no names) | poor (14 engine names) | **good** | — | fair |
| GLO pairs (F5) | fair | good | **good, with the move** | — | fair |
| REC (F6) | good | fair | fair | **good** | good |
| SHIFT (F7) | no keys | **D2 + strip** | too tall | — | — |
| Cost | — | widget 1 d + ½ d a screen | widget 1 d + ½ d a screen | +½ d | ½ d |

## 7. Recommendation

> **Round 3 replaces the size table below** with octave rows (R3.6), **round 4 updates it again (R4.7)**, and
> **round 5 is the latest (R5.7)**. The
> rules, the master map, SHIFT and the LEDs stay.

**Build one "key map" widget (`ui_keys.c`) with three sizes, and four rules.**

| Screen | Size | Why |
|---|---|---|
| NAME | **K2** | Words fit; the pills keep their shape; the black keys show in place. |
| FX, GLO, EDIT SET, SEQ TOOLS | **K2** | Maps of actions; words and 16 px icons fit; same look as D2. |
| GLO | K2, **with SOLO moved next to MUTE** | A track is a pair of keys. |
| DRUM grid, PERFORM | **K1** | The keys are a row of 16 steps or slots: put each column over its key. |
| REC SET | **K3** (span) or keep today's rows | 4 keys. Today's rows are nearly fine; K3 if all layers must look alike. |
| SEL SET | **K3** (one octave) | The keys set the root by name. Drop the scale tiles (KNOB 2's card shows the scale). |
| SHIFT map | **D2 + K1 strip** | One picture of the whole unit. |
| NOTES, SLICES | none | The keys play. The footer says the special part ("KEYS: PICK"). |

**The four rules** (section 4): the state grammar shared with D2; the key map *is* the "keys are buttons" signal;
fixed home positions (tracks on black 1..6, lanes on 1..8, ◀ ▶ on D#5 F#5, HOLD on C#5, small maps from F3); footers
point at the drawing and never use a bare letter.

**Not recommended:** K4 as the pattern. Its full key names ("C#5") are the text fallback for messages only.

**A staged path:**
1. The widget and NAME in K2 (the owner's worst case). About 1.5 days. Try it on the unit.
2. The DRUM grid in K1 (F2, the most frequent use). About 1 day.
3. The layers in K2, GLO's move, SEL and REC in K3. About 2.5 days.
4. The SHIFT map: D2 plus the strip, once D2 is built.

**Round 2 update.** The widget and the sizes stay. Add:
- **The master map** (R2.2) as the fifth rule, replacing round 1's home positions: OP1..OP6 tracks, OP1..GLO lanes,
  MONO / POLY ◀ ▶ (EDIT: the voice), the unlabelled key HOLD FOR MORE, G5 DELETE.
- **The printed labels drawn over the black keys** in every K2 map (KA 5). In K1 (the strip) there is no room: the
  labels go only where a black key's job comes from them.
- **SHIFT:** LOCK on every layer button, EDIT included; SHIFT + G5 / E5 / F5 = DELETE / COPY / PASTE; SHIFT + OP1..OP6
  = the track; **SHIFT + F#5 = MENU, and letting go of HOME opens nothing.**
- **The LEDs from the same `ka[]` states** (R2.5): dark, glow (a job that is off), mid (can press), lit (on), breath
  only for the one next key, blink for a key that keeps time.
- **EDIT's black keys get their printed jobs**: operators on FM6, glide, mono / poly.

New order of the staged path: **0. MENU and SHIFT + EDIT first** (about 1 day, no drawing needed: the owner's
daily trap), then 1..4 as above with the master map, then the LEDs (about 1 day).

## 8. Open questions for the owner

1. **K2 or K1 for NAME?** K2 (recommended) keeps the 3-letter groups readable. K1 is exact but stacks the letters.
2. **The DRUM grid without lane names at the left (K1).** The lane names move onto the black keys. Is reading a row's
   lane by its order acceptable? If not, K1 could keep a narrow name column and shrink the steps to 13 px, losing
   exact alignment.
3. **Moving GLO's keys** (SOLO next to MUTE; ALL FILL TAP to G4 A4 B4). Muscle memory changes for anyone who uses GLO
   today. Worth it?
4. **SHIFT + black key = select track?** A new combo that the strip suggests. Or leave the keys without a SHIFT job
   (all DEAD on the map)?
5. **OCT- / OCT+ in layers.** On FX today they still shift the octave (OCT+ also keeps the macros). Should they never
   shift the octave while the keys are buttons, as rule 4.4 says?
6. **Dead keys: outlines or nothing?** Outlines say "silent here" (honest). Nothing is calmer, especially for GLO and
   REC, which use half the keyboard or less.
7. **SEL SET's scale tiles.** Drop them for the one-octave root picture (K3)? The scale stays on KNOB 2's card.
8. **NAME's black keys:** keep "the same in every octave" (recommended), or give them fixed places (◀ ▶ on D#5 F#5,
   DELETE on C#5)? And swap C#/D# so that DELETE sits at the right of the pair?
9. **The LEDs.** Should the LEDs follow the screen's states exactly (DEAD dark, IDLE breathing, ON/HOT lit)? Today a
   muted track's black key is dark on FX and GLO, like a dead key (section 10).

**Round 2 questions.**

- **R2-1. The MONO / POLY exception.** They are ◀ ▶ everywhere but set the voice in EDIT. Is one exception
  acceptable, or should EDIT's voice go to a knob and MONO / POLY stay arrows even there?
- **R2-2. What do PIT and GLO do on the stock firmware?** Glide for GLO is likely; PIT is unknown. Can the owner check
  on a stock unit? PIT has no job in round 2.
- **R2-3. MENU on SHIFT + F#5** needs two hands. Fine for a rare action, or should a double tap of HOME open MENU too?
- **R2-4. Keys under SHIFT.** Round 2 makes every key silent while HOME is held. Does anyone play with HOME held
  today? (A key pressed by mistake while reaching for HOME would then do a SHIFT job: only the six track keys and the
  four right-hand keys have one.)
- **R2-5. NAME's digits** leave ABC mode (only 123 mode, on F#5). Typing "SONG 2" then needs a mode switch. Fine?
- **R2-6. The LED sweep when a map opens.** Worth running the boot animation at any time (~150 ms, no states shown
  while it runs)? It is the only way to show "the active zone" at a glance with one colour.
- **R2-7. A landmark LED while the keys play:** the selected track's black key at mid on NOTES? It helps orientation
  but shows a map state where the keys are notes.
- **R2-8. Round 1's question 4** (SHIFT + black key = track) is now answered yes; question 8 (NAME's black keys) is
  answered by the master map; question 9 (LEDs follow the screen) is answered by R2.5.

## 9. Implementation plan

**Files.**

| Where | What | Effort |
|---|---|---|
| `firmware/src/ui_keys.c` (new; included by `ui_graph.c` or `felucca.c` after `icons.c`) | the widget: `ka[27]` (word, icon, state, track colour), `ka_strip` (K1), `ka_halves` (K2), `ka_zoom` + `ka_where` (K3), `ka_cell` with the state grammar, the two drawn glyphs (space, delete) | 1 day |
| `firmware/src/ui_name.c` `nm_draw_panel` | NAME in K2 (the prototype's `nm_keys_map`) | 0.5 day |
| `firmware/src/ui_graph.c` `graph_grid` | the DRUM grid in K1: columns at 15 px, lane names on the strip's black keys, ACC and the page keys | 1 day |
| `firmware/src/ui_layer.c` `layer_fx`, `layer_glo`, `layer_edit`, `layer_seq` (`ui_tools.c`), `layer_rec`, `layer_scl`, `layer_perf` | each map fills `ka[]` and calls one size; `W_NOTE` / `B_NOTE` / `bnote` / `lcell` / `l6_*` go | 2.5 days |
| `firmware/src/ui_layer.c` `layer_key`, `GLO_W` | GLO's move (SOLO by `SOLO_MOVED`, ALL FILL TAP to places 8..10); its LEDs (`layer_leds`) | 0.5 day |
| `firmware/src/ui_layer.c` `layer_leds`; `ui_input.c` `grid_leds`, `name_leds` | the LEDs from the same `ka[]` states: one source for screen and LEDs | 0.5 day |
| `firmware/src/ui_layer.c` `draw_shift` | after D2: the keys under the panel; SHIFT + black key = track in `ui_input.c` (with `shift_mark`) if the owner wants it | 1 day |
| `firmware/src/ui_draw.c` footers, `ui_layer.c` `LAYERS[].foot` | the footer words (rule 4.6): "WHITE:", "BLACK:", "C#5 HELD:"; never a bare letter | 0.5 day |
| `DESIGN.md`, `docs/` controls | the home positions and the state grammar as rules | 0.25 day |

**About 7..8 days in all**, or 1.5 days for the first step (NAME).

**Round 2 additions.**

| Where | What | Effort |
|---|---|---|
| `ui_input.c` ~2300, ~2479 (`home_long`) | drop MENU on release; `home_long` goes. HOME held stays SHIFT | 0.25 day |
| `ui_input.c` key press path, `seq.c` `keyboard_block` | under SHIFT the keys are buttons: OP1..OP6 select the track, F#5 MENU, E5 / F5 `sel_copy` / `sel_paste`, G5 the delete / cut that SHIFT + EDIT does today; all call `shift_mark()`; every key silent while SHIFT is held | 0.75 day |
| `ui_input.c` ~2345 (SHIFT + EDIT), ~2664 (SHIFT + OCT- / OCT+) | SHIFT + EDIT = LOCK only; SHIFT + OCT- / OCT+ = plain OCT | 0.25 day |
| `ui_name.c` | NAME's keys on the master map (R2.4): `nm_black_key` and the white groups | 0.5 day |
| `ui_graph.c`, `ui_input.c` grid | ACC on F#5, pages on C#5 D#5 (`GK_ACC`, `GK_PGDN`, `GK_PGUP`) | 0.25 day |
| `ui_layer.c` `layer_key` (EDIT, REC, SEQ TOOLS) | EDIT's black keys (operator page, `P_GLIDE`, `P_VOICE`); REC and SEQ CLEAR on G5 | 0.75 day |
| `ui_keys.c` | the print row over the black keys (KA 5's `ka_print`) | done in the prototype |
| `ui_input.c` `ui_leds`, `layer_leds`, `grid_leds`, `name_leds` | the LED grammar of R2.5 from `ka[]` | 1 day |
| SHIFT map | the KA 5 branch of `draw_shift` (keys under D2's panel, "COG KEY: MENU") | in "the SHIFT map" above |
| `DESIGN.md`, `docs/keystrip.pdf`, README › Controls | the master map; the key strip shows the printed labels and the Skiff job together | 0.5 day |

About **4.5 days more**. The MENU and SHIFT + EDIT fix alone is about 1 day.

**Round 2 tests.**
- MENU: HOME held past HOLD and let go opens nothing; SHIFT + F#5 opens MENU, plays nothing, and the release of HOME
  after it is no HOME tap.
- SHIFT + EDIT locks EDIT on NOTES, FEEL and SONG too; SHIFT + G5 deletes on NOTES / FEEL and cuts on SONG (the
  existing delete and cut tests move to the new key).
- SHIFT + E5 / F5 copy and paste (the existing SHIFT + OCT tests move); SHIFT + OCT- / OCT+ change the octave.
- SHIFT + OP1..OP6 select the track; no key plays while SHIFT is held.
- NAME (`tests/ui_test.c` 2681-2740): rewrite for MONO / POLY cursor, G5 delete, F#5 123, D5 space.
- The grid's ACC and page keys (`grid_leds` 1191-1323 and the grid input tests).
- GLO's move; EDIT's black keys (glide toggles `P_GLIDE`, MONO / POLY set `P_VOICE`, OP*n* opens operator *n* on FM6
  only).
- LEDs: a muted track glows on FX and GLO; only one key breathes on any map.
- `tests/ui_golden.txt`: regenerate.

**Tests to update.**
- `tests/ui_test.c` 2681-2740 (NAME's black keys by octave, `nm_black_key`): unchanged if NAME's keys stay; rewrite
  if open question 8 moves them.
- `tests/ui_test.c` 1191-1323 (`grid_leds`) and 2383 (`layer_leds`): if the LEDs come from `ka[]`, the expected bits
  stay the same; check them.
- GLO's move: a new test in `tests/ui_test.c` or `tests/perform_test.c`, so that SOLO T4 is C4 and ALL is G4.
- SHIFT + black key: a test that it selects the track, calls `shift_mark()`, and doesn't play.
- `tests/ui_golden.txt`: every NAME, layer, DRUM grid and SHIFT picture changes (about 40 hashes). Regenerate.
- The renderer's alignment hooks (`GFX_HOOK_ALIGN`): add hooks to `ka_cell`, as `lcell` has.
- `tools/screens/numbers.tsv`: the screens keep their numbers.

**How the SHIFT map is rebuilt on it.**
1. Take D2's table (`shift_map()`: a job per control, own or everywhere) from the SHIFT document's d2.patch.
2. Draw D2's button cells with `ka_cell`'s state grammar: own = ON, everywhere = IDLE, none = DEAD, HOME = HOT. Then the
   buttons and the keys look alike.
3. Add a 28th..41st "control" to the table: the keys, with `ka[]`. Draw them with `ka_strip` under the panel.
4. Where the panel is too tall (SONG's knob row), drop the knob row into the cards (the SHIFT document's "SHIFT on
   the cards" idea), so the strip keeps 30 px.

**Applying the prototype.** `git apply research/07-firmware/design/key-actions/patches/key-actions.patch`, then
`python3 research/07-firmware/design/key-actions/tools/render.py 0 1 2 3 4 5 6 7 8`. The patch is against ux/research at
deb6eeb. It **includes D2's patch** (the SHIFT map renders build on it), so KA=0 is today's firmware except the SHIFT
map. It is a prototype: no LEDs, no input changes (GLO's move is drawn only), no tests.

## 10. Bugs and oddities found on the way

None is fixed here.

1. **A muted track's black key goes dark, like a dead key** (FX and GLO). `ui_layer.c` `layer_leds` (about line 807,
   815): a black key is `on` when its track sounds and never `can`, so muted means dark. PERFORM breathes a muted
   track instead (833).
2. **GLO's FILL key is named D4 in comments, but it is F4.** `ui_layer.c:91` ("D4 held, FILL") and `:585` ("D4: FILL
   while held"); the code is `GLO_W[7]` = F4 (`:529`). The LED comment at `:813` ("C4, F4 breathe") is also stale.
3. **SEL SET's tiles look like keys but no key picks them** (`layer_scl`, `ui_layer.c:1030`). The keys set the root
   (`:589`).
4. **PERFORM's footer drops "BLACK: MUTE" in SCENE mode,** though the black keys still mute (`draw_layer`,
   `ui_layer.c:1403-1405`). `LAYERS[LAYER_PERF].foot` ("SELECT: LAUNCH", "PRESETS: KEYS") is never drawn, so nothing
   says that PRESETS switches between entries and scenes.
5. **REC SET's footer is cut to "REC"**: the third hint loses its word ("REC: DONE"), see the REC render in section 1.3.
6. **NOTES' footer is cut to "SHIFT + EDIT:…"** when a note is under the cursor (10.1.23).
7. **The DRUM grid's ACC (C#5) and page keys (D#5, F#5) are never named** on screen (`ui_draw.c:660-669`); their LEDs
   are plainly lit whenever there is more than one page, which reads like a state, not a job.
8. **Keys swallowed with no feedback:** in GLO 12 keys, FX 7, REC SET 23, EDIT on a melodic track all 11 black keys
   (`seq.c` `keyboard_block`). They are dark, but the screen doesn't show them.
9. **EDIT's INIT key reads "RESET"** (`ui_layer.c:1158`), while the action and the dialog say INIT.
10. **NAME's comment says the black keys work "in both octaves"** (`ui_name.c:17`). There are three F# keys (F#3, F#4,
    F#5), all ◀.
11. Already in the UI review (P9 and "FX and SEQ TOOLS repeat key letters"): the same letter for two keys on FX, GLO
    and SEQ TOOLS (`W_NOTE`, `ui_layer.c:866`); calibration's "ANY KEY: CANCEL".

Found in round 2:

12. **MENU opens when HOME is let go after the HOLD time, but nothing on screen shows the switch.** The SHIFT map
    shows at 250 ms; `home_long` arms at HOLD (400 ms by default, `panel.c` `HOLD_MS`). Between 250 and 400 ms a
    release does nothing; after it, MENU opens (`ui_input.c` ~2300, ~2479). This is the owner's trap (R2.3).
13. **`home_long`'s comment says "held past 0.7 s"** (`ui_input.c:2256`), but it is the HOLD setting, 300..600 ms.
14. **SHIFT + EDIT has two meanings:** LOCK, or DELETE / CUT on NOTES, FEEL and SONG (`ui_input.c` ~2345).
15. **Breath is on every available key at once** (`layer_leds`: FX up to 14 keys, EDIT up to 15), all in step, so it
    no longer points at anything.
16. **No screen uses the printed black-key labels**, and EDIT on a melodic track swallows all 11 black keys while
    the unit prints OP1..OP6, GLO, MONO, POLY on them.

## 11. The SMK-37 (an afterthought)

The SMK-37 already stands its 16 pads (2 rows of 8) in for the FM-1's 16 white keys whenever the keys show a map
(`smk_ui.c`, `keys_own`). Its keybed's keys 5..31 are the FM-1's 27 keys.
- **Round 2's master map** leans on the black keys and the FM-1's printed labels. The pads have no black keys, and
  the labels are the FM-1's own: on the SMK only the screen's drawn labels would tell the jobs.
- **K2 carries over best.** Its two bands of 8 are the pads' two rows: pad *n* is the white key under band position
  *n*. The black keys exist only on the keybed. On the SMK, K2's black row is "the keybed's black keys", and its white
  row is "the pads, or the keybed's white keys".
- **K1 and the DRUM grid** show 16 steps in one row. The pads show them in 2 rows of 8. The screen and the pads don't
  match, but the keybed still does.
- **What breaks:** the black-key jobs (◀ ▶, HOLD, the lanes) are keybed-only, so the home positions have no pad.
  Today FX's 7-a-row cells already don't match the pads either. The SMK's 10 outer keybed keys would be DEAD in every
  map: K1 doesn't draw them.
- No renders: the host renderer doesn't build with `BOARD_SMK37` (the SHIFT document notes the same).

## 12. Files and how to reproduce

| File | What |
|---|---|
| [patches/key-actions.patch](patches/key-actions.patch) | the prototype: `ui_keys.c` (the widget) and the screens' branches (`#if KA == n`), plus D2's SHIFT map |
| [tools/render.py](tools/render.py) | builds `tests/ui_render.c` with `-DKA=n` (and extra `-D` flags after `--`) and renders every screen to `build/ka/k<n>/ppm/` |
| [tools/make_sheets.sh](tools/make_sheets.sh) | the PNG sheets in img/ from those renders |
| [tools/sheet.py](tools/sheet.py) | lays renders side by side at 2x, no Pillow (from the SHIFT document, `DIR:ID` relative to the first folder) |
| [tools/drawings.py](tools/drawings.py) | the SVG drawings (two from round 1, four from round 2, three from round 3, one from round 4) |
| img/today-*.png | real renders, firmware today |
| img/*-concepts.png | real renders, prototype (first column of each: today) |
| img/r2-*.png | round 2: real renders, today, round 1 and KA 5 side by side |
| img/r3-*.png | round 3: real renders, today, round 2 and KA 6 side by side |
| img/r4-*.png | round 4: real renders, today, earlier rounds and KA 7 side by side |
| img/r5-*.png | round 5: real renders, today, KA 7 and KA 8 side by side |
| [compare/](compare/README.md) | before (today) / after (KA 8) of every changed screen; images in compare/img/ |
| img/drawing-*.svg | drawings |

**Steps:**
1. `build/gen` must exist: copy it from the main checkout if the worktree lacks it (the generators need Pillow).
2. `python3 tools/screens/library.py` renders today's screens to `build/screens/ppm` (used for today's SHIFT map).
3. `git apply research/07-firmware/design/key-actions/patches/key-actions.patch`
4. `python3 research/07-firmware/design/key-actions/tools/render.py 0 1 2 3 4 5 6 7 8`,
   `python3 research/07-firmware/design/key-actions/tools/render.py 2 -- -DKA_GLO_MOVE=1` and
   `python3 research/07-firmware/design/key-actions/tools/render.py 6 -- -DKA_EDIT_ROWS=1`
5. `sh research/07-firmware/design/key-actions/tools/make_sheets.sh`
6. `git checkout -- firmware && rm firmware/src/ui_keys.c` to restore the firmware.
7. `python3 research/07-firmware/design/key-actions/tools/drawings.py research/07-firmware/design/key-actions/img`

Not done in this version:
- No LEDs, no input: GLO's move, SHIFT's keys, MENU and EDIT's black keys are drawn only.
- SEQ TOOLS, REC SET (in KA 5) and PERFORM were not prototyped; the recommendation applies K2 / K1 and the master map
  to them by analogy. EDIT SET is prototyped in KA 5 only.
- No SMK-37 renders.
- Round 3 (KA 6) draws only: tap again in NAME and EDIT is drawn from today's state, not wired; SEQ TOOLS, REC,
  SEL and PERFORM in octave rows were not rendered.
- Round 5 (KA 8) draws only: SEL's scale groups, EDIT's groups and SEQ TOOLS' new key places are not wired to the keys.
  KA 8's REC SET is today's.
