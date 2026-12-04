# Skiff on the FM-1: inventory notes

This file lists discrepancies, undetermined items and surprises. It is factual only, with no redesign ideas.

**Sources**
- Code: firmware/src/ at commit 392c1df (Skiff 2.7.2); file references are relative to it.
- DESIGN.md at the repo root.
- The Learn manual: web/learn/index.html.

The precedence rule is: code > DESIGN.md > manual.

---

## A. Brief vs code

1. **Keys: 27, not 25.**
   - F3-G5 inclusive is 27 keys: 16 white, 11 black.
   - The code loops over 27 keys in every key handler (ui_input.c:161, 418, 1060, 1314, 1851; seq.c:169-179).
   - The manual agrees: "27 keys" (web/learn/index.html:627).
2. **No encoder press.**
   - panel.c:12-13 defines 14 buttons and 7 encoders, with no push switches. No code reads an encoder press.
   - The brief's "encoder turn/press" therefore has no press column.
3. **MASTER is analogue.** It is read and smoothed by master.c (`master_poll`, main.c:286, 329). It has no other meaning and no screen of its own (not checked for an on-screen indicator).

## B. Code vs DESIGN.md

| # | DESIGN.md says | Code does | Code ref |
|---|---|---|---|
| B1 | Controls table: ENV, LFO hold = "As a tap" (DESIGN.md:52-65) | LFO hold = MOMENTARY: knob turns are temporary, "BACK" on release, OCT+ keeps. Only ENV's hold is a plain tap. | ui_input.c:82-130, 2208, 2219-2223 |
| B2 | SEL tap = SCALE, CHORD only (DESIGN.md:59) | The SEL family is SCALE, CHORD, FOLLOW | params.c:553-555 |
| B3 | Rule 3: "encoders have one job"; ALGORITHM = track (DESIGN.md:13-22) | ALGORITHM is also the MENU tab. SELECT is also the MENU tab (ui_menu.c:526-533, 548), PERFORM's LAUNCH, and a sheet's window scroll. PRESETS has 14 jobs (controls.md). | ui_menu.c:534-582; ui_input.c:1945-1984, 2622-2639; ui_layer.c:502-517 |
| B4 | Family button "again: the next page" (DESIGN.md:54) | True, and it **wraps** to the first page; SELECT does not wrap. From HOME, or from another family, a family button opens the page **last used** in that family, not the first. | ui.c:1273-1298, 1318-1341 |
| B5 | Dialog footer / controls: OCT- cancel "(or HOME, as its footer says)" (DESIGN.md:65) | HOME has no effect in any dialog or in NAME: its tap is never reached and its hold is disabled | ui_input.c:2224, 2398-2407, 2428-2492 |
| B6 | SHIFT map contents (DESIGN.md:24) | On NOTES and FEEL, "+ EDIT DELETE" replaces "+ BUTTON LOCK". On SONG, two cells are swapped for "+ PLAY FROM HERE" and "+ EDIT CLEAR". On NOTES, the OCT and PLAY cells are dropped. | ui_layer.c:1455-1462 |
| B7 | Controls table: no GLO + PLAY, no SHIFT + PLAY (DESIGN.md:52-77) | GLO held + PLAY = RESTART. SHIFT + PLAY on SONG = FROM HERE. | ui_layer.c:689-706; ui_input.c:2509-2515 |
| B8 | OCT- + OCT+ "both held 5 s = UPDATE MODE" | Both pressed briefly reset the octave to 0. The countdown appears at 2 s. At 5 s the unit enters the chip's boot loader. The same two buttons held at **power-on** start HARDWARE CALIBRATION instead. | ui_input.c:2547-2548; main.c:269-272, 333-360 |
| B9 | DRUM-X lane levels on LANES (DESIGN.md:418) | LANES is DRUM-only. DRUM-X levels are on LANE MIX. | ui.c:658-661 |
| B10 | SCALE hidden on the hits (DESIGN.md:551) | On DRUM and DRUM-X the whole SEL family (SCALE, CHORD, FOLLOW) is hidden, and so are the ENV family, VOICE and VOICE 2 | ui.c:663-666 |
| B11 | KICK dimmed on a model kit (DESIGN.md:551) | KICK is dimmed on any kit that is not STD | ui_draw.c:569-570 |
| B12 | FM6 FINE shown as "x14.00" (DESIGN.md:434) | FINE is drawn with no "x" | ui_fm6.c:119-131 |
| B13 | Action cards on SONG and PROJECT (DESIGN.md:535) | Stale. PROJECT K2 is DELETE → NAME and K3 is LOAD / NEW / CLEAR SONG / CLEAR TRACKS. SONG K2 has the pick list. | ui_input.c:1472-1499, edit_param; ui.c:2498-2518 |
| B14 | SONG "after PLAY" (DESIGN.md:184) | Stale per the manual review: SHIFT+PLAY = FROM HERE, and ONCE restarts from the top | ui_input.c:558-571 |
| B15 | PRESETS hint "PRESETS: MODE / MIX" on the pages where PRESETS is repurposed | The footer hint appears only on GLO › DELAY. FX › DELAY and INSERT show a PRESETS card instead. PATTERN shows "PRESETS: DIR"; NOTES and FEEL show "PRESETS: STEP". | ui_draw.c:627-629, 771-772 |
| B16 | LEDs: "REC lit while a track is armed" (DESIGN.md:469-477) | REC breathes, rather than being lit, in its own layer and in LEDS INV mode | ui_input.c:407 |
| B17 | Rule 4: layers by hold (DESIGN.md:23-26) | REC never opens on a hold, because it arms on its press. Its layer is SHIFT+REC only, and opens locked. | ui_layer.c:105-106; ui_input.c:2269-2275 |

## C. Code vs Learn manual (web/learn/index.html)

1. **AUDIO tab.** The manual's AUDIO digest lists 6 rows (about lines 1995-1999). The code has 9 (menu_items.c:80-84). SYNC OUT, SYNC PPQN and SYNC INVERT do not appear anywhere in the manual (grep).
2. **CPU CLOCK and SYSTEM.** The CPU CLOCK default is 320 MHz since 2.7.1 (settings_reset, menu_items.c:381-418). SYSTEM has 6 rows in release builds, because USB SERIAL exists only with FELUCCA_CDC=1 (tools/build.py:429; menu_items.c:10-21). Check the manual's figures against both.
3. **MIDI tab.** It has 16 rows (menu_items.c:85-90). Stale comments in the code itself say "MIDI's ten" (menu_items.c:57; ui_menu.c:238).
4. **Layer titles.**
   - The source strings carry keycap brackets, "[GLO] SET" (ui_layer.c:53-65), but the header renders them in words: "GLO SET", "SEQ TOOLS", "FX LATCH", "PERFORM LOOP" (ui_blocks.c:150-168).
   - A locked layer reads "<X> LOCKED", except FX, which reads "FX LATCH".
   - The PERFORM source string is "[ARP] PERFORM", yet the header is "PERFORM <launch>".
   - The manual's titles are inconsistent with each other (manual review, item Q).
5. **Further items from the manual review** (helper report; the code side was verified where cited above):
   - TAKE: the glossary says "REC armed or not", the body says "REC off". The code refuses TAKE while armed: "DISARM REC FOR A TAKE" (ui_take.c:508-510).
   - "No knob turn is undone" vs PRESETS-turn undo.
   - Shimmer: the manual says it needs OCT UP; another place says OCT UP or DN.
   - EDIT on NOTES is named three ways: "EDIT: DELETE", "STEP CLEARED", "EDIT + REC CLEAR". The code message is "STEP CLEARED" (ui_input.c:2105); the SHIFT map cell is "EDIT + REC CLEAR".
   - "UPDATE MODE" names two different things: the OCT 5 s boot loader and the USB SysEx (main.c:355, 379).
   - Chapter 21 is out of order and chapter 19's title is stale.
   - The glossary defines "Step" and "Project" wrongly.
   - steps.js captures are out of date, and the manual has legacy step ids.
   - The web editor's Shift+Play means "from the top", while on the unit SHIFT+PLAY means FROM HERE, on SONG only (manual:2147 vs ui_input.c:2509-2515).

## D. Code-internal inconsistencies (stale comments, dead paths)

1. **Hold time.** Comments say "0.7 s" (ui_input.c:2006, 2186; ui.c:1399). The real hold is MENU › CONTROL › HOLD, 0.3 / 0.4 / 0.5 / 0.6 s (HOLD_N, menu_items.c:145; ui_input.c:2015; ui_layer.c:291).
2. **GLO layer.** ui_layer.c:91 says "D4 held, FILL" and ui_layer.c:813 says "C4, F4 breathe". The code has FILL on F4 and TAP on G4 (ui_layer.c:529-536).
3. **Renaming.** ui_name.c:5-7 says EDIT on USER / PROJECT renames. Renaming is now the K3 (USER) / K2 (PROJECT) NAME pick, then OCT+ (ui_input.c edit_param; page_tap comment at ui_input.c:2109).
4. **MENU tab count.** menu_items.c:8 says "four tabs"; there are five (MTAB_COUNT, menu_items.c:59).
5. **GLO stepping.** `page_tap`'s comment "MIXER -> GLOBAL -> SYSTEM -> MIXER" (ui_input.c:2088) and `page_step`'s "GLOBAL and SYSTEM: one family" (ui.c:1319) name a SYSTEM page that does not exist. GLO steps MIXER › DELAY › REVERB › CHORUS › GLOBAL (ui.c:1300-1316).
6. **HOME track count.** ui_graph.c:2791 says "the four tracks". HOME draws all six (ui_home.c:2-3). The GLO layer's knobs do drive four tracks' levels (ui_layer.c:644-652).
7. **CF_CLEAR_SEQ.** "CLEAR T1 SEQUENCE?" has an enum (ui.c:369), dialog text (ui_draw.c:1448-1451) and a default branch in the dialog handler ("PATTERN nn CLEARED", ui_input.c:2428-2492). But no `confirm_open(CF_CLEAR_SEQ…)` call exists anywhere in src/ (grep). It is unreachable.
8. **DIGITAL pages.** DIGITAL and its five pages (OP1-OP4 ENV, OP LEVEL) are in PAGES but compiled out of every default build (FELUCCA_FM4 = 0; core.h:56-58; ui.c:678-679). ui_draw.c and ui_graph.c keep FM4 branches.
9. **SLICES dimming.** SLICES dims its cards only for the BREAK source, not PIANO or FUNK (ui_draw.c:1036).

## E. Things that could not be determined (from the code read)

1. **Panel pixel content.** The content of each graph (ui_graph.c, ui_pgraph.c, ui_home.c, and the theme files ui_crypt.c, ui_neon.c, ui_quark.c) is named per page in screens.md but not described pixel by pixel. Theme-specific layout differences (CRYPT, NEON, QUARK) were not inventoried.
2. **Dialog and TAKE box drawing** (ui_blocks.c:335-472): read only through `confirm_text` and `take_box_draw`. Keycap placement was not verified.
3. **FX effects.** perform.c's effect behaviour and the "dimmed below 81 BPM" rule for REPEAT 1/8 and REVERSE come from the manual (web/learn/index.html:1792-1826). The code path that dims them was not located.
4. **SHIFT + ENV / LFO / SEL-family taps.** No SHIFT handler exists for ENV or LFO (ui_input.c:2236-2275). Two things were not traced:
   - whether the page still opens;
   - whether the HOME release that follows is treated as a tap (go HOME) or opens the MENU, because `home_t0` is not marked as a combo for those buttons.
5. **OCT- inside an unlatched FX HOLD.**
   - The layer does not take it (it is not a SET layer, ui_layer.c:117-120).
   - The button switch appears to change the octave (ui_input.c:2528-2551), while OCT+ in the same state says "KEPT" (ui_input.c:2219-2223).
   - Not verified on hardware.
6. **Sheet entry window.** Whether entering a sheet always starts at window 1 or remembers the last window was not traced (ui_input.c:2774-2780).
7. **PATTERNS K2 LENGTH and K3 USED.** Whether these are editable or display-only was not checked (catalogue only; song building).
8. **Song building internals** (bank.c `song_oct`, `song_back`, `entry_ui`, `scene_key`; launch.c; throw.c): not read. These are covered by the other inventory.
9. **MIDI LEARN.** The list of learnable parameters, and which give "CC NOT LEARNABLE", was not enumerated (midi_learn.c:140-150).
10. **Messages.** The full message set is not exhaustively listed: there are about 150 `ui_message` / `ui_way` / `ui_say` call sites. screens.md §9.7 lists the recurring guidance ones.
11. **LEDs.** The LED code was skimmed (ui_input.c:40-460; ui_layer.c:801-853). The idle "glow" per control in each LEDS mode (OFF, DIM LO, DIM HI, INV) was not tabulated.
12. **Splash.** The content of `draw_splash` was not read.
13. **Screen-off wake.** Whether every control wakes the screen equally (keys, encoders, MASTER) was not traced beyond ui_input.c:2214-2217.
14. **Reach counts** assume a fresh `fam_last` state. In use, families reopen on their last page, so real counts depend on history.

## F. Surprising, but as implemented (factual)

1. **Page buttons act on release; REC, PLAY and OCT act on press** (ui_input.c:2503-2563). But OCT acts on release in MENU, dialogs, action pages, NAME, SET layers, MIDI LEARN and FREE TAKE (`oct_taps`, ui_input.c:1806-1822; 2287).
2. **ALGORITHM moves one track per event** however many detents arrive (`s > 0 ? 1 : -1`, ui_input.c:2621). The MENU's PRESETS row move is also one row per event (ui_menu.c:520-525).
3. **The keys keep playing notes over the MENU and over dialogs** (ui_input.c:2360). NAME silences them.
4. **REC on an armed selected track disarms every track,** not just that one. Arming while stopped starts the transport, except on the NOTES roll, where it enters step entry (ui_input.c:535-554).
5. **EDIT's tap changes meaning on SEQ › NOTES when REC is armed:** it clears the cursor step and moves on, instead of opening the EDIT pages (ui_input.c:2091-2108).
6. **SAVE's first tap opens USER, not PRESETS,** although PRESETS is the family's first page (ui.c:1286-1290).
7. **FX › DELAY and FX › REVERB edit the global bus.** Only K1 (SEND) is the track's. TIME, FEEDBACK, COLOR, TYPE, SIZE and DAMP are the same values as GLO › DELAY / REVERB (params.c:548-551).
8. **On HOME, a SELECT turn does nothing but show "BPM LOCKED / GLO + SELECT: TEMPO"** (default BPM LOCK ON). With BPM LOCK OFF, SELECT is the tempo on every page except sheets (ui_input.c:2622-2639).
9. **The SHIFT map does not appear with HINTS OFF.** SHIFT combos still work (ui_input.c:2371-2386).
10. **The same family hold means different things:** ENV = tap; LFO = MOMENTARY; SAVE = UNDO; FX, SEL, EDIT, GLO, ARP and SEQ = layers; REC has none.
11. **HOME's hold has two thresholds:** 250 ms (SHIFT map) and HOLD (MENU on release). A SHIFT combo cancels the MENU (ui_input.c:2236-2275, 2365-2369).
12. **Dialogs and NAME have one way out:** OCT- (HOME does nothing). Opening the MENU (impossible over them) would discard them (ui_input.c:2229-2231).
13. **The undo window repurposes OCT- / OCT+ for about 2.7 s.** During it, an octave change is not possible (ui.c:1434; ui_input.c:2544-2546).
14. **REC FEEL (the REC layer's K4) has no MENU row.** It is reachable only through SHIFT+REC (ui_layer.c:663-669). CLICK, COUNT-IN and CLICK LEVEL exist both in the REC layer and in MENU › AUDIO.
15. **The GLO layer's K1-K4 control the levels of four tracks** (`trk_top`, scrolled by ALGORITHM), not six (ui_layer.c:644-652).
16. **AUTOMATION's DELETE is armed by turning K4 below the parameter's minimum,** then OCT+ (ui_events.c:177-185, 212-216).
17. **The MENU's MIDI IN value reads "TRACK"** when set to CH1-6 and any track has its own channel (menu_items.c:253-256).
18. **RESET SETTINGS sets CPU CLOCK to 320 MHz** (menu_items.c:381-418). A change needs a restart (": RESTART").
19. **GRAIN and PHYS are refused on T5 and T6** (engines.c:161-164). The EDIT layer shows them dark there.
20. **SAMPLES (EDIT family) exists only for SAMPLE on a USR set with samples** (ui.c:662-663). It is `SC_GLOBAL`, so it takes no locks or automation (params.c:569).
21. **The same physical gesture means two things:** OCT- + OCT+ held at power-on means HARDWARE CALIBRATION; held 5 s while running means UPDATE MODE (main.c:269-272, 333-360).
22. **First-use hints are stored in unused preset memory:** `layer_seen` in favorites.factory[15][31] (ui_layer.c:75), and the MIDI LEARN map in engine DIGITAL's favourites row (midi_learn.c:11). This is not a UI behaviour, but it determines when "HOLD [X]: SHORTCUTS" stops appearing.

## G. Variant noted, not inventoried
- **SMK-37 Pro board variant:** smk_ui.c, SMK37.md, SMK37_UX.md, and `BOARD_SMK37` branches.
- It has a KNOB BANK button acting as SHIFT (ui_input.c:2242-2255), a KEY VELOCITY menu row (menu_items.c:76-78), no LEDS row, and USR1-only DRUM kits.
- It is excluded from this inventory as briefed.
