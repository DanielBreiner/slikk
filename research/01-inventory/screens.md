# Skiff on the M-VAVE FM-1: screen inventory (as-is)

This is a factual catalogue of every screen the firmware can show, read from the code on branch `ux/research`. Commit 392c1df is Skiff 2.7.2.

**Sources and conventions**
- Code wins over docs. File references are relative to `firmware/src/` unless they name another directory.
- **Build:** the default FM-1 build.
  - `FELUCCA_FM4 = 0` (core.h:56-58; tools/build.py:226-229), so the DIGITAL engine and its pages are absent.
  - `FELUCCA_SLICE = 1`.
- **SMK-37:** a second board variant exists (smk_ui.c, SMK37.md, `BOARD_SMK37` branches in ui_input.c). It is excluded here.
- **Song building is catalogue-only:** SEQ › SONG, SAVE › PATTERNS, the PERFORM layer, scenes and chains each get just an entry here. Another inventory covers them in depth.
- **"HOLD":** the hold time set in MENU › CONTROL › HOLD, 0.3 / 0.4 / 0.5 / 0.6 s (ui_input.c:2009-2024; ui_layer.c:291). A *tap* acts on release; a *hold* fires when the time passes.
- **Keys:** the FM-1 keybed is **27 keys, F3 to G5** (seq.c:169-179; ui_input.c:1851; manual web/learn/index.html:627).
  - 16 white keys, "places" 0-15: F3 G3 A3 B3 C4 D4 E4 F4 G4 A4 B4 C5 D5 E5 F5 G5.
  - 11 black keys, places 0-10: F#3 G#3 A#3 C#4 D#4 F#4 G#4 A#4 C#5 D#5 F#5.
- **Physical controls:**
  - 14 buttons, as panel.c:12 calls them: FX, SEL (printed SEL, internally `B_SCL`), ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, OCT-, OCT+.
  - 7 endless encoders (panel.c:13): SELECT, ALGORITHM, PRESETS, K1-K4. No encoder has a push switch in the code.
  - The MASTER volume is an analogue pot read by master.c (`master_poll`, main.c:286, 329).

## Contents

0. [Common anatomy](#0-common-anatomy): header, cards, panel, footer, LEDs, page baseline, overlay order
1. [System screens](#1-system-screens): splash, crash, screen off, UPDATE MODE, HARDWARE CALIBRATION
2. [HOME](#2-home): tracks, scope
3. [SHIFT map](#3-shift-map)
4. [Page families](#4-page-families)
   - 4.1 [ENV](#41-env-family)
   - 4.2 [LFO](#42-lfo-family)
   - 4.3 [FX](#43-fx-family)
   - 4.4 [SEL](#44-sel-family)
   - 4.5 [EDIT](#45-edit-family), with per-engine tables and the sheets
   - 4.6 [GLO](#46-glo-family)
   - 4.7 [SAVE](#47-save-family)
   - 4.8 [ARP](#48-arp-family)
   - 4.9 [SEQ](#49-seq-family)
5. [Layers](#5-layers): FX HOLD, GLO SET, SEL SET, EDIT SET, SEQ TOOLS (+ EUCLID), REC SET, PERFORM; locked variants
6. [MENU](#6-menu): DISPLAY, CONTROL, AUDIO, SYSTEM, MIDI tabs; ABOUT; MIDI LEARN mode
7. [NAME](#7-name-text-entry)
8. [Dialogs](#8-dialogs): 16 reachable, 1 unreachable
9. [Transient states and overlays](#9-transient-states-and-overlays): TAKE box, undo box, FREE TAKE picker, count-in, MOMENTARY, step held, messages, "NO X ON Y"
10. [Screen count](#10-screen-count)

---

## 0. Common anatomy

### 0.1 Screen grid
- 240 x 240 (ui.c:280-295, 577-583; DESIGN.md:670-677).
- Header: 24 px.
- K-row: four cards, 57 x 44, at y 28.
- Panel: from y 76, 122 px tall, plus a 16 px footer allowance.
- Footer: one line.
- **MENU › DISPLAY › LARGE ON:** the cards are 104 px tall and the panel starts at y 136 (ui.c:280-295).

### 0.2 Header (ui_blocks.c:1-213)
- **Left, always:**
  - the play-state icon;
  - the REC mark: filled when the selected track is armed, outlined when another track is armed;
  - bar.beat ("1.1" in a mid tone when stopped);
  - BPM, in the accent colour while it changes.
- **Right, the first that applies:**
  - a message, drawn from x 106;
  - a layer title;
  - otherwise: battery, title, project letter box, SEQ mark, octave.
- **Titles:**
  - "SHIFT"; "FREE TAKE".
  - On HOME, the project name.
  - Otherwise `page_head` (ui.c:1352-1374): the page title, the engine's own title on EDIT pages (ui.c:1359-1362), "SOUND SD" on DRUM-X SOUND, and "NOTES 5" / "NOTES 5-8" / "FEEL 5" for the cursor or selection.
- **Project letter box:** carries a dot when there are unsaved changes.
- **SEQ mark:** for example "C · 06 · 2x" or "A-B · 02"; on SONG, "BAR n OF N" or "SONG ON|ONCE".
- **Octave:** shown only when it is not 0.
- **Song progress strip:** runs along the header's foot while a song plays.

### 0.3 K-row cards
- One card per knob, K1-K4: label over value (DESIGN.md rule 1).
- **Dimmed ("dead") cards** (`card_dead`, ui_draw.c:553-571):
  - LFO PHASE, FADE and TRIG on drum engines;
  - LFO RATE when SYNC is on;
  - VOICE 2 SPREAD unless VOICE is POLY or UNISON;
  - FOLLOW MODE and NOTE when FOLLOW is OFF or points at the track itself;
  - FOLLOW NOTE when MODE is FIT;
  - CHORD DIR when STRUM is OFF;
  - DRUM's KICK unless the kit is STD.
- HOME cards are never dimmed (ui_draw.c:858-866).
- **Action columns** (USER, PROJECT, PATTERNS, SLICES, AUTOMATION, SONG) draw "--" when nothing is picked and "[OCT+]" on the picked one (`draw_act_column`, ui_draw.c:544-548).

### 0.4 Panel
- Each page has a graph type from `PAGES[]` (params.c:541-602), drawn by ui_graph.c and its includes: ui_crypt.c, ui_neon.c, ui_quark.c, ui_home.c, ui_pgraph.c.
- Panels are named per screen below. The pixel content of every graph was **not** inventoried (see notes.md).

### 0.5 Footer (`draw_foot`, ui_draw.c:618-819)
- **Default:** track icon, engine name, LIST, sound name, page icon, and "n/m" (page position in the family).
- At a family end, SELECT makes n/m flash (`edge_t`, ui_input.c:1990-2004).
- **Variants:**
  - FREE TAKE;
  - MIDI LEARN line;
  - MOMENTARY ("LET GO: BACK… OCT+: KEEP");
  - SONG ("OCT+ <act>", "BARS a-b", "SOUND <name>");
  - action pages (OCT+ / OCT- hints and n/m; `foot_hint`, ui_draw.c:574-580);
  - grid ("PAGE n/m", "KEYS: STEPS" or "ACCENT");
  - NOTES ("PRESETS: STEP" plus "KEYS: PICK" / "KEYS: WRITE", or "SHIFT + [EDIT] DELETE" / "[EDIT] DELETE");
  - FEEL ("PRESETS: STEP");
  - PATTERN ("PRESETS: DIR");
  - GLO › DELAY ("PRESETS: MODE");
  - HOME ("HOLD [HOME] SHIFT").
- MENU › DISPLAY › HINTS OFF removes the grid and tile hints but not the action-page hints.

### 0.6 LED baseline (ui_input.c:385-460, `ui_leds`)
- **Family button:** lit for the current family. `FAM_BTN` (ui_input.c:57-58) maps HOME to HOME, and both the MIXER and GLO pages to GLO. On a page of its family, ARP shows dark flashes instead.
- **ARP:** flashes on the beat while any track's ARP plays and holds notes, with a longer flash on the bar's first beat (`arp_led`, ui_input.c:208-215).
- **FX:** lit while FX LATCH has an effect or a macro on (ui_input.c:403-404).
- **Layer button:** breathes while its layer map is up (ui_input.c:405-406).
- **REC:** lit while any track is armed; breathes in its own layer; breathes in LEDS INV mode (ui_input.c:407).
- **PLAY:** green while playing; green on each beat during a count-in (ui_input.c:427-429, 444-445).
- **OCT- / OCT+** (`oct_leds`, ui_input.c:132-154):
  - Normally the octave: OCT- lit below 0, OCT+ lit above 0.
  - Dialogs and action pages: OCT- lit, OCT+ breathes when it would do something.
  - NAME: OCT- lit, OCT+ breathes.
  - MENU value row: each breathes while its way has a value to go to.
  - MENU CALIBRATION / ABOUT / MIDI LEARN rows: OCT+ breathes; LEARN CLEAR only while CCs are learned.
  - ABOUT: OCT- lit.
  - SET layer: OCT- lit, OCT+ breathes only if something can be kept.
  - MIDI LEARN mode: OCT+ breathes, OCT- lit when there is a CC to clear.
  - MOMENTARY or FX macros: OCT+ breathes.
- **Keys** (`key_leds`, ui_input.c:335-380; `keys_own` ~:325), one of:
  - a map of their own: NAME, a layer map, the DRUM grid, SLICES;
  - else the keys held and the notes playing (`play_leds`, :239);
  - on SEQ › NOTES while stopped, the cursor step's notes (`step_leds`, :267);
  - MIDI IN notes (`midi_leds`, :220);
  - MENU › CONTROL › SCALE LEDS ON: the scale mid and the root lit (`scale_leds`, :305).
- **Idle glow:** controls that do something glow, depending on MENU › DISPLAY › LEDS (OFF, DIM LO, DIM HI, INV; menu_items.c:184, 391).
- All LEDs are skipped during the power-on sweep (ui_input.c:393).

### 0.7 Page baseline controls
Applies to every parameter page unless a screen below says otherwise (ui_input.c:2177-2678).

| Control | Does |
|---|---|
| K1-K4 | edit the page's four parameters (`edit_param`, ui_input.c:1501-1614). Acceleration per MENU › KNOB ACCEL (`accel`, :474-490). Turns are ignored for 250 ms while a layer opens or closes (ui_layer.c:305-310). |
| SELECT | previous / next page in the family, no wrap (`page_step`, ui.c:1322-1341). If MENU › BPM LOCK is OFF, SELECT is the tempo instead, except on a sheet (ui_input.c:2622-2639). |
| PRESETS | the selected track's sound, previous / next (`presets_turn`, ui_input.c:1945-1984), except on the pages listed in controls.md |
| ALGORITHM | selected track -1 / +1, clamped T1..T6, no wrap (ui_input.c:2620-2621) |
| OCT- / OCT+ | keyboard octave -1 / +1, clamped -3..+3, on the press (ui_input.c:2503-2559) |
| OCT- + OCT+ | both briefly: octave back to 0. Held 2 s: the UPDATE MODE countdown; held 5 s: UPDATE MODE (main.c:333-360). |
| Keys | play the selected track (through SCALE, CHORD, ARP) |
| Family button | tap: that family (ui.c:1273-1298); again: the next page in the family, wrapping. Hold: its layer, where one exists (section 5). |
| HOME | tap: HOME. Held past 250 ms alone: the SHIFT map. Held past HOLD and let go: MENU (ui_input.c:2224-2234, 2371-2384). |
| SAVE | tap: SAVE family. Hold: UNDO (ui_input.c:2424-2427). |
| PLAY | start / stop (`play_press`, ui_input.c:558-571) |
| REC | arm / disarm (`rec_tap`, ui_input.c:535-554) |

---

## 1. System screens

### 1.1 Splash
- **Reach:** power on.
- **What it shows:** `draw_splash` (ui_draw.c; main.c:188) for about 400 ms (main.c:284).
- **Controls:** MIDI IN plays under it, and the MASTER pot is followed. With Skiff Studio's cast it stays until the cast starts (main.c:288).
- **Leave:** automatic, to HOME. With MENU › SYSTEM › RESTORE LAST ON, the last session's music loads under it (main.c:167).
- **LEDs:** the power-on sweep (main.c:132).

### 1.2 Crash screen
- **Shows:** "SKIFF CRASH" on a line at the top (main.c:90), followed by debug text (not inventoried).
- **Reach:** a firmware fault. No user path.

### 1.3 Screen off
- **Reach:** idle for MENU › DISPLAY › SCREEN OFF minutes (NEVER, 5, 15, 30, 60; default 30).
- **Shows:** a dark screen.
- **Leave:** any control. The waking gesture is swallowed, but PLAY still stops the music (ui_input.c:2214-2217).

### 1.4 UPDATE MODE countdown (overlay, highest priority)
- **Reach:** hold OCT- and OCT+ together.
- **Shows (from 2 s):** "UPDATE MODE IN n" with "OCT- OCT+ LET GO TO CANCEL" over everything, MENU and dialogs included (`draw_uboot`, ui_draw.c:1276-1297).
- **Letting go before 5 s:** "UPDATE CANCELLED" (main.c:333-344).
- **At 5 s:** a full-screen "UPDATE MODE" box, then the chip's USB boot loader (main.c:351-359).
- **Over USB:** a SysEx (F0 22 24 35 7D F7) shows "UPDATE MODE (USB)" (main.c:375-384).

### 1.5 HARDWARE CALIBRATION (`panel_setup`, ui_input.c:2680-2767)
- **Reach:** MENU › SYSTEM › CALIBRATION, then OCT+. Or hold OCT- + OCT+ while powering on (main.c:269-272; panel.c:5-6).
- **Header:** "HARDWARE CALIBRATION". Subtitle: "teach each button and knob".
- **Panel:** "PRESS <button>" for each of the 14 buttons, then "TURN RIGHT <encoder>" for each of the 7 encoders. Footer: "ANY KEY: CANCEL".
- **Leave:** any key cancels; 30 s idle gives "SETUP CANCELLED". Finishing saves (main.c:272).
- **Controls:** everything is captured; nothing else works.

---

## 2. HOME

### 2.1 HOME: tracks (default)
- **Reach:**
  - HOME tap from any page (`go_home`, ui.c:1376-1384);
  - OCT- on an action page with nothing picked;
  - a HOME tap in a locked layer, which also unlocks it.
- **Leave:** any family button; MENU through a HOME hold.
- **Header:** the project name as title (ui_blocks.c).
- **Cards:** the engine's four macro parameters, `ENGINES[].knob[4]` (`home_param`, ui.c:2338-2343; core.h:343). They are listed per engine in 4.5. Context-renamed labels show (see notes.md).
- **Panel:** `ui_home.c:1-30`. All six tracks as lanes:
  - number, sound name over engine name, and 16 step cells of the bar the sequencer is in;
  - a note or hit is filled; a tie is half filled;
  - the playing step is marked; a muted track is dimmed;
  - the selected track is drawn larger, as a band.
- **Footer:** "HOLD [HOME] SHIFT" (ui_draw.c:618-819).
- **Controls (deltas from baseline):**
  - K1-K4 edit the macros, with automation capture and MIDI learn (ui_input.c:2640-2676).
  - SELECT, with BPM LOCK ON: no page; it says "BPM LOCKED" / "GLO + SELECT: TEMPO" (ui_input.c:2622-2639; DESIGN.md rule 3). With BPM LOCK OFF it is the tempo.
  - PRESETS: the sound.
  - HOME tap: toggles to the scope (2.2).
- **LEDs:** the HOME button is lit (FAM_BTN[FAM_HOME] = B_HOME).

### 2.2 HOME: scope
- **Reach:** a HOME tap while on HOME (ui_input.c:2498, `ui.home_scope ^= 1`). Another HOME tap returns to the tracks.
- **Panel:** an audio oscilloscope (ui.c:299; ui_home.c:9-10).
- Everything else is as 2.1.

---

## 3. SHIFT map
- **Reach:** hold HOME alone for 250 ms or more. Not shown:
  - over a layer, the MENU, a dialog or NAME;
  - with MENU › HINTS OFF, where a hold past HOLD shows the message "LET GO: MENU" instead (ui_input.c:2371-2386).
- **Leave:**
  - let go of HOME: past HOLD that opens the MENU; before it, it just closes;
  - or press any combo, which acts and closes the map.
- **Header:** "SHIFT". **Footer:** "LET GO: MENU" and the page title (`draw_shift`, ui_layer.c:1479-1516).
- **Panel:** a map of what each control does now (`shift_map`, ui_layer.c:1421-1478).

| Cell | Contents |
|---|---|
| PRESETS | its current job: SOUND / STEP / DIR / MODE / MIX / SLOT / PATTERN / ROW / ENTRY / DRUM / OPERATOR / SLICE |
| SELECT | TEMPO, or on HOME "GLO + SELECT: TEMPO", or PAGE, or ROWS on a sheet (ui_layer.c:1442) |
| ALGO | TRACK (ui_layer.c:1443) |
| KEYS | NOTES or DRUMS |
| OCT | "OCT+ DO IT" on action pages, else "OCT- + OCTAVE" |
| PLAY | START / STOP |

- **Combo list, by page:**
  - **Default:** BUTTONS PAGES · HOLD ONE ITS LAYER · HOLD SAVE UNDO · + SAVE TAKE · + REC REC SET · + BUTTON LOCK.
  - **NOTES / FEEL:** + PRESETS RANGE · + OCT- COPY · + OCT+ PASTE · + SAVE TAKE · + REC REC SET · + EDIT DELETE. NOTES also gets KEYS PICK / KEYS + REC WRITE / EDIT + REC CLEAR. On the DRUM grid: KEYS STEPS · EDIT + REC CLEAR.
  - **SONG:** + PLAY FROM HERE · + EDIT CLEAR.
- **Controls while held:** every SHIFT combo in controls.md fires and closes the map; the MENU is then not opened on release (ui_input.c:2365-2369).

---
## 4. Page families

Each family button opens its family on the page it was last left on. On first use, and when that page is now hidden, it opens on the family's first visible page (ui.c:1273-1298).
- SAVE opens on USER the first time (ui.c:1286-1290).
- Tapping the button again while on the family goes to the next visible page and wraps to the first.
- Opening a family from HOME always lands on the remembered page, not the next one.
- SELECT moves within the family's visible pages and stops at both ends.
- If a family has no visible page on the selected track's engine, its button shows the message "NO <first page title> ON <engine>" and the page stays put (`page_none`, ui.c:1264-1276). For example, ENV on FM6 gives "NO ENV ON FM6".
- If the visible page vanishes because the track or engine changed, the screen moves to the family's first page (or HOME) and says "NO X ON Y" (ui_draw.c:1477-1561).

MENU › DISPLAY › LARGE ON changes two kinds of page (ui.c:559-571; ui_graph.c:1582-1591):
- Parameter pages and HOME get tall cards and a strip panel: scope, ADSR, LFO, steps, mixer, or the page title.
- List, step and sheet pages, and layers, keep their layout with larger labels.

### 4.1 ENV family
- **Button:** ENV. Tap and hold both act as a tap, on release (ui_input.c:2565-2581, `pg_down`/`page_tap`; DESIGN.md:52-65).
- **Hidden** on FM6 (`ownenv`, eng_fm6.c:427) and on DRUM and DRUM-X (`oneshot`, eng_drum.c:508, eng_drumx.c:265). Rules at ui.c:663-668. There the button says "NO ENV ON <engine>".

| Page | Header | K1 | K2 | K3 | K4 | Panel |
|---|---|---|---|---|---|---|
| ENV | ENV | ATTACK | DECAY | SUSTAIN | RELEASE | ADSR graph (`GR_ADSR`) |
| ENV 2 | ENV 2 | ATTACK | DECAY | SUSTAIN | RELEASE | ADSR graph. ENV 2 is the modulation envelope used by MOD routes (params.c:543). |

Controls are the page baseline (0.7). The footer is the default.

### 4.2 LFO family
- **Button:** LFO.
  - Tap: acts on release.
  - Hold: MOMENTARY. While LFO is held, knob turns are temporary; letting go brings the values back and says "BACK" (ui_input.c:82-100, 2208). OCT+ while held keeps them ("KEPT", ui_input.c:2219-2223). See 9.5.
- Visible on every engine. On drum engines PHASE, FADE and TRIG are dimmed (ui_draw.c:553-571).

| Page | K1 | K2 | K3 | K4 | Panel |
|---|---|---|---|---|---|
| LFO | RATE | WAVE | PHASE | FADE | LFO wave graph |
| LFO 2 | SYNC | TRIG | POLARITY | ENV SYNC | LFO wave graph |
| MOD | ROUTE | SOURCE | DEST | AMOUNT | MOD routing panel (`graph_mod`) |

- **MOD K1 ROUTE** runs over 11 routes, 0..10 (params.c:604-609; ui_input.c:1501-1614).
  - The first 7 are fixed routes: LFO DEST and ENV DEST of earlier versions.
  - The last 4 are free slots.
  - K2-K4 edit the chosen route.

### 4.3 FX family
- **Button:** FX. Tap: the page. Hold: the FX HOLD layer (5.1). SHIFT+FX locks it as FX LATCH.
- Visible on every engine.

| Page | K1 | K2 | K3 | K4 | PRESETS | Panel |
|---|---|---|---|---|---|---|
| FX | DIST | CHORUS | DELAY | REVERB | sound | `graph_fx`: the four sends |
| DELAY | SEND | TIME | FEEDBACK | COLOR | **MODE** (card, no footer hint) | delay graph |
| REVERB | SEND | TYPE | SIZE | DAMP | sound | reverb graph |
| DRIVE | DIST | TYPE | TONE | – | sound | drive curve (ui_pgraph.c) |
| INSERT | TYPE | A | B | C | **MIX** (card) | insert graph |
| SLICER | SLICER | PATTERN | RATE | DEPTH | sound | slicer pattern |
| DUCK | BY | DEPTH | RELEASE | – | sound | duck graph |

- **Shared bus parameters.** FX › DELAY's TIME, FEEDBACK and COLOR and FX › REVERB's TYPE, SIZE and DAMP are the *global* bus parameters (params.c:548-551, `G_` ids). They are the same values as on GLO › DELAY and GLO › REVERB. Only SEND is per track.
- **INSERT** labels A, B and C are renamed per TYPE via `page_desc` (params.c:615-658).
- **DUCK BY** skips the track itself (ui_input.c:1501-1614).
- PRESETS shows MODE and MIX as a card on FX › DELAY and INSERT. GLO › DELAY shows MODE as a footer hint instead (ui_draw.c:627-629, 771-772).

### 4.4 SEL family
- **Button:** SEL (internal `B_SCL`). Tap: the page. Hold: the SEL SET layer (5.3).
- **Hidden** on DRUM and DRUM-X: the whole family (ui.c:663-666), so the button says "NO SCALE ON DRUM".

| Page | K1 | K2 | K3 | K4 | Panel |
|---|---|---|---|---|---|
| SCALE | ROOT | SCALE | QUANTIZE | TRANSP | scale graph |
| CHORD | CHORD | VOICING | STRUM | DIR | chord graph. DIR is dimmed when STRUM is OFF. |
| FOLLOW | FOLLOW | MODE | NOTE | – | follow graph. MODE and NOTE are dimmed when FOLLOW is OFF or points at itself; NOTE is dimmed when MODE is FIT. |

FOLLOW skips the track itself (ui_input.c:1501-1614).

### 4.5 EDIT family
- **Button:** EDIT.
  - Tap: the page.
  - Hold: the EDIT SET layer, engine pick on the keys (5.4).
  - Tap on SEQ › NOTES with REC armed: clears the cursor step (9.6).
  - Tap with a step held: clears that step's locks (ui_input.c:2084-2115).
  - SHIFT+EDIT: DELETE on NOTES and FEEL; clears the entry on SONG.
- Headers come from the engine's `page_title` (ui.c:1359-1362), for example "OSC" or "FLT", not "EDIT 1".
- **Page order** (params.c:556-572). Visibility rules are at ui.c:652-680.
  1. EDIT 1
  2. EDIT 2
  3. OPERATOR (FM6)
  4. ALL OPS (FM6)
  5. LANES (DRUM)
  6. SOUND (DRUM-X)
  7. LANE MIX (DRUM, DRUM-X)
  8. SLICES (SLICE)
  9. SAMPLES (SAMPLE on a USR set with samples)
  10. OP1 ENV, OP2 ENV, OP3 ENV, OP4 ENV, OP LEVEL (DIGITAL; FM4 builds only, so never in the default build)
  11. VOICE (not on DRUM or DRUM-X)
  12. VOICE 2 (not on DRUM or DRUM-X)

#### 4.5.1 Pages per engine (default build)

Engines are listed in PRESETS / EDIT-layer order (ENGINE_ORDER, engines.c:127-140). NENG_SHOWN is 14 (core.h:69).

| # | Engine | EDIT pages in order | Count |
|---|---|---|---|
| 1 | ANALOG | EDIT 1 (OSC), EDIT 2 (FLT), VOICE, VOICE 2 | 4 |
| 2 | FM6 | EDIT 1 (OPS), EDIT 2 (PATCH), OPERATOR, ALL OPS, VOICE, VOICE 2 | 6 |
| 3 | PHASE | PHASE, LINE, VOICE, VOICE 2 | 4 |
| 4 | LOFI | CHIP, MOTION, VOICE, VOICE 2 | 4 |
| 5 | SAMPLE | SET, TONE, [SAMPLES: USR set only], VOICE, VOICE 2 | 4-5 |
| 6 | VOICE (formant) | VOWEL, TONE, VOICE, VOICE 2 | 4 |
| 7 | TRIO | OSC, TONE, VOICE, VOICE 2 | 4 |
| 8 | WHEEL | BARS, TONE, VOICE, VOICE 2 | 4 |
| 9 | GRAIN (T1-T4 only) | GRAIN, SPRAY, VOICE, VOICE 2 | 4 |
| 10 | PHYS (T1-T4 only) | BODY, EXCITE, VOICE, VOICE 2 | 4 |
| 11 | NOISE | SOURCE, MOVE, VOICE, VOICE 2 | 4 |
| 12 | SLICE | SLICE, PLAYBACK, SLICES, VOICE, VOICE 2 | 5 |
| 13 | DRUM | KIT, HIT, LANES, LANE MIX | 4 |
| 14 | DRUM-X | KIT, HIT, SOUND, LANE MIX | 4 |

GRAIN and PHYS are refused on T5 and T6 (`eng_allowed`, engines.c:161-164).

#### 4.5.2 EDIT 1 / EDIT 2 knobs, and HOME macros, per engine
"(label X)" means the card renames itself in that context.

| Engine | EDIT 1 header: K1 / K2 / K3 / K4 | EDIT 2 header: K1 / K2 / K3 / K4 | HOME K1 / K2 / K3 / K4 |
|---|---|---|---|
| ANALOG | OSC: WAVE / DETUNE (SYNC when WAVE=SYNC) / MIX (SUB when WAVE=SUB) / NOISE | FLT: CUTOFF / RES / DRIVE / KEYTRK | CUTOFF / RES / ATTACK / RELEASE |
| FM6 | OPS: ALGO (PAT, 1-32) / FEEDBACK / MOD LVL / RATIO | PATCH: MOD ENV / VEL MOD / DETUNE / PATCH (F1-F8, OWN) | MOD LVL / RATIO / MOD ENV / PATCH |
| PHASE | PHASE: WAVE / WAVE2 / DCW / ENV | LINE: DETUNE / LINE / SUB / FOLD | DCW / ENV / DETUNE / RELEASE |
| LOFI | CHIP: CHIP / WAVE / DUTY (WAV#) / CRUSH (DCY) | MOTION: SWEEP / VIBRATO / ARP / TONE | WAVE / DUTY / CRUSH / RELEASE |
| SAMPLE | SET: SET / PITCH / BITS / LOOP | TONE: CUTOFF (0-127) / – / DRIVE / – | SET / CUTOFF / ATTACK / RELEASE |
| VOICE | VOWEL: VOWEL / VOWEL2 / TALK / PITCH | TONE: BUZZ / BREATH / Q / RANDOM | VOWEL / BUZZ / BREATH / TALK |
| TRIO | OSC: WAVE / PITCH2 / PITCH3 / DETUNE | TONE: MODE / CUTOFF / RES / PW | CUTOFF / RES / PW / PITCH2 |
| WHEEL | BARS: REG / SUB / BODY / TOP | TONE: PERC / CLICK / DRIVE / ROTOR | REG / PERC / DRIVE / ROTOR |
| GRAIN | GRAIN: SOURCE / POS / SIZE / DENSITY | SPRAY: PITCH / SPREAD / RANDOM / TONE | POS / SIZE / DENSITY / SPREAD |
| PHYS | BODY: MODEL / STRUCT (HARM/CHRD) / BRIGHT / DAMP | EXCITE: POS (SYMP) / ACCENT / BOW (BEND/BUZZ) / EXCITE | STRUCT / BRIGHT / DAMP / POS |
| NOISE | SOURCE: MODE / COLOR / CUTOFF / RES | MOVE: KEYTRK / DENSITY (LEN) / DRIFT / CRUSH (CLK) | CUTOFF / RES / COLOR / RELEASE |
| SLICE | SLICE: SOURCE / DIV / START / PITCH | PLAYBACK: MODE / RVRS / DECAY / CUTOFF (0-127) | SOURCE / DIV / PITCH / DECAY |
| DRUM | KIT: KIT / PITCH / TONE / DECAY | HIT: SNAP / ACCENT / KICK (dimmed unless STD) / DRIVE | PITCH / TONE / DECAY / SNAP |
| DRUM-X | KIT: MORPH / PITCH / COLOR / DECAY | HIT: NOISE / FM / FOLD / DRIVE | MORPH / PITCH / COLOR / DECAY |
| DIGITAL (FM4 builds only) | OPS: ALG / R2 / R3 / R4 | MOD: IDX / MDEC / FB / – | – |

**EDIT 1 / EDIT 2 panels** (ui_graph.c:2930-2942), by engine:
- WHEEL: drawbars.
- SAMPLE, once the sample is loaded: the waveform.
- FM6: the algorithm.
- ANALOG: an oscillator graph on OSC and a filter graph on FLT.
- Every other engine: the scope.

#### 4.5.3 VOICE, VOICE 2 (melodic engines)

| Page | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| VOICE | VOICE (POLY / MONO / LEG / UNI) | GLIDE | GL MODE (RATE / TIME) | PRIORITY |
| VOICE 2 | ALLOC | DETUNE | SPREAD (dimmed unless POLY or UNI) | – |

#### 4.5.4 FM6 OPERATOR (sheet, header "OPERATOR n")
- Source: ui_fm6.c:31-44, 234-241.
- **PRESETS** picks the operator OP1-OP6, clamped (ui_fm6.c:234). On the SHIFT map, PRESETS reads OPERATOR.
- **SELECT** scrolls the five windows first, then leaves the sheet at either end (ui_input.c:1990-2004; SHEETS at :2774-2780). On the SHIFT map, SELECT reads ROWS.
- Window names are never drawn, only a scroll bar (ui_fm6.c:962-967).

| Window | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| 1 TONE | OUTPUT | RATIO | FINE | DETUNE |
| 2 ENV 1 | RATE 1 | LEVEL 1 | RATE 2 | LEVEL 2 |
| 3 ENV 2 | RATE 3 | LEVEL 3 | RATE 4 | LEVEL 4 |
| 4 KEYS | L CURVE | L DEPTH | R DEPTH | R CURVE |
| 5 MORE | BREAK | KEY RATE | VELOCITY | LFO AMP |

#### 4.5.5 FM6 ALL OPS (sheet)
PRESETS and SELECT work as on OPERATOR.

| Window | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| 1 ALGO | ALGO | FEEDBACK | TRANSP | – |
| 2 PITCH 1 | RATE 1 | PITCH 1 | RATE 2 | PITCH 2 |
| 3 PITCH 2 | RATE 3 | PITCH 3 | RATE 4 | PITCH 4 |
| 4 LFO | WAVE | RATE | FADE | KEY SYNC |
| 5 DEPTH | VIBRATO | VIB SENS | TREMOLO | – |

#### 4.5.6 DRUM-X SOUND (sheet, header "SOUND BD" … "SOUND CB")
- Source: ui_dx.c:23-39, 97-124.
- **PRESETS** steps the lane (the kit sound), clamped. A key struck also picks the lane (ui.c:614-622).
- **SELECT** steps the four windows, then leaves.

| Window | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| 1 | PITCH A | PITCH B | P MOD A | P MOD B |
| 2 | DECAY A | DECAY B | NOISE A | NOISE B |
| 3 | COLOR A | COLOR B | LEVEL | DRIVE |
| 4 | WAVE | FILTER | SNAP | P SHAPE |

#### 4.5.7 LANES (DRUM only)
- **Knobs:** K1 LANE, K2 LEVEL, K3 TUNE, K4 DECAY (`page_desc`, params.c:615-658).
- **Panel:** `graph_lanes`.
- Keys do **not** pick the lane here.

#### 4.5.8 LANE MIX (DRUM, DRUM-X)
- **Knobs:** K1 LANE, K2 LEVEL, K3 PAN, K4 –.
- **Panel:** `graph_lmix`.
- A key struck picks the lane.

#### 4.5.9 SLICES (SLICE only; action page; ui_slice.c)
- **Knobs:** K1 SLICE, K2 POS (s), K3 SPLIT, K4 JOIN.
  - Turning K3 or K4 picks that action; OCT+ does it.
  - OCT- drops the pick, or goes HOME if nothing is picked.
- **PRESETS** picks the slice; a key also picks the slice.
- **Panel:** the slices over the waveform (`graph_slices`).
- **Footer:** the action hints.
- **LEDs:** the keys show their own map.
- Cards are dimmed only for the BREAK source (ui_draw.c:1036).

#### 4.5.10 SAMPLES (SAMPLE on a USR set with samples only)
- **Knobs:** K1 SAMPLE, K2 LEVEL, K3 REVERB, K4 DELAY.
- A key picks the sample.
- **Scope:** `SC_GLOBAL` (params.c:569), so it takes no parameter locks or automation.
- **Panel:** the sample's waveform.

### 4.6 GLO family
- **Button:** GLO.
  - Tap (`open_global`, ui.c:1300-1316): from elsewhere, the GLO page last used (MIXER the first time). On a GLO page it steps MIXER › DELAY › REVERB › CHORUS › GLOBAL › MIXER.
  - Hold: the GLO SET layer (5.2).
  - Held while SELECT turns: the tempo (ui_input.c:2622-2639).
  - Held while PLAY is pressed: RESTART (ui_layer.c:689-706).
- **SELECT** steps MIXER, then DELAY, REVERB, CHORUS, GLOBAL, with no wrap (`page_order`, ui.c:1320-1321).
- **Scope:** MIXER is per track (`SC_TRK`), so ALGORITHM changes which track it shows. The others are global.

| Page | K1 | K2 | K3 | K4 | PRESETS | Panel |
|---|---|---|---|---|---|---|
| MIXER | LEVEL | PAN | REVERB | MUTE (turn right = on; `tracks_edit`, ui_input.c:494-520) | sound | mixer of six tracks (`GR_TRK`) |
| DELAY | TIME | FEEDBACK | COLOR | MIX | **MODE** (footer "PRESETS: MODE") | delay graph |
| REVERB | TYPE (ROOM / SPRING / HALL) | SIZE | DAMP | – | sound | reverb graph |
| CHORUS | RATE | DEPTH | MODE | FEEDBACK | sound | chorus graph |
| GLOBAL | BPM | SWING | – | – | sound | `graph_global` |

**LEDs:** GLO is lit on every one of these pages (FAM_BTN maps both FAM_TRK and FAM_GLO to GLO, ui_input.c:57-58).

### 4.7 SAVE family (PRESETS, USER, PATTERNS, PROJECT)
- **Button:** SAVE.
  - Tap: the family. First use opens USER.
  - Hold: UNDO (9.2).
  - SHIFT+SAVE: TAKE or FREE TAKE (9.1, 9.3).
  - In a layer, SAVE gives no undo and no page (ui_input.c:2310-2345).
- USER, PATTERNS and PROJECT are **action pages**:
  - turning a knob *picks* an action, and the card shows "[OCT+]";
  - OCT+ does it, opening a dialog where one exists;
  - OCT- drops the pick, or goes HOME with nothing picked (ui.c:2451-2473; ui_input.c:2565-2581);
  - PRESETS does K1's job.
  - OCT LEDs: OCT- lit, OCT+ breathing when ready.

#### 4.7.1 PRESETS (sound browser; not an action page)
- **Knobs:**
  - K1 No.: the sound in the list.
  - K2 ENG: the engine, in the 14-engine order. T5 and T6 refuse GRAIN and PHYS.
  - K3 FAV: right stars the sound, left unstars it.
  - K4 LIST: ALL / FAV / BASS / LEAD / PAD / KEYS / PLUCK / DRUM / FX.
  - Source: ui_input.c:1501-1614.
- **PRESETS encoder:** the sound.
- **Panel:** the browse list (`graph_browse`).

#### 4.7.2 USER (user sound slots)
- **Knobs:**
  - K1 SLOT;
  - K2 LOAD;
  - K3 ERASE, one detent further NAME (rename);
  - K4 SAVE.
- **OCT+ results** (`act_do`, ui_input.c:1683-1802):
  - LOAD loads the sound.
  - ERASE opens "ERASE U07?" (8).
  - NAME opens NAME (USER RENAME).
  - SAVE on a used slot opens "OVERWRITE U07?", then NAME. On an empty slot it goes straight to NAME.
- **Panel:** the slot list (`graph_user`).

#### 4.7.3 PATTERNS (catalogue only; song building)
- **Purpose:** the pattern pool.
- **Knobs:** K1 PATTERN, K2 LENGTH, K3 USED, K4 ACTION (CLEAR / EMPTY / UNUSED).
- **OCT+:**
  - CLEAR opens "CLEAR PATTERN nn?";
  - EMPTY opens "EMPTY PATTERN nn?";
  - UNUSED opens "CLEAR n UNUSED?".
  - Messages: "STOP TO CLEAR", "STOP TO EMPTY", "NOTHING UNUSED", "USED BY n ENTRIES", "NOTHING TO EMPTY" (ui_input.c:1715-1740).
- **Panel:** the pool view (`graph_bank`).

#### 4.7.4 PROJECT (project slots A…)
- **Knobs:**
  - K1 SLOT;
  - K2 DELETE, one detent further NAME;
  - K3 LOAD / NEW / CLEAR SONG / CLEAR TRACKS (on an empty slot it starts at NEW);
  - K4 SAVE.
- **OCT+:**
  - DELETE opens "DELETE PROJECT A?";
  - NAME opens NAME (PROJ RENAME);
  - LOAD opens "LOAD PROJECT A?";
  - NEW opens "NEW PROJECT?" (when the music has changed);
  - CLEAR SONG and CLEAR TRACKS open their dialogs;
  - SAVE opens "OVERWRITE PROJECT A?" on a used slot, then NAME (PROJ SAVE).
  - "STOP TO SAVE" when playing (ui_input.c:1760-1800).
- **Panel:** the slot list (`graph_slots`).

### 4.8 ARP family
- **Button:** ARP. Tap: the page. Hold: the PERFORM layer (5.7).
- **LED:** flashes on the beat while an ARP plays; dark flashes while on the ARP page (ui_input.c:401-402).

| Page | K1 | K2 | K3 | K4 | Panel |
|---|---|---|---|---|---|
| ARP | MODE | RATE | OCTAVE | GATE | arp graph |
| ARP 2 | SWING | CHANCE | HOLD | ORDER | arp graph |

### 4.9 SEQ family
- **Button:** SEQ.
  - Tap: the page.
  - Hold: the SEQ TOOLS layer (5.5).
- The step pages are NOTES and FEEL. The header shows the cursor step or the selection range, for example "NOTES 5" or "NOTES 5-8" (ui.c:1352-1374).

#### 4.9.1 NOTES, melodic track: the piano roll
- **Knobs:** K1 PITCH, K2 START, K3 LENGTH, K4 VELOCITY of the selected steps (params.c:586-588).
- **PRESETS:** the step cursor.
  - SHIFT+PRESETS: RANGE, which extends the selection (`sel_shift`, ui_input.c:1896-1910).
  - In step entry, with a chord held: that chord's LENGTH, 1..128 (`entry_len`, ui_input.c:1300-1307).
- **Keys** (ui_input.c:2582-2606):
  - REC off: a key picks or unpicks that note in every selected step (`sel_keys`, :1054-1074). Otherwise "[REC] WRITE STEPS", at most every 10 s.
  - REC armed and stopped: step entry (`seq_entry`, :1846-1892).
  - REC armed and playing: live recording.
- **EDIT tap:**
  - with REC armed: "STEP CLEARED", and the cursor moves on; a run within 1.5 s is one undo (ui_input.c:2057-2064, 2084-2115);
  - with a step held: clears that step's locks.
- **SHIFT combos:**
  - SHIFT+EDIT: DELETE (`sel_delete`, :1251);
  - SHIFT+OCT-: COPY; SHIFT+OCT+: PASTE (a clip of up to 32 steps, :1108-1221).
- **Step held** (the note keys held during step entry) + K1-K4: parameter locks (9.6).
- **Panel:** the roll (`graph_roll`).
- **Footer:** "PRESETS: STEP", plus "KEYS: PICK" / "KEYS: WRITE", or "SHIFT + [EDIT] DELETE" / "[EDIT] DELETE".
- **LEDs:** stopped, the keys show the cursor step's notes (`step_leds`, ui_input.c:262-300); playing, what plays.

#### 4.9.2 NOTES, DRUM / DRUM-X track: the grid
- **Knobs** (`grid_edit`, ui_input.c:1078-1098):
  - K1 LANE;
  - K2 HIT, turn right = on, for the selected steps;
  - K3 ACC, turn right = on;
  - K4 VELOCITY.
- **PRESETS:** the cursor.
- **Keys** (`grid_keys`, ui_input.c:1311-1344):
  - White F3-G5: toggle the selected lane's hit on steps 1-16 of the grid page shown. With ACC held, they toggle the accent.
  - Black keys 1-8 (F#3 G#3 A#3 C#4 D#4 F#4 G#4 A#4): pick the lane.
  - Black 9 (C#5): ACC, held.
  - Black 10 (D#5): grid page down. Black 11 (F#5): grid page up.
  - White keys held + K1-K4: parameter locks on those steps. A press on a hit removes it only on release, and not at all if the key was held for a lock (ui_input.c:1346-1372).
- REC armed: "KEYS RECORD LANES" (ui_input.c:535-554).
- **Panel:** the grid (`graph_grid`).
- **Footer:** "PAGE n/m", "KEYS: STEPS" (or "ACCENT").
- **LEDs:** white keys show the lane's hits on the page, with the playing step inverted; beats are brighter; black keys show the lanes, ACC and the page keys (`grid_leds`, `grid_beats`, `grid_glow`, ui_input.c:156-205).

#### 4.9.3 FEEL
- **Knobs** (`feel_turn`, ui_input.c:1036-1053):
  - K1 CHANCE: OFF / 1-100 %, then the trig conditions -- FILL !FILL 1:2 2:2 1:3 … (core.h:424; ui.c:1217);
  - K2 RATCHET: 1..5;
  - K3 NUDGE;
  - K4 TYPE: OFF / ACCENT / SLIDE / both, one value per turn.
  - All of them act on every selected step.
- **PRESETS:** the step. SHIFT+PRESETS: RANGE.
- **SHIFT combos:** SHIFT+OCT-: COPY; SHIFT+OCT+: PASTE; SHIFT+EDIT: DELETE.
- **Panel:** tiles of each step's value for the last knob turned. On a drum track, the grid (ui_graph.c:2809-2815).
- **Footer:** "PRESETS: STEP".

#### 4.9.4 PATTERN
- **Knobs:** K1 LENGTH, K2 DIV, K3 SWING, K4 GATE.
- **PRESETS:** DIR (the track's play direction).
- **Panel:** the steps (`graph_steps`).
- **Footer:** "PRESETS: DIR".

#### 4.9.5 AUTOMATION (action page; ui_events.c)
- **Rows:** a list of the selected track's locks and automation records, then a final "+ ADD" row. Above the first row is a **top row** for the whole list.
- **K1 ROW:** moves through the rows. Turning past the first row reaches the top row (ui_events.c:124-131).
- **Top row:** K1 ROW ALL; K2 PLAY ON/OFF (`motion_set_enabled`); K3 –; K4 CLEAR (turn right picks, left drops).
  - OCT+ with CLEAR picked opens "CLEAR Tn AUTOMATION?" (ui_events.c:132-138, 205-210).
- **On a record:**
  - K2 STEP: moves the record to the next free step, one detent each.
  - K3 PARAM: changes to the next free parameter, at the sound's own value.
  - K4 VALUE: turning left past the lowest value arms **DELETE**; turning right disarms it (ui_events.c:152-195).
  - OCT+ with DELETE armed deletes the record ("NOTHING TO DELETE" if none).
  - Otherwise OCT+ turns a LOCK into AUTO and back: "NOW A LOCK" / "NOW AUTOMATION" (ui_events.c:201-247).
- **On + ADD:**
  - K2 STEP and K3 PARAM choose where the new lock goes.
  - OCT+ adds it: "LOCK ADDED", "ALREADY LISTED", or "AUTOMATION FULL".
- **The OCT+ card** reads ADD / DELETE / AUTO / LOCK (`ev_act_name`, ui_events.c:100-109).
- **OCT-:** drops DELETE or CLEAR, or goes HOME.
- **PRESETS:** K1's job (the row).
- **Panel:** `graph_events`. With a step held elsewhere, the locked parameters' cards (ui_draw.c:849-1192).

#### 4.9.6 SONG (catalogue only; song building)
- **Purpose:** the per-track song lists. Entries A-P each pick a pattern, a rest or a sound change, and a repeat count.
- **Knobs** (`song_knob`, ui_input.c:1472-1499):
  - K1 ENTRY: A-P.
  - K2 pick: --, NEW, REST, 01..64, NEW, COPY, COPY+, CLEAR, SOUND, NO SOUND.
  - K3 REPS: CHAIN below 1x, then 1..16.
  - K4 SONG: OFF / ON / ONCE.
- **OCT+:** the pick's action, named in the footer (`song_act_name`, ui.c:2399-2556): PLAY, CLEAR, SET NO SOUND, SET SOUND x, SET REST, NEW nn, COPY A-B TO F-G, COPY nn TO mm AT F, SET nn.
- **OCT-:** `song_back`.
- **SHIFT combos:**
  - SHIFT+PLAY: FROM HERE (`song_from`);
  - SHIFT+EDIT: clears the entry without a dialog ("Tn E CLEARED" / "Tn E EMPTY", ui_input.c:1630-1643);
  - the CLEAR pick + OCT+ opens "CLEAR ENTRY C?" (ui_input.c:581-593).
- **PRESETS:** the entry.
- **Panel:** the rows (`graph_song`).
- **Footer:** "OCT+ <act>", "BARS a-b", "SOUND <name>".
- **Header:** "BAR n OF N" or "SONG ON|ONCE", plus the progress strip.

---
## 5. Layers

Layers are drawn over the page, below dialogs and NAME (ui_draw.c:1477-1561). They are defined in the LAYERS table (ui_layer.c:53-65).

### 5.0 Rules common to all layers
- **Open:**
  - Tapping a layer button opens its page family as usual.
  - Holding it past HOLD opens the layer's map.
  - Pressing any other control while it is held (a combo) opens the map at once, and the combo acts (`layer_gesture`, ui_layer.c:280-300).
- **Availability:**
  - Every page and every track type: the only exclusion in the code is REC (`ly_avail`, ui_layer.c:106).
  - Not over the MENU, a dialog, UPDATE MODE or NAME (`layer_allowed`, ui_layer.c:103).
  - A second layer button while one is open: "ONE LAYER AT A TIME" (ui_layer.c:138-155).
- **While held** (ui_input.c:2310-2345):
  - keys, knobs and buttons act inside the layer;
  - SAVE gives neither undo nor its page;
  - PRESETS is swallowed, except in PERFORM;
  - ALGORITHM changes the track only in PERFORM and GLO;
  - SELECT is the tempo in GLO, LAUNCH in PERFORM, and nothing elsewhere;
  - PLAY is PLAY, or RESTART in GLO;
  - pressing HOME locks the layer (`layer_home_lock`, ui_layer.c:229-236).
- **Close:** let go of the button. Knob turns are ignored for 250 ms after (ui_layer.c:305-310).
- **Lock:** SHIFT + the button, or the button held + HOME (`layer_shift_lock`, ui_layer.c:205-225).
  - Header: "<X> LOCKED" with a lock icon (ui_blocks.c:150-168).
  - What closes a locked layer (`layer_lock_input`, ui_layer.c:183-198):
    - any button except PLAY, REC, OCT- and OCT+, and SAVE in PERFORM's KEYS SCENE; that button then acts as usual;
    - a HOME tap, which goes HOME;
    - the layer's own button: holding it peeks; letting go closes.
  - SHIFT + its button again unlocks it.
- **SET layers** (GLO, SEL, EDIT, SEQ TOOLS, REC, PERFORM, and FX when latched):
  - a snapshot is taken on opening (ui_layer.c:247-277);
  - OCT- puts back what changed (`layer_oct`, ui_layer.c:721-783);
  - LEDs: OCT- lit, OCT+ breathes only if something can be kept.
- **First-use hint:** a tap shows "HOLD [X]: SHORTCUTS" for about 2 s, until that layer has been opened once (`layer_tap`, ui_layer.c:341-350; stored in `layer_seen`, :75).
- **Panel:** a map of the keys as cells (ui_layer.c:855-870).
  - States: RAISE (available), selected (current value), accent (held), DIM (unavailable; pressing it says why), KEY (a muted track).
  - HOLD cells in a SET layer carry a corner triangle.
- **LEDs:** the layer button breathes; the keys show the layer's map (`layer_leds`, ui_layer.c:801-853).

### 5.1 FX HOLD (FX held)
- **Header:** "FX HOLD" (source "[FX] HOLD", ui_layer.c:55; the header spells keycaps as words, `kc_words`, ui_blocks.c:150-160). **Footer:** WHITE EFFECTS · BLACK MUTE · K1-4 MACROS (ui_layer.c:55).
- **White keys** F3-E5: 14 effects, sounding while held (cells ui_layer.c:861-864; perform.c). F5 and G5 do nothing.

| Key | F3 | G3 | A3 | B3 | C4 | D4 | E4 | F4 | G4 | A4 | B4 | C5 | D5 | E5 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Effect | REPEAT 1/8 | REPEAT 1/16 | REPEAT 1/32 | REVERSE | LPF | HPF | TAPE STOP | FREEZE | OCT UP | OCT DN | GATE (chop) | DUB | FLANGE | VINYL |

  - Cells show icons only, plus the REPEAT division.
  - The manual says REPEAT 1/8 and REVERSE dim below 81 BPM (web/learn/index.html:1792-1826).
- **Black keys** F#3 G#3 A#3 C#4 D#4 F#4: MUTE T1-T6 (`mute_keys`, ui_layer.c:547-572).
  - A tap shorter than HOLD toggles the mute.
  - A hold cuts the track while held.
- **Knobs:** K1 FILTER (-100..100), K2 CRUSH, K3 THROW, K4 DEPTH, or SHIMR when the harmoniser is on (ui_layer.c:639-643).
  - The values return when the layer closes, over MENU › RETURN.
  - OCT+ keeps them ("KEPT", ui_input.c:2219-2223).
- **OCT-:** only when latched (FX LATCH counts as a SET layer, ui_layer.c:117-120), where it turns every effect and macro off: "FX ALL OFF" (ui_layer.c:738-743). In the unlatched FX HOLD, OCT- is not taken by the layer; by the code path it changes the octave (ui_input.c:2503-2559).
- **Locked** (SHIFT+FX): **FX LATCH**.
  - Header "FX LATCH" (source "[FX] LATCH", ui_layer.c:116). FX never shows "LOCKED" (ui_blocks.c:157).
  - Footer: WHITE ON / OFF · BLACK MUTE · OCT- ALL OFF (ui_layer.c:78).
  - White keys toggle effects. The FX button is lit while an effect or macro stays on after the layer closes (ui_input.c:403-404).
- **LEDs:** white keys breathe when available and light when held; black keys are lit for sounding tracks.

### 5.2 GLO SET (GLO held)
- **Header:** "GLO SET" (source "[GLO] SET"); locked: "GLO LOCKED" with a lock icon. **Footer:** PLAY RESTART · OCT- UNDO · GLO DONE. When locked: OCT- UNDO · GLO DONE (ui_layer.c:79).
- **Keys** (ui_layer.c:529-536):
  - white F3 G3 A3 B3 C4 D4: SOLO T1-T6, while held;
  - E4: ALL, unmutes all;
  - F4: FILL, while held;
  - G4: TAP tempo ("TAP 2 MORE", "TAP 1 MORE"; "TAP: CLOCK IS EXTERNAL"; resets after 2 s; `glo_tap`, :372-395);
  - black F#3-F#4: MUTE T1-T6 (as in FX).
- **Knobs:** LEVEL of the four tracks shown (`trk_top`). These are recorded as on MIXER (ui_layer.c:644-652).
- **SELECT:** tempo. **ALGORITHM:** track.
- **PLAY:** RESTART; stopped, it plays; on an external clock, "RESTART: CLOCK EXTERNAL" (ui_layer.c:689-706).
- **OCT-:** puts back the mutes, levels and BPM as they were when it opened: "UNDONE: MIX" (ui_layer.c:766-772).
- **Panel:** `layer_glo` (ui_layer.c:1004-1041).
- **LEDs:** sounding tracks lit; SOLO, ALL, FILL and TAP breathe.

### 5.3 SEL SET (SEL held)
- **Header:** "SEL SET"; locked: "SEL LOCKED". **Footer:** KEYS ROOT · OCT- UNDO · SEL DONE.
- **Keys:** any key sets ROOT.
- **Knobs:** ROOT, SCALE, CHORD, VOICING (LY_SCL, ui_layer.c:68).
- **Panel:** the scales, 4 x 4.
- **OCT-:** "UNDONE: SCALE".
- **LEDs:** the root lit, the scale notes breathing.

### 5.4 EDIT SET (EDIT held)
- **Header:** "EDIT SET"; locked: "EDIT LOCKED". **Footer:** KEYS ENGINE · OCT- UNDO · EDIT DONE.
- **White keys** (ui_layer.c:575-617):
  - places 0-13, F3-E5: the 14 engines in ENGINE_ORDER;
  - F5: INIT, which opens "INITIALIZE SOUND?" and closes the layer.
- **Black keys 1-8, drum track:** toggle the lane mute ("<LANE> MUTED" / "<LANE> ON").
- **Knobs:** K1 ENG, K2 No. (sound), K3 FAV, K4 – (ui_layer.c:653-659).
- **OCT+, drum track:** "ALL LANES ON". **OCT-:** undo.
- **Panel:** `layer_edit` (ui_layer.c:1153-1176).
- **LEDs:** the current engine lit; others and INIT breathe; forbidden engines (GRAIN and PHYS on T5/T6) dark; drum lanes lit when on, breathing when muted.

### 5.5 SEQ TOOLS (SEQ held) and EUCLID
- **Header:** "SEQ TOOLS"; locked: "SEQ LOCKED". **Footer:** KEYS TOOLS · OCT- UNDO · SEQ DONE.
- **Knobs:** LENGTH, DIV, SWING, GATE (LY_SEQ, ui_layer.c:70).
- **White keys:** tools (TL_NAME, ui_layer.c:1183-1184). Availability comes from `tl_cell` (ui_tools.c:26-29).

| Key | F3 | G3 | A3 | B3 | C4 | D4 | E4 | F4 | G4 | A4 | B4 | C5 | D5 | E5 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Tool | CLEAR | REVERSE | SHIFT ← | SHIFT → | RANDOM | COOK | BEAT | EUCLID | lane CLR | lane REV | lane FILL | lane RND | DOUBLE (x2) | HALF (/2) |
| Tracks | all | all | all | all | all | all | drum | all | drum | drum | drum | drum | all | all |

- **Messages** (ui_tools.c:705-793):
  - "SEQUENCE CLEARED", "REVERSED", "SHIFTED LEFT", "SHIFTED RIGHT";
  - "RANDOM BEAT" or "RANDOM NOTES";
  - "COOKED" ("COOKED n"; "NOTHING TO COOK");
  - "BASIC BEAT";
  - "<LANE> CLEARED / REVERSED / EVERY STEP / EVERY 2ND / EVERY 4TH / RANDOM";
  - "DOUBLED: n STEPS", "HALVED: n STEPS" ("64 STEPS: NO ROOM", "1 STEP: NO HALF", "AUTOMATION FULL");
  - a second line, "HOLD [SAVE]: UNDO" (ui_layer.c:398-433).
- **Black keys 1-8, drum track:** pick the lane for the lane tools.
- **OCT-:** "UNDONE: SEQUENCE".
- **EUCLID sub-state** (F4):
  - Knobs: HITS, STEPS, ROTATE, K4 – (`eu_knob`, ui_layer.c:670-671).
  - Footer: EU_FOOT (ui_layer.c:80).
  - OCT+ applies ("EUCLID APPLIED"); OCT- cancels ("EUCLID CANCELLED") (ui_layer.c:726-731). Nothing else on OCT while it is open.
- **LEDs:** tools breathe; the selected lane and an open EUCLID lit.

### 5.6 REC SET (SHIFT+REC only)
- **Reach:** SHIFT + REC. A REC hold never opens it, because REC arms on its press (ui_layer.c:105-106).
  - With SHIFT, the REC map appears once the layer is open.
  - In practice it is opened locked: "REC LOCKED", then closed by REC, by HOME, or by another button.
- **Header:** "REC SET"; locked: "REC LOCKED". **Footer:** KEYS RECORDING · OCT- UNDO · REC DONE.
- **White keys** (`rec_key`, ui_layer.c:487-498):
  - F3: CLEAR. It must be held for HOLD (`rec_clear_poll`, :458-470) and says "HOLD: CLEAR"; then "SEQUENCE CLEARED" or "NOTHING TO CLEAR".
  - G3: CLICK, OFF / REC / ON.
  - A3: COUNT-IN, OFF / 1 BAR / 2 BARS.
  - B3: CLICK LEVEL, LOW / MID / HIGH.
- **Knobs:** K1 CLICK, K2 COUNT-IN, K3 CLICK LVL, K4 FEEL ON/OFF (REC and TAKE keep the played timing; ui_layer.c:663-669; seq.c:360).
- **OCT-:** "UNDONE: REC".
- **Panel:** `layer_rec` (ui_layer.c:1235-1267).
- **LEDs:** CLICK, COUNT-IN and LEVEL lit when on; CLEAR breathes when there is something to clear; REC breathes.

### 5.7 PERFORM (ARP held; catalogue only, song building)
- **Purpose:** launch entries or scenes, stage mutes, and throws.
- **Header:** "PERFORM <LAUNCH>", where LAUNCH is LOOP / BAR / BEAT / NOW (ui.c:253; ui_blocks.c:152-154). The LAYERS source string is "[ARP] PERFORM" (ui_layer.c:61).
- **Footer:** SELECT LAUNCH · PRESETS KEYS · OCT- CANCEL.
- **Encoders** (`perf_encoders`, ui_layer.c:502-517):
  - SELECT: LAUNCH mode ("LAUNCH x").
  - PRESETS: KEYS SCENE / TRACK ("KEYS SCENE|TRACK").
  - ALGORITHM: track.
- **Knobs:** throws: CUT, VERB, DLY, DRV (throw.c; ui_layer.c:660-664).
- **White keys:**
  - A-P: entries of the track (KEYS TRACK), or scenes (KEYS SCENE).
  - SAVE held + key: store the scene. Over a kept scene it opens "OVERWRITE SCENE n?" (bank.c:1606).
- **Black keys:** MUTE T1-T6, staged.
- **OCT+:** keep the throws. **OCT-:** cancel the staged changes ("CANCELLED" / "NOTHING STAGED").
- **Panel:** rows T1-T6, then SCN (`layer_perf`, ui_layer.c:1083-1137).
- **LEDs:** black keys lit for sounding tracks, breathing when muted or staged; white keys show scenes (current lit, used breathing) or entries (playing or staged lit, kept breathing).

---

## 6. MENU

- **Reach:** hold HOME past HOLD, then let go (ui_input.c:2226-2234). It is not available over a dialog or NAME; opening it cancels any open dialog or NAME (ui_input.c:2229-2231).
- It opens on the tab and row last used. On a fresh unit that is DISPLAY › THEME.
- **Leave:**
  - a HOME tap or hold (`menu_close`, ui_menu.c:505-514; ui_input.c:2362-2370), back to the page it was opened over;
  - MIDI LEARN and RESET SETTINGS close it themselves.
- **Header:** "MENU" with the tab names; right side "HOME CLOSE"; the REC mark (`menu_head`, ui_menu.c:179-200).
- **Panel:** six rows, with a scroll bar for longer tabs (ui_menu.c:482-486).
- **Footer:** ALGO TAB · PRESETS ROW · OCT-/+ VALUE (or OCT+ OPEN; MIDI LEARN START/STOP; LEARN CLEAR CLEAR) (ui_menu.c:416-417).
- **Controls** (`menu_input`, ui_menu.c:534-582):
  - ALGORITHM or SELECT: previous / next tab, wrapping. Each tab returns to its last row (ui_menu.c:526-533).
  - PRESETS: previous / next row, wrapping, one row per event (ui_menu.c:520-525).
  - K1-K4 or OCT- / OCT+: the value. Values stop at their ends, except THEME, which wraps (`menu_step`, menu_items.c:421-434).
  - OCT+ on an action row: the action.
  - PLAY: start / stop (ui_input.c:2387-2389).
  - SAVE, REC, the other buttons and the keys do not change the menu. The keys still play notes (ui_input.c:2360).
  - Holding OCT- + OCT+ shows the UPDATE MODE countdown.
- **LEDs:** on value rows, OCT- and OCT+ each breathe when that way has a value. On action rows, OCT+ breathes (ui_input.c:139-144).

### 6.1 DISPLAY (7 rows)

| Row | Values (default) | Source |
|---|---|---|
| THEME | SKIFF, HI-CON, PAPER, CRYPT, NEON, QUARK, + CUSTOM if one is stored; wraps | menu_items.c:243 |
| PLAYHEAD | THEME / LINE | :244 |
| LARGE | OFF / ON | :123 |
| ANIM | ON / OFF | :124 |
| LEDS | OFF, DIM LO, DIM HI, INV (DIM HI) | :184, 251, 391 |
| SCREEN OFF | NEVER, 5 MIN, 15 MIN, 30 MIN, 60 MIN (30 MIN) | :144 |
| HINTS | ON / OFF | :277 |

### 6.2 CONTROL (7 rows)

| Row | Values (default) |
|---|---|
| HOLD | 0.3 s / 0.4 s / 0.5 s / 0.6 s |
| KNOB ACCEL | OFF / ON |
| BPM LOCK | OFF / ON (ON; main.c:274-275) |
| SCALE LEDS | OFF / ON |
| STEP PREVIEW | OFF / ON |
| RETURN | SNAP / 1 BEAT / 1 BAR (1 BAR) |
| KEEP SENDS | OFF / ON |

### 6.3 AUDIO (9 rows)

| Row | Values (default) |
|---|---|
| SPEAKER EQ | FLAT / LOWCUT / BASS+ |
| USB LEVEL | MASTER / FIXED |
| CLICK | OFF / REC / ON |
| CLICK LEVEL | LOW / MID / HIGH |
| COUNT-IN | OFF / 1 BAR / 2 BARS |
| TUNE | -50..+50 CT |
| SYNC OUT | NO SYNC: STEREO / L SYNC: MONO/SYNC / R SYNC: SYNC/MONO |
| SYNC PPQN | 1..24 (2) |
| SYNC INVERT | ON / OFF |

### 6.4 SYSTEM (6 rows in every release build; 7 with FELUCCA_CDC=1)

| Row | Values / action |
|---|---|
| [USB SERIAL] | ON / OFF. Only when built with FELUCCA_CDC=1; tools/build.py:429 sets 0 for every build. |
| RESTORE LAST | ON / OFF |
| CPU | 1 CORE / 2 CORES + load %. Adds ": RESTART" when changed, or ": STOP" while playing (menu_items.c:285-300). |
| CPU CLOCK | 360 MHZ / 320 MHZ. Adds ": RESTART", ": STOP" or ": REFUSED" (menu_items.c:307-318). Reset default: 320 MHz (settings_reset, menu_items.c:381-418). |
| CALIBRATION | OCT+ opens HARDWARE CALIBRATION (1.5) |
| RESET SETTINGS | OCT+ closes the menu and opens "RESET SETTINGS?" |
| ABOUT | OCT+ opens ABOUT (6.6) |

### 6.5 MIDI (16 rows)

| Row | Values / action |
|---|---|
| CLOCK | INT / USB / TRS (params.c:67) |
| CLOCK OUT | ON / OFF |
| MIDI IN | CH1-6 / SEL. Reads "TRACK" when CH1-6 is set and a track has its own channel (menu_items.c:253-256). |
| AUTO CHANNEL | OFF / CH n |
| T1 CHANNEL … T6 CHANNEL (6 rows) | OFF, CH 1..16, CH n EXT |
| NOTES OUT | OFF / KEYS / ALL |
| CC OUT | OFF / ON |
| THRU | OFF / ON |
| REMOTE | OFF / CH n |
| MIDI LEARN | action: OCT+ starts it (the menu closes; "MIDI LEARN ON") or ends it ("LEARN DONE"). Value shows "ON" while active. |
| LEARN CLEAR | "n CC" / "NONE". OCT+ gives "LEARN CLEARED" or "NOTHING LEARNED". |

### 6.6 ABOUT / CREDITS
- **Reach:** MENU › SYSTEM › ABOUT, then OCT+.
- **Header:** "ABOUT / CREDITS".
- **Controls:** PRESETS scrolls; OCT- goes back to the tabs; HOME closes the menu.
- **Footer:** "PRESETS SCROLL". **LEDs:** OCT- lit.

### 6.7 MIDI LEARN mode (not a screen of its own: a state over every page)
- **Reach:** MENU › MIDI › MIDI LEARN, then OCT+.
- **Behaviour** (midi_learn.c:1-10):
  - The pages work as usual.
  - Turning a knob picks that parameter. The next CC heard on any channel is assigned to it.
  - The footer shows the pick and its CC, with "OCT+ DONE".
  - OCT- clears the picked parameter's CC ("<x> CC CLEARED"; "NO CC TO CLEAR"; "TURN A KNOB").
  - OCT+ ends it ("LEARN DONE").
  - Other messages: "CC NOT LEARNABLE", "LEARN FULL" (midi_learn.c:95-173).
- On action pages, OCT goes to `ml_oct` (ui_input.c:2565-2581).
- **LEDs:** OCT+ breathes; OCT- is lit when there is a CC to clear.

---

## 7. NAME (text entry)
- **Reach:**
  - USER: SAVE (empty slot, or after OVERWRITE) or NAME.
  - PROJECT: SAVE (empty slot, or after OVERWRITE) or NAME.
  - Kinds: USER SAVE, USER RENAME, PROJ SAVE, PROJ RENAME (ui_name.c:1-80).
- **Panel:** the field title, for example "SAVE U07" or "NAME PROJECT A", with a "n/12" count; up to 12 characters.
- **Keys** (ui_name.c:241-289):
  - White keys type phone-style groups, cycling within a 0.8 s window: AB CD EF GH IJK LM NO PQ RS TU VW XYZ 123 456 789 0-.
  - In 123 mode: "1234567890-._/#+".
  - Black keys, both octaves: F# cursor left; G# SPACE; A# cursor right; C# DELETE (repeats after 450 ms held, then every 90 ms); D# ABC/123.
- **Knobs:** K1 moves the cursor; K2 changes the character; K3 and K4 do nothing.
- **OCT+:** write. **OCT-:** cancel.
- **What does nothing:**
  - HOME: its tap is never reached, and its hold is disabled (ui_input.c:2224, 2398-2407);
  - SAVE;
  - layers.
- **PLAY:** only stops a running transport.
- **LEDs:** keys that act are lit; the cycling key breathes; OCT- lit, OCT+ breathing.

---

## 8. Dialogs
- **Layout:** title, body line(s), and keycaps OCT- CANCEL / OCT+ <verb> (`confirm_text`, ui_draw.c:1350-1453; drawn by ui_blocks.c:335-472, not read line by line).
- **Controls:** OCT+ does it; OCT- cancels (ui_input.c:2428-2492).
  - PLAY: start / stop (ui_input.c:2387-2389).
  - HOME: no effect, not even a hold for the MENU (ui_input.c:2224).
  - The keys still play notes (ui_input.c:2360).
  - Everything else is ignored.
- **LEDs:** OCT- lit, OCT+ breathing.

| # | Dialog (CF_) | Title / body | Opened from | OCT+ result |
|---|---|---|---|---|
| 1 | OVR_PROJ | OVERWRITE PROJECT A? (+ name) | PROJECT K4 SAVE on a used slot (ui_input.c:1797) | NAME (PROJ SAVE) |
| 2 | OVR_USER | OVERWRITE U07? | USER K4 SAVE on a used slot (:1756) | NAME (USER SAVE) |
| 3 | INIT_SOUND | INITIALIZE SOUND? (DRUM-X: "and the DRUM-X kit") | EDIT layer, F5 (ui_layer.c:595) | sound_init |
| 4 | CLEAR_MOTION | CLEAR Tn AUTOMATION? | AUTOMATION top row, K4 CLEAR (ui_events.c:209) | "AUTOMATION CLEARED" |
| 5 | ERASE_USER | ERASE U07? | USER K3 ERASE (:1750) | erase |
| 6 | ERASE_BANK | CLEAR PATTERN 23? "no entry uses it" | PATTERNS ACTION CLEAR (:1737) | pool_clear |
| 7 | CLEAR_ENTRY | CLEAR ENTRY C? | SONG, CLEAR pick (:592) | song_clear |
| 8 | LOAD_PROJ | LOAD PROJECT A? | PROJECT K3 LOAD (:1789) | load |
| 9 | STORE_SCENE | OVERWRITE SCENE n? | PERFORM, SAVE held + a kept scene key (bank.c:1606) | store |
| 10 | RESET_SET | RESET SETTINGS? "the MENU's; the music stays" | MENU › SYSTEM › RESET SETTINGS (ui_menu.c:565) | "SETTINGS RESET" |
| 11 | ERASE_PROJ | DELETE PROJECT A? | PROJECT K2 DELETE (:1767) | delete |
| 12 | NEW_PROJ | NEW PROJECT? "the music now goes" | PROJECT K3 NEW with changed music (:1782) | new |
| 13 | EMPTY_BANK | EMPTY PATTERN 21? "n entries go quiet" | PATTERNS ACTION EMPTY (:1728) | pool_empty |
| 14 | CLEAR_UNUSED | CLEAR n UNUSED? "patterns no entry uses" | PATTERNS ACTION UNUSED (:1721) | clears them |
| 15 | CLEAR_SONG | CLEAR THE SONG? "its lists; the patterns stay" | PROJECT K3 CLEAR SONG (:1779) | song_wipe, "SONG CLEARED" |
| 16 | CLEAR_TRKS | CLEAR ALL TRACKS? "the patterns stay in PATTERNS" | PROJECT K3 CLEAR TRACKS (:1779) | tracks_wipe, "TRACKS CLEARED" |
| 17 | CLEAR_SEQ | CLEAR T1 SEQUENCE? | **never opened**: no `confirm_open(CF_CLEAR_SEQ…)` call exists (grep across src/) | "PATTERN nn CLEARED" (the default branch) |

---

## 9. Transient states and overlays

### 9.1 TAKE box (SHIFT+SAVE while playing)
- **What it does:** keeps what was played on the selected track over the last pass(es) as steps (`take_commit`, ui_take.c:492-590).
- **Refusals:**
  - "DISARM REC FOR A TAKE" when REC is armed;
  - "PLAY ONE LOOP FIRST";
  - "NOTHING PLAYED".
- **Result:**
  - A box in the panel titled "TAKE KEPT" or "TAKE PARTIAL", with a count line, ", AUTOMATION FULL" when it applies, and a key line (ui_take.c:120-160, 571-589).
  - Header message "TAKE Tn", second line "HOLD [SAVE]: UNDO".
- **Undo label:** "TAKE".

### 9.2 Undo box and undo window (SAVE hold)
- **Undo** (`undo_step`, ui.c:~1881-1910): a ring of 6 copies (UNDO_N, ui.c:1433).
- **Messages:**
  - "UNDO T1 <name>" / "REDO T1 <name>", second line "[OCT-] BACK  OCT+ REDO";
  - "NOTHING TO UNDO" / "NOTHING TO REDO".
- **Box:** the TAKE box in its undo kind, titled "UNDO …" or "REDO …", with keycaps OCT- BACK and OCT+ REDO, plus "HOLD SAVE: UNDO" (ui_take.c:150-170).
- **Undo window:** 180 frames, about 2.7 s (UNDO_WIN, ui.c:1434). Inside it, OCT- undoes further and OCT+ redoes, instead of changing the octave (ui_input.c:2503-2581). Any other message ends the window (ui.c:301).

### 9.3 FREE TAKE picker (SHIFT+SAVE while stopped, after playing notes on the track)
- **Reach:** `free_open`, ui_take.c:417-450.
- **Header title:** "FREE TAKE".
- **Panel:** the track's steps.
- **Cards** (`fr_columns`, ui_draw.c:835-848):
  - K1 GUESS BPM (the candidates);
  - K2 BARS (1 / 2 / 4 / 8);
  - K3 FROM NOTE n;
  - K4 TEMPO SET / KEEP, dimmed on an external clock (`fr_knob`, ui_take.c:452-465).
- **Footer:** OCT+ KEEP, OCT- BACK, PLAY LISTEN / STOP.
- **Controls:**
  - OCT+ or SHIFT+SAVE: keep ("FREE TAKE KEPT").
  - OCT-: put back ("FREE TAKE: BACK").
  - PLAY: plays.
  - Nothing else reacts (ui_input.c:2408-2423).
- **First use:** a once-only hint, "SHIFT + SAVE: FREE TAKE" (`free_hint`, ui_layer.c:325-337).

### 9.4 Count-in
- **Reach:** REC armed with MENU › COUNT-IN set, then PLAY.
- **Overlay** (`draw_countin`, ui_draw.c:1304-1343): "COUNT-IN", "BAR 1 OF 2" or "1 BAR", the cells 4 3 2 1, "recording starts after 1", and "PLAY STOP".
- **LED:** PLAY's green LED flashes on each beat.
- It is not drawn over a dialog or NAME.

### 9.5 MOMENTARY (LFO held)
- While LFO is held, knob turns on the page are temporary (`mom_turn`, ui_input.c:~90-130).
- **Footer:** "LET GO: BACK…", "OCT+: KEEP".
- **Let go:** "BACK" (ui_input.c:2208).
- **OCT+:** keeps them ("KEPT").
- **LEDs:** OCT+ breathes.
- It is not active over the MENU, a dialog, NAME, a layer or UPDATE MODE (ui_input.c:82).

### 9.6 Step held: parameter locks (SEQ › NOTES)
- **How a step is held** (ui_input.c:1346-1372):
  - on the drum grid, white keys held;
  - on the roll, the step being entered (note keys held in step entry).
- **Knobs:** K1-K4 set a lock of the parameter that knob edits on the sound page shown last (`ui.plk_src`). The cards show those four, a locked value bright and the sound's own value dim.
- **EDIT tap:** clears the held steps' locks ("LOCKS CLEARED" / "NO LOCKS").
- **While a song plays:** "STOP TO EDIT".

### 9.7 Messages (header right, about 90 frames; MSG_T, ui.c:781)
- **Two-line messages:**
  - "way" messages (WAY strings, ui.c:806-807), for example "AUTOMATION FULL";
  - `ui_say` pairs, for example "NO ENV ON FM6" or "LAUNCH LOOP".
- **Recurring guidance messages:**
  - "BPM LOCKED" / "GLO + SELECT: TEMPO";
  - "HOLD [X]: SHORTCUTS";
  - "LET GO: MENU";
  - "[REC] WRITE STEPS";
  - "KEYS WRITE STEPS", "KEYS RECORD LANES", "KEYS RECORD LIVE";
  - "PICK WITH A KNOB FIRST";
  - "ONE LAYER AT A TIME";
  - "STOP TO SAVE", "STOP TO CLEAR", "STOP TO EMPTY", "STOP TO EDIT";
  - "UPDATE CANCELLED".
- **Undo labels** come from each action ("RECORDING", "TAKE", "FREE TAKE", the tool names, the FEEL knobs, and others).

### 9.8 "NO X ON Y"
See section 4. It is shown as a message; the page stays where it was. If the page itself vanished, the screen goes to the family's first page or HOME.

---

## 10. Screen count

| Group | Distinct screens | Notes |
|---|---|---|
| System | 6 | splash, crash, screen off, UPDATE MODE countdown, UPDATE MODE / (USB), HARDWARE CALIBRATION |
| HOME | 2 | tracks, scope |
| SHIFT map | 1 | 4 content variants: default, NOTES/FEEL, grid, SONG |
| Pages, default build | 42 | 47 rows in PAGES minus the 5 FM4-only pages. NOTES counts once, though it has two forms (roll and grid). Sheets count once each, though they have 4-5 windows. |
| Layers | 8 | FX HOLD (+ LATCH), GLO, SEL, EDIT, SEQ TOOLS, EUCLID, REC, PERFORM |
| MENU | 7 | 5 tabs, ABOUT, plus the MIDI LEARN state |
| NAME | 1 | 4 kinds |
| Dialogs | 16 | + 1 unreachable |
| Transient | 6 | TAKE box, undo box, FREE TAKE picker, count-in, MOMENTARY, step-held locks |
| **Total** | **89** | Counting the page variants (NOTES grid, 10 sheet windows, 4 locked layers) gives about 105. |
