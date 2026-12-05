# The keys as buttons: drawing them where they are (design, first version, 2026-12-05)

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

Contents: [1 Today](#1-today-where-the-keys-are-buttons) · [2 Problems](#2-the-problems) ·
[3 How it is used](#3-how-it-is-used) · [4 Rules for every design](#4-rules-for-every-design) ·
[5 Concepts](#5-the-concepts) · [6 Comparison](#6-comparison) · [7 Recommendation](#7-recommendation) ·
[8 Open questions](#8-open-questions-for-the-owner) · [9 Implementation](#9-implementation-plan) ·
[10 Bugs found](#10-bugs-and-oddities-found-on-the-way) · [11 SMK-37](#11-the-smk-37-an-afterthought) ·
[12 Files](#12-files-and-how-to-reproduce)

**Picture labels.** Every picture is one of three kinds:
- **Real render, firmware today:** the screen library's renderer (`tests/ui_render.c`) on the code as it is (ux/research
  at deb6eeb). Shown at 2x.
- **Real render, prototype:** the same renderer with [patches/key-actions.patch](patches/key-actions.patch) applied,
  compiled with `-DKA=1..4` to pick the concept. These are the real fonts, colours and pixels of the 240x240 screen.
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
`python3 research/07-firmware/design/key-actions/tools/render.py 0 1 2 3 4`. The patch is against ux/research at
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

## 11. The SMK-37 (an afterthought)

The SMK-37 already stands its 16 pads (2 rows of 8) in for the FM-1's 16 white keys whenever the keys show a map
(`smk_ui.c`, `keys_own`). Its keybed's keys 5..31 are the FM-1's 27 keys.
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
| [tools/drawings.py](tools/drawings.py) | the two SVG drawings |
| img/today-*.png | real renders, firmware today |
| img/*-concepts.png | real renders, prototype (first column of each: today) |
| img/drawing-*.svg | drawings |

**Steps:**
1. `build/gen` must exist: copy it from the main checkout if the worktree lacks it (the generators need Pillow).
2. `python3 tools/screens/library.py` renders today's screens to `build/screens/ppm` (used for today's SHIFT map).
3. `git apply research/07-firmware/design/key-actions/patches/key-actions.patch`
4. `python3 research/07-firmware/design/key-actions/tools/render.py 0 1 2 3 4` and
   `python3 research/07-firmware/design/key-actions/tools/render.py 2 -- -DKA_GLO_MOVE=1`
5. `sh research/07-firmware/design/key-actions/tools/make_sheets.sh`
6. `git checkout -- firmware && rm firmware/src/ui_keys.c` to restore the firmware.
7. `python3 research/07-firmware/design/key-actions/tools/drawings.py research/07-firmware/design/key-actions/img`

Not done in this version:
- No LEDs, no input: GLO's move and SHIFT + black key are drawn only.
- EDIT SET, SEQ TOOLS and PERFORM were not prototyped; the recommendation applies K2 / K1 to them by analogy.
- No SMK-37 renders.
