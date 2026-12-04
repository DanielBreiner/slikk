# Skiff on the FM-1: reach from HOME (as-is)

## Method
- **Start:** HOME, transport stopped, T1 selected, nothing armed, no layer, no MENU.
- **Fresh state assumed:**
  - **Families:** no family has been visited since power-on, so each opens on its first visible page. SAVE is the exception and opens USER the first time (ui.c:1286-1290).
  - **Families remember their last page** (`fam_last`, ui.c:303, 1295). After use, the real cost depends on history and can be lower or higher.
  - **MENU:** it opens on the tab and row last used (ui_input.c:2229). On a fresh unit that is DISPLAY › THEME.
- **What one action is:**
  - One button press, tap or hold.
  - One encoder detent.
  - A combo counts each control it uses. For example, SHIFT+SAVE is 2: HOME held, then SAVE.
  - Holding a button down for the duration of a combo counts once.
- **When the feature is reached:**
  - For a **parameter**: when its card is on screen, so the next knob detent edits it. Value detents (for example, turning BPM to 140) are not counted.
  - For an **action**: when it has been done, with every pick, OCT+ and dialog confirmation counted.
  - For a **list item** that must be chosen before anything else works (a slot, an entry, a lane, an operator, a route, a sheet window): every detent to that item is counted, at its worst position unless stated otherwise.
- **Acceleration:** detents assume MENU › KNOB ACCEL OFF. With it on, long lists can take fewer detents (`accel`, ui_input.c:474-490).
- **Engine-specific pages** assume the track already has that engine. Otherwise, add 2 actions to change engine: EDIT held + a white key.
- **Wrapping:**
  - MENU tabs and rows wrap, so the shorter direction is used (ui_menu.c:520-533).
  - Family buttons wrap.
  - SELECT does not wrap.
- **Excluded:** song building (SONG, PATTERNS, PERFORM, scenes) is listed briefly at the end. Another inventory covers it.

## 1. Every feature and parameter, deepest first

| Actions | Feature / parameter | Shortest path | Source |
|---|---|---|---|
| 13 | DRUM-X SOUND, window 4 (WAVE, FILTER, SNAP, P SHAPE) for the 8th lane | EDIT x3 (SOUND) + SELECT x3 + PRESETS x7. Using a key to pick the lane instead: 7. | ui_dx.c:23-39, 97-124; ui.c:614-622 |
| 13 | LFO › MOD, the last free route (route 11) | LFO + SELECT x2 + K1 x10 | params.c:604-609 |
| 12 | FM6 OPERATOR, window 5 MORE (BREAK, KEY RATE, VELOCITY, LFO AMP) for OP6 | EDIT x3 + SELECT x4 + PRESETS x5 | ui_fm6.c:31-44, 234 |
| 11 | FM6 OPERATOR, window 4 KEYS, for OP6 | EDIT x3 + SELECT x3 + PRESETS x5 | same |
| 11 | DRUM LANE MIX, 8th lane, picked by K1 | EDIT x4 + K1 x7. Using a key: 5. | params.c:615-658 |
| 10 | DRUM LANES, 8th lane (LEVEL, TUNE, DECAY) | EDIT x3 + K1 x7. Keys do not pick the lane here. | screens.md 4.5.7 |
| 10 | MENU › MIDI › T5 CHANNEL | HOME hold + ALGO x1 + PRESETS x8 | menu_items.c:59-112 |
| 9 | MENU › MIDI › T4 CHANNEL / T6 CHANNEL | HOME hold + ALGO x1 + PRESETS x7 | same |
| 9 | PROJECT › CLEAR TRACKS (used slot) | SAVE + SELECT x2 + K3 x4 + OCT+ + OCT+ (dialog) | ui.c:2498-2504; ui_input.c:1778-1779 |
| 8 | FM6 ALL OPS, window 5 DEPTH (VIBRATO, VIB SENS, TREMOLO) | EDIT x4 + SELECT x4 | ui_fm6.c |
| 8 | MENU › MIDI › T3 CHANNEL, NOTES OUT | HOME hold + ALGO x1 + PRESETS x6 | |
| 8 | PROJECT › CLEAR SONG (used slot) | SAVE + SELECT x2 + K3 x3 + OCT+ + OCT+ | |
| 8 | AUTOMATION › CLEAR (whole track) | SEQ x4 + K1 x1 left (top row) + K4 x1 right + OCT+ + OCT+ | ui_events.c:124-138, 205-210 |
| 8 | FM6 OPERATOR, window 1 TONE, OP6 | EDIT x3 + PRESETS x5 (each further window: +1 SELECT) | ui_fm6.c:234 |
| 7 | FX › DUCK (BY, DEPTH, RELEASE) | FX + SELECT x6 (or FX x7) | params.c:552 |
| 7 | MENU › AUDIO › COUNT-IN, TUNE | HOME hold + ALGO x2 + PRESETS x4 | |
| 7 | MENU › MIDI › T2 CHANNEL, CC OUT | HOME hold + ALGO x1 + PRESETS x5 | |
| 7 | MENU › SYSTEM › RESET SETTINGS (done) | HOME hold + ALGO x2 back + PRESETS x2 back + OCT+ + OCT+ | ui_menu.c:565 |
| 7 | MENU › SYSTEM › CALIBRATION (opened) | HOME hold + ALGO x2 + PRESETS x3 + OCT+. At power-on: hold OCT- + OCT+ (2). | main.c:269-272 |
| 7 | PROJECT › LOAD another slot | SAVE + SELECT x2 + K1 x1 + K3 x1 + OCT+ + OCT+ | ui_input.c:1789 |
| 7 | PROJECT › SAVE over the current used slot | SAVE + SELECT x2 + K4 x1 + OCT+ (OVERWRITE) + OCT+ (NAME write) | ui_input.c:1797 |
| 7 + typing | PROJECT › NAME (rename) | SAVE + SELECT x2 + K2 x2 + OCT+ … OCT+ | ui_input.c edit_param |
| 7 | DRUM-X SOUND, window 4, via a key | EDIT x3 + key + SELECT x3 | |
| 6 | FX › SLICER | FX + SELECT x5 | |
| 6 | VOICE 2 on FM6 | EDIT x6. It is the 6th EDIT page on FM6. | params.c:556-574 |
| 6 | MENU › AUDIO › CLICK LEVEL, SYNC OUT | HOME hold + ALGO x2 + PRESETS x3 | |
| 6 | MENU › MIDI › T1 CHANNEL, THRU | HOME hold + ALGO x1 + PRESETS x4 | |
| 6 | MIXER for T6 | GLO + ALGORITHM x5 | |
| 6 | PROJECT › DELETE (current slot) | SAVE + SELECT x2 + K2 x1 + OCT+ + OCT+ | ui_input.c:1767 |
| 6 | PROJECT › NEW (used slot; +1 if the music changed: dialog) | SAVE + SELECT x2 + K3 x2 + OCT+ | ui_input.c:1781-1785 |
| 5 | FX › INSERT | FX + SELECT x4 | |
| 5 | GLO › GLOBAL (BPM, SWING) | GLO x5, or GLO + SELECT x4 | ui.c:1300-1316 |
| 5 | VOICE on FM6; VOICE 2 on 4-page engines | EDIT x5 / EDIT x4 | |
| 5 | MENU › CONTROL › SCALE LEDS, STEP PREVIEW | HOME hold + ALGO x1 + PRESETS x3 | |
| 5 | MENU › AUDIO › CLICK, SYNC PPQN | HOME hold + ALGO x2 + PRESETS x2 | |
| 5 | MENU › SYSTEM › CPU CLOCK | HOME hold + ALGO x2 + PRESETS x2 | |
| 5 | MENU › SYSTEM › ABOUT (opened) | HOME hold + ALGO x2 + PRESETS x1 back + OCT+ | |
| 5 | MENU › MIDI › AUTO CHANNEL, REMOTE | HOME hold + ALGO x1 + PRESETS x3 | |
| 5 | MENU › MIDI › MIDI LEARN (started) | HOME hold + ALGO x1 + PRESETS x2 back + OCT+ | midi_learn.c:1-10 |
| 5 | SEQ › SONG (page; catalogue) | SEQ x5 | |
| 5 | DRUM LANE MIX with lane picked by a key | EDIT x4 + key | |
| 4 | SEQ › AUTOMATION (page) | SEQ x4 | |
| 4 | FX › DRIVE | FX + SELECT x3 | |
| 4 | GLO › CHORUS | GLO x4 | |
| 4 | FM6 ALL OPS (window 1); DRUM / DRUM-X LANE MIX | EDIT x4 | |
| 4 | VOICE 2 on 4-page melodic engines | EDIT x4 | |
| 4 | MENU › DISPLAY › ANIM, LEDS | HOME hold + PRESETS x3 | |
| 4 | MENU › CONTROL › BPM LOCK, RETURN | HOME hold + ALGO x1 + PRESETS x2 | |
| 4 | MENU › AUDIO › USB LEVEL, SYNC INVERT | HOME hold + ALGO x2 + PRESETS x1 | |
| 4 | MENU › SYSTEM › CPU | HOME hold + ALGO x2 + PRESETS x1 | |
| 4 | MENU › MIDI › MIDI IN | HOME hold + ALGO x1 + PRESETS x2 | |
| 4 | MENU › MIDI › LEARN CLEAR (done) | HOME hold + ALGO x1 + PRESETS x1 back + OCT+ | |
| 4 | USER › SAVE to the current empty slot | SAVE + K4 x1 + OCT+ + OCT+ (NAME) | ui_input.c:1756 |
| 4 | USER › LOAD (current slot) | SAVE + K2 x1 + OCT+ (+ K1 detents to the slot, up to 31) | |
| 4 | USER › ERASE (current slot) | SAVE + K3 x1 + OCT+ + OCT+ | ui_input.c:1750 |
| 4 | AUTOMATION › add a lock (list empty) | SEQ x4 + OCT+ (with K2 / K3 choosing step and parameter) | ui_events.c:201-232 |
| 3 | LFO › MOD (route 1) | LFO + SELECT x2 | |
| 3 | FX › REVERB (send, global TYPE, SIZE, DAMP) | FX + SELECT x2 | |
| 3 | SEL › FOLLOW | SEL x3 | |
| 3 | EDIT › VOICE (4-page engines); FM6 OPERATOR (OP1, window 1); DRUM LANES; DRUM-X SOUND (BD, window 1); SLICES; SAMPLES | EDIT x3 | |
| 3 | GLO › REVERB | GLO x3 | |
| 3 | SAVE › PROJECT (page) | SAVE + SELECT x2 | |
| 3 | SEQ › PATTERN (LENGTH, DIV, SWING, GATE; PRESETS: DIR) | SEQ x3. The SEQ TOOLS knobs are also LENGTH DIV SWING GATE: SEQ hold + K = 2. | ui_layer.c:70 |
| 3 | MENU › DISPLAY › LARGE, SCREEN OFF | HOME hold + PRESETS x2 | |
| 3 | MENU › CONTROL › KNOB ACCEL, KEEP SENDS | HOME hold + ALGO x1 + PRESETS x1 | |
| 3 | MENU › AUDIO › SPEAKER EQ | HOME hold + ALGO x2 | |
| 3 | MENU › SYSTEM › RESTORE LAST | HOME hold + ALGO x2 | |
| 3 | MENU › MIDI › CLOCK OUT | HOME hold + ALGO x1 + PRESETS x1 | |
| 3 | SAVE › PRESETS › FAV, LIST | SAVE + SELECT x1 back. Or EDIT hold + K3 for FAV: 2. | |
| 3 | SEQ › NOTES: COPY / PASTE / DELETE | SEQ + HOME held + OCT- / OCT+ / EDIT | ui_input.c:2258-2268, 2534-2543 |
| 3 | SEQ › NOTES: RANGE, a selection of 2 steps | SEQ + HOME held + PRESETS x1 | ui_input.c:1896-1910 |
| 3 | Grid step lock | SEQ + white key held + K | ui_input.c:1346-1372 |
| 3 | REC layer: CLICK / COUNT-IN / CLICK LEVEL (via keys) | HOME held + REC + G3 / A3 / B3 | ui_layer.c:487-498 |
| 3 | INIT SOUND (done) | EDIT held + F5 + OCT+ | ui_layer.c:595 |
| 3 | EUCLID applied | SEQ held + F4 + OCT+ (+ K detents) | ui_layer.c:726-731 |
| 3 | FX LATCH with one effect | HOME held + FX + white key | |
| 3 | Tap tempo | GLO held + G4 x2-3. 3 taps are needed: "TAP 2 MORE", "TAP 1 MORE". | ui_layer.c:372-395 |
| 2 | ENV 2; LFO 2; FX › DELAY; SEL › CHORD; EDIT 2; GLO › DELAY; ARP 2; SEQ › FEEL; SAVE › PRESETS; SAVE › PATTERNS | family + SELECT, or family x2 | |
| 2 | MENU › DISPLAY › PLAYHEAD, HINTS | HOME hold + PRESETS x1 | |
| 2 | MENU › CONTROL › HOLD; MENU › MIDI › CLOCK | HOME hold + ALGO x1 | |
| 2 | Tempo with BPM LOCK ON | GLO held + SELECT | ui_input.c:2622-2639 |
| 2 | RESTART | GLO held + PLAY | ui_layer.c:689-706 |
| 2 | Mute a track / solo / FILL / ALL | GLO held (or FX held, mutes only) + key | ui_layer.c:529-572 |
| 2 | A performance effect (REPEAT, LPF …) | FX held + white key | |
| 2 | FX macros FILTER / CRUSH / THROW / DEPTH | FX held + K | ui_layer.c:639-643 |
| 2 | Engine change | EDIT held + white key | ui_layer.c:575-617 |
| 2 | Sound number / FAV from the EDIT layer | EDIT held + K2 / K3 | |
| 2 | Drum lane mute | EDIT held + black key | |
| 2 | Scale ROOT by key; SCALE, CHORD, VOICING from the layer | SEL held + key / K | |
| 2 | SEQ tool (CLEAR, REVERSE, SHIFT, RANDOM, COOK, BEAT, lane tools, DOUBLE, HALF) | SEQ held + white key | ui_layer.c:398-433 |
| 2 | TAKE (playing) / FREE TAKE (stopped) | HOME held + SAVE | ui_take.c:492-590 |
| 2 | REC SET layer | HOME held + REC | |
| 2 | Lock any layer | HOME held + layer button, or layer button held + HOME | ui_layer.c:205-236 |
| 2 | Redo | SAVE hold + OCT+ (inside the undo window) | ui_input.c:2544-2546 |
| 2 | Step entry armed on NOTES | SEQ + REC | ui_input.c:535-554 |
| 2 | Clear a step during step entry | (armed on NOTES) + EDIT | ui_input.c:2091-2108 |
| 2 | Octave reset | OCT- + OCT+ | ui_input.c:2547-2548 |
| 2 | UPDATE MODE | OCT- + OCT+ held 5 s | main.c:333-360 |
| 1 | ENV; LFO; FX; SEL › SCALE; EDIT 1; GLO › MIXER; SAVE › USER; ARP; SEQ › NOTES | family button | |
| 1 | MENU (DISPLAY › THEME) | HOME hold, then release | ui_input.c:2226-2234 |
| 1 | SHIFT map | HOME hold 250 ms | ui_input.c:2371-2384 |
| 1 | HOME scope | HOME tap (on HOME) | ui_input.c:2498 |
| 1 | UNDO | SAVE hold | ui_input.c:2424-2427 |
| 1 | Each layer map: FX, GLO, SEL, EDIT, SEQ TOOLS, PERFORM | button hold | ui_layer.c:53-65 |
| 1 | MOMENTARY | LFO hold | ui_input.c:82-130 |
| 1 | Sound change | PRESETS x1 | ui_input.c:1945-1984 |
| 1 | Track change | ALGORITHM x1 (T6: 5) | ui_input.c:2620-2621 |
| 1 | Octave | OCT- / OCT+ | |
| 1 | Arm / disarm | REC | |
| 1 | Start / stop | PLAY | |
| 0 | HOME macros K1-K4 (four engine parameters) | on HOME | ui.c:2338-2343 |
| 0 | Play notes | keys | |
| 0 | Volume | MASTER | |

### Song building (catalogue only)

| Actions | Feature | Path |
|---|---|---|
| up to 5 + 15 | SONG entry P | SEQ x5 + K1 (or PRESETS) x15 |
| up to 5 + ~66 | SONG entry's pattern 64 | SEQ x5 + K2 through --, NEW, REST, 01..64 (ui_input.c:1472-1499) |
| up to 2 + 63 | PATTERNS › pattern 64 | SAVE + SELECT + K1 x63 (NPAT 64, core.h:466) |
| up to 2 + 31 | USER slot 32 | SAVE + K1 x31 (UP_SLOTS 32, core.h:71) |
| 1 | PERFORM | ARP hold |
| 2-4 | Store a scene | ARP held + PRESETS to KEYS SCENE + SAVE held + white key (+ OCT+ if overwriting; bank.c:1606) |
| 3 | FROM HERE | SEQ x5 + HOME held + PLAY (so 7 from HOME) |

---

## 2. Features reachable ONLY through a hold or a combo

No tap-only path exists for any of these. Each line gives the gesture and its source.

| Feature | Gesture | Source |
|---|---|---|
| MENU and everything in it (45 MENU rows: DISPLAY 7, CONTROL 7, AUDIO 9, SYSTEM 6, MIDI 16; plus ABOUT and CALIBRATION) | HOME held past HOLD, then released | ui_input.c:2226-2234 |
| SHIFT map | HOME held ≥ 250 ms | ui_input.c:2371-2384 |
| UNDO, redo | SAVE hold; then OCT- / OCT+ inside about 2.7 s | ui_input.c:2424-2427; ui.c:1433-1434 |
| TAKE (keep what was played, while playing) | HOME held + SAVE | ui_take.c:492-590 |
| FREE TAKE picker (stopped) | HOME held + SAVE | ui_take.c:417-450 |
| MOMENTARY (temporary knob changes) and its KEEP | LFO held + K (+ OCT+) | ui_input.c:82-130, 2208, 2219-2223 |
| FX performance effects (14) | FX held + white key | ui_layer.c:861-864 |
| FX macros FILTER, CRUSH, THROW, DEPTH / SHIMR | FX held + K1-4 | ui_layer.c:639-643 |
| FX LATCH | HOME held + FX, or FX held + HOME | ui_layer.c:205-236 |
| Mute by key (tap) / cut (hold) | FX or GLO held + black key | ui_layer.c:547-572 |
| SOLO, FILL, ALL (unmute all), TAP tempo | GLO held + white key | ui_layer.c:529-536 |
| Tempo with BPM LOCK ON (the default), outside GLOBAL | GLO held + SELECT | ui_input.c:2622-2639 |
| RESTART | GLO held + PLAY | ui_layer.c:689-706 |
| Scale ROOT by key | SEL held + key | ui_layer.c:575-617 |
| Engine pick by key | EDIT held + white key | same |
| INIT SOUND | EDIT held + F5, then OCT+ | ui_layer.c:595 |
| Drum lane mutes; ALL LANES ON | EDIT held + black key; EDIT held + OCT+ | ui_layer.c:575-617, 732-736 |
| SEQ tools: CLEAR, REVERSE, SHIFT ←/→, RANDOM, COOK, BEAT, lane CLR / REV / FILL / RND, DOUBLE, HALF | SEQ held + white key | ui_tools.c:705-793 |
| EUCLID | SEQ held + F4, K1-3, OCT+ | ui_layer.c:670-671, 726-731 |
| REC SET layer: CLICK, COUNT-IN and CLICK LEVEL via keys; REC FEEL (K4); hold-to-CLEAR | HOME held + REC | ui_layer.c:437-498, 663-669 |
| REC FEEL (played timing kept) | only in the REC SET layer, K4. No MENU row. | ui_layer.c:663-669 |
| PERFORM: LAUNCH mode, KEYS SCENE / TRACK, throws, staged mutes, entry launching, scenes | ARP held (+ SELECT / PRESETS / K / keys) | ui_layer.c:502-517, 660-664 |
| Scene store | ARP held (KEYS SCENE) + SAVE held + white key | bank.c:1606 |
| Layer lock (any layer) | HOME held + button, or button held + HOME | ui_layer.c:205-236 |
| RANGE selection (NOTES, FEEL) | HOME held + PRESETS | ui_input.c:1896-1910 |
| COPY / PASTE steps | HOME held + OCT- / OCT+ (NOTES, FEEL) | ui_input.c:2534-2543 |
| DELETE selection | HOME held + EDIT (NOTES, FEEL) | ui_input.c:2258-2268 |
| FROM HERE | HOME held + PLAY (SONG) | ui_input.c:2509-2515 |
| SONG entry clear without a dialog | HOME held + EDIT (SONG) | ui_input.c:2265-2266 |
| Parameter locks on steps | white key held (grid), or note keys held in step entry (roll), + K1-4 | ui_input.c:1346-1372 |
| Clear the held steps' locks | step held + EDIT | ui_input.c:2094-2097 |
| Drum accent entry by key | black C#5 (ACC) held + white key | ui_input.c:1311-1344 |
| Chord LENGTH in step entry | chord keys held + PRESETS | ui_input.c:1300-1307 |
| Octave reset | OCT- + OCT+ together | ui_input.c:2547-2548 |
| UPDATE MODE | OCT- + OCT+ held 5 s | main.c:333-360 |
| HARDWARE CALIBRATION at power-on (also MENU, which is itself hold-only) | OCT- + OCT+ held while powering on | main.c:269-272 |
| NAME DELETE auto-repeat | C# held | ui_name.c:241-289 |

**Count.** 35 entries above. Roughly 100 distinct functions sit only behind a hold or a combo: the 45 MENU rows, 14 FX effects, 14 SEQ tools, 6 SOLOs, 6 MUTE keys, and the other items.

**Exceptions:**
- **Both tap and combo:** some layer functions also have a tap path through a page. ROOT, SCALE, CHORD and VOICING are on SEL › SCALE and CHORD. ENG, No. and FAV are on SAVE › PRESETS. LENGTH, DIV, SWING and GATE are on SEQ › PATTERN. Track mute is MIXER K4. Tempo is GLO › GLOBAL K1. The REC settings CLICK, COUNT-IN and CLICK LEVEL are in MENU › AUDIO.
- **No tap path:** the MENU itself, UNDO, TAKE, the FX effects, the SEQ tools, PERFORM, FILL, SOLO and REC FEEL.
