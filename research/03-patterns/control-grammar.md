# Control grammar: how small-screen instruments map their controls

This is input for phase 3 (see the [research README](../README.md)). It covers how 25 instruments and the FM-1's own
firmwares map their buttons, knobs and encoders to functions. The sections are:

1. a comparison table;
2. each device's grammar, with gestures for common acts;
3. the patterns the devices share;
4. the anti-patterns that reviewers and owners keep naming;
5. which of those patterns the FM-1's panel can carry.

The document describes and compares. It makes no recommendation.

**Method.**
- Manuals come first. They are the versions current in late 2026, each named in [Sources](#sources). Reviews and forums
  come after them.
- I counted buttons from the manuals' panel lists, so a count can be off by one or two.
- "(unverified)" marks a point I took from memory or from a search snippet and did not check against a source.

**Gaps.**
- The web-search budget ran out during the research, so forum coverage is thin in places:
  - OP-1 field: op-forums and Reddit were not reached.
  - NTS-1 mk2, volca fm2, opsix, LSDj and Blackbox: reviews only.
  - Liven Lofi-12 is not covered.
- M-VAVE's download page lists no manual for the stock FM-1 firmware. Its entry here rests on M-VAVE's own release
  notes.

**Notation.**
- `[A]+[B]`: hold A, press B.
- `[A] → [B]`: one after the other.
- `hold [A]`: a long press.
- `[A]×2`: press A twice.
- K1–K4 are the FM-1's knobs. Other devices' controls keep their printed names.

---

## 1. Comparison

This is one table, split in two because it is too wide for one.

### 1a. Hardware, navigation, and how the knobs relate to the screen

| Device | Screen | Controls | Navigation model | Knobs ↔ screen |
|---|---|---|---|---|
| **Elektron Digitakt II** | 128×64 OLED | ~41 keys: 16 trig, 6 page, 4 arrows, YES/NO, FUNC and others. 8 push-encoders A–H plus LEVEL/DATA. | **Page families per signal-chain stage.** 6 page keys (TRIG SRC FLTR AMP FX MOD); re-press or ▲▼ for subpages. [FUNC]+page key opens side menus. SETTINGS is a menu tree. [NO] steps back to the main screen. | Per page. An on-screen 2×4 grid sits where the knobs A–H sit, and sibling pages share a layout. |
| **Elektron Syntakt** | 128×64 OLED | ~39 keys; 8 + 1 encoders | 5 page keys (TRIG SYN FLTR AMP LFO). Page 2 by pressing the key twice. [FX] selects the FX track. | as Digitakt II |
| **Elektron Digitone II** | 128×64 OLED | ~45 keys; 8 + 1 encoders | As Digitakt II. SYN has 4 pages. Adds NOTE EDIT, ARP and +/− keys. | as Digitakt II |
| **Elektron Model:Cycles / Samples** | 128×64 LCD | ~12 single-function knobs, 6 pads, ~20 keys | Flat, with few menus | Fixed and printed. A red LED beside a knob marks a locked parameter. |
| **TE OP-1 field** | colour LCD (resolution unpublished) | 4 colour push-encoders, ~30 keys, 24 musical keys | **Mode keys × pages.** synth/drum/tape/mixer × T1–T4; for synth, T1–T4 are engine, envelope, FX, LFO. [shift]+key opens overlays. | **Colour-coded.** Each value is drawn in its encoder's colour. |
| **TE OP-XY** | 480×222 IPS | 68 buttons (24 keys, 16 steps, 8 tracks, M1–M4 and others), 4 grey push-encoders | 4 modes × modules on M1–M4. Overlay keys: tempo, project, com. | Fixed per module, keyed by grey tone |
| **TE OP-Z** | none (the phone app is optional) | 4 colour dials, 16 step keys, 4 index keys, 24 musical keys | Hold an index key for a temporary context; a triple-click latches it. [shift] tapped moves to the next of 4 pages. | 4 pages (shown by LED colour) × 4 dial colours, memorised |
| **TE EP-133 K.O. II** | segment LCD: 66 icons + 3 characters | 12 pads (also a numpad), X/Y knobs, a fader, ~20 keys | MAIN is home; mode keys; [SHIFT]+mode key opens a sub-mode. [−/+] steps through lists, and numbers are typed on the pads. | 2 knobs, relabelled per mode |
| **TE Pocket Operators** | segment LCD | 16 keys, 2 knobs, ~5 function keys | Hold a function key + a number | fixed |
| **Dirtywave M8** | 3.5" 480×320 IPS (Model:02), touch little used | **8 keys:** 4 arrows, SHIFT, PLAY, OPTION, EDIT. No knobs. | **Screen map.** A 2-D map of views moved with [SHIFT]+arrows, with a mini-map on screen. | None. [EDIT]+arrows edits the cell under the cursor. |
| **LSDj** (Game Boy) | 160×144 (unverified) | D-pad, A, B, SELECT, START | A 5×3 screen map moved with [SELECT]+arrows; the map is drawn in the border | none |
| **Polyend Tracker / Tracker+** | 7" 800×480 | ~25 printed keys, 8 soft keys, 48 pads, a jog wheel | A key per page family; pressed again, the next page. Holding [Song] peeks at the song. | A soft key picks the on-screen column and the jog changes it. Note, instrument and FX columns share their keys' colours. |
| **Polyend Tracker Mini** | 5" 800×480 | D-pad, 4 ± keys, 8 soft keys, Shift, 4 assignable keys | Hold [Menu] and move the D-pad over a grid of pages; let go to open one | as Tracker |
| **Polyend Play+** | colour LCD | 15 touch-sensing dual-label encoders, a screen encoder, 8×16 + 8×4 pads, 5 soft keys | The grid is home; pressing the screen encoder opens the menu tree | Fixed and printed. Touching a knob shows it on screen. |
| **1010music Blackbox** | 3.5" touchscreen | 4 encoders, 13 keys | Hub: 8 mode keys, INFO drills down, BACK goes up, on-screen tabs | Tap a control to focus it, then turn a knob |
| **Synthstrom Deluge** | 4-digit 7-segment, or OLED | 144 pads, 6 push-encoders (SELECT, TEMPO, ◄►, ▼▲, 2 gold), ~28 keys | View keys: song, clip, arranger, keyboard. The grid is a canvas you scroll. [SHIFT]+pad goes straight to any printed parameter. SELECT opens a menu tree. | 8 parameter keys bind the 2 gold knobs to printed upper and lower labels |
| **Novation Circuit Tracks** | none | 32 RGB pads, 8 macro encoders with RGB LEDs, ~28 keys | View keys, momentary while held. The pads double as the display. | Macro legends are printed, but each patch sets the real target. Roles change by view. |
| **Roland MC-101** (MC-707) | 16×2-character LCD | 16 pads, 4 faders, 4 knobs C1–C4, a push dial, ~22 keys | Pad modes: CLIP, SEQ, NOTE, SCATTER. [SHIFT]+key opens list menus; [EXIT] goes back. | C1–C4 follow the macro key (one macro × 4 tracks), or the step being edited |
| **Sonicware Liven XFM** | 4-character segment display | 15 knobs + VALUE, 30 keys, 27 musical keys | Flat. [func]+step opens a parameter page. A separate Sound Edit mode uses a printed overlay. | Fixed and printed. A table above K1–4 lists each engine's mapping; the overlay relabels the panel. |
| **Arturia MicroFreak** | small OLED | ~8 encoders plus pots, ~15 keys, 25 touch keys | Flat panel with one Utility menu tree. The mod matrix is an LED grid. | Fixed. The screen shows whatever was touched. Pickup: Jump, Hook or Scaled. |
| **Arturia KeyStep Pro** | OLED | 5 touch-encoders + tempo and swing, 16 steps, 37 keys, ~25 buttons | Track-centric; a Utility menu tree | The 5 encoders change by context: note defaults, held step, CC |
| **Korg minilogue xd** | OLED + 6-digit LED | ~30 knobs, switches, 8 + 16 keys | Panel first. [EDIT MODE] cycles PROGRAM, SEQ and GLOBAL edit; the 16 keys pick pages and VALUE sets values. | Fixed. Pickup: Jump, Catch or Scale. |
| **Korg NTS-1 mk2** | small display | 3 knobs, 8 keys, 18 touch keys | A section key (OSC FILTER EG MOD DELAY REVERB) re-maps TYPE, A and B | per section |
| **Korg volca fm2** (sample2) | 7-segment LED | ~14 knobs and sliders, ~8 keys, 16 touch keys | PLAY or EDIT mode. In EDIT, PROGRAM picks the parameter, ‹ › the operator, and VELOCITY sets the value. | Fixed in PLAY. In EDIT, one value control and a printed parameter list. |
| **Korg opsix** | small mono display | 6 ratio knobs + 6 level sliders, 6 data knobs A–F, PROGRAM, 16 step keys, many function keys | **Hub and spoke.** [ALGO] is home. 6 EDIT SELECT keys (a second set with [SHIFT]), PAGE ‹ ›, OP SELECT. | 2×3 on-screen labels for A–F. Mixer LEDs are coloured carrier or modulator. |
| **FM-1 stock** (V16) | 240×240 colour | the FM-1 panel (§5) | SELECT turns parameter pages; an 8×8 arrangement grid | K1–K4 per page |
| **Felucca 1.8** | 240×240 colour | the FM-1 panel | Tap a key for its page family; tap again for the next page. HOME cycles HOME, MIXER and CLOCK. | **ALGORITHM = track, PRESETS = sound, SELECT = pages** (or mod wheel or velocity) |
| **X0X** (fm1-x0x) | 240×240 colour | the FM-1 panel | A key opens its screen; again, the next page. SELECT turns pages. SEL turns a screen into a list. | K1–K4 are the four values at the bottom of the screen. ALGORITHM = part, PRESETS = pattern. |
| **Skiff today** | 240×240 colour | the FM-1 panel | Page families; SELECT turns pages; HOME is the all-tracks overview | A 1×4 legend at the top, in knob order. ALGORITHM = track, PRESETS = sound or cursor, SELECT = page. |

### 1b. Modifiers, confirm and cancel, undo, and how users find features

| Device | Modifier model | Confirm / cancel | Undo | Finding features |
|---|---|---|---|---|
| **Digitakt II** | **One [FUNC]**, never latching, its functions printed in orange. **Scope keys** are held too: [TRK], [PTN], [PAGE], [TRIG], page keys, [NO]. Double presses carry meaning. | **[YES]/[NO] everywhere.** [NO] steps back to the main screen. | **None general.** Repeat a paste or clear combo to undo it. [FUNC]+[YES]/[NO] saves and reloads a temporary copy of the pattern. Pages and presets reload from the saved state. | Printed labels; a manual chapter of 60+ combos |
| **Syntakt** | As Digitakt II (red labels, more of them). Some combos differ by press length. | YES/NO | as Digitakt II | as Digitakt II |
| **Digitone II** | As Digitakt II (turquoise). Some three-key chords. | YES/NO | as Digitakt II | as Digitakt II |
| **Model:Cycles / Samples** | [FUNC], with underlined labels. Long-press [FUNC] combos. | Push LEVEL to select; [BACK] goes back | [BACK] reverts the last knob turn within about 3 s | the panel |
| **OP-1 field** | **One [shift]**, mostly unprinted: fine-tune, the second page, overlays. Held keys too: [tape], [help], [1–8]. | Press the same key again, or tap the encoder | **Tape only**, 7 levels (hold [tape]+◄►), since 1.7.0. Presets can be reverted. | **[help] key** overlay; a built-in guide |
| **OP-XY** | [shift] for sub-pages. Many hold layers: track, step, bar, record. [shift]+[bar] latches. | M1–M4 soft keys; hold [M4] deletes | [shift]+[record]: one level, some actions only | On-screen labels; component icons printed on the keys |
| **OP-Z** | **[shift] overloaded:** a tap turns the page; held, it gives FX, temporary tweaks and step components. The index keys act as holds. | No dialogs. A clear fills while held; let go to cancel. | None. A manual snapshot with [project]+[+]/[−]. | Printed glyphs and memory; the app as the screen |
| **EP-133** | **One [SHIFT], printed:** UNDO, COPY and PASTE on keys B, C, D. Hold layers: FX, FADER, TIMING or RECORD + pad. | Hold [ERASE]+pad until it blinks. ENTER and [SHIFT]+ENTER in settings. | [SHIFT]+[B]; an icon lights when undo is possible | Printed legends; an icon map online |
| **Pocket Operators** | Hold a function key + a number | none | none | printed |
| **M8** | **Three modifiers:** SHIFT (views, select, paste), EDIT (values; yes), OPTION (no or exit, copy, mute). Press order matters. Double and triple taps carry meaning. | **[EDIT] = yes, [OPTION] = no**, everywhere | None general. Partial: re-insert, paste to undo a fill, song snapshots. | A printed card, the mini-map, a help line |
| **LSDj** | SELECT, B and A act as modifiers. Tap sequences: A,A and B,B,B. | A = yes, B = back | none | an in-built HELP screen |
| **Polyend Tracker family** | **One [Shift]**, with dual printed labels (Copy/Paste and others). Mode keys double as holds: [Song]+jog sets the tempo. | Soft keys: Save, Don't save, Cancel | **[Undo]/[Redo] soft keys, 20 levels** | Printed keys, soft-key labels; hidden combos documented on the forum |
| **Play+** | [Shift]. A double tap on a knob reaches its second parameter. | soft keys | **16 levels**; holding [Shift] puts Undo and Redo on the soft keys | printed knobs |
| **Blackbox** | None: touch, hold and pinch | "are you sure?" | none | on screen |
| **Deluge** | One [SHIFT], plus many holds: pad, encoder, LEARN. Community firmware adds Sticky Shift. | **Repeat the key** (SAVE…SAVE); [BACK] cancels | **[BACK] = undo, [SHIFT]+[BACK] = redo**, limited only by RAM | 128 printed shortcut labels; a 4-character display; cheat sheets |
| **Circuit Tracks** | One [Shift], its functions printed small. A double tap opens a key's second view. [Clear] and [Duplicate] act as holds. Sticky Shift is an option. | [Save] twice; any other key aborts | none | Printed; otherwise memory ("a memory test") |
| **MC-101** | One [SHIFT], printed. Holds: TRACK SEL+pad, CLIP+pad. | Press VALUE, then an OK/Cancel dialog | [EXIT]+◄►: 10 levels, phrase edits only (v1.80) | Printed, plus a community cheat sheet |
| **Liven XFM** | **Two modifiers:** [shift] for knobs, [func] for keys. [shift] can latch. | [OK]; [CLR] cancels | None. The saved sound can be restored. | Printed, plus an overlay |
| **MicroFreak** | One [Shift], partly printed in blue. Holds and long-press variants. | Pressing [Save] again cancels a save | None. A saved sequence can be reloaded. | Partial legends; a cheat-sheet appendix |
| **KeyStep Pro** | One [Shift] (63 printed functions). **Noun + verb chords:** [Copy]+[Pattern]. | Encoder press; [Exit] cancels | [Shift]+[Exit]: one level, Paste and Erase only | Printed, plus an official cheat sheet. Key LEDs light while [Shift] is held. |
| **minilogue xd** | One [SHIFT], unprinted; held steps | [WRITE] confirms, [EXIT] cancels | None. [SHIFT]+[REST] pressed again restores a cleared sequence. | The panel, plus a manual table for 77 menu parameters |
| **NTS-1 mk2** | **Each section key is its own modifier.** Long presses. | [ARP] = OK, [REVERB] = cancel | none | memory and the manual |
| **volca fm2 / sample2** | Hold [FUNC] (functions printed by the keys); hold [MEMORY] | [SAVE] again confirms, [EDIT] cancels. In settings, [REC] saves and [PLAY] cancels. | none | Printed; a parameter-list sheet in the box |
| **opsix** | One [SHIFT]; a double-click latches it, and holding it shows values. Holds: [DUP], [CLEAR]. | **Dedicated [YES]/[NO]**, which blink while an answer is pending | None. [SHIFT]+[WRITE] reverts. | A page guide, labels, colour |
| **FM-1 stock** | Holds: PLAY = panic, SEL = rename, OPX = operator mute | A SAVE dialog; SEL confirms a rename | none documented | No manual found |
| **Felucca 1.8** | **Hold a key for its layer**; double-tap to keep it open. HOME held = MENU. | **OCT+ = do, OCT− = back** | hold SAVE | the wiki |
| **X0X** | **HOME is the hub:** HOME + a key or encoder. ENV, LFO and SAVE act as holds. **Hold any key ~1 s for a help card.** | **SEL = yes, HOME = no** | HOME+REC undo, HOME+PLAY redo, 32 levels | hold-for-help cards, the manual |
| **Skiff today** | **HOME held = SHIFT, with an on-screen map.** Hold a key for its layer; SHIFT+key locks it. | OCT+ = do, OCT− = cancel (the default). CLEAR is a hold, named on screen. | Hold SAVE: 6 levels; OCT− goes further back, OCT+ redoes | The SHIFT map, a footer hint, the Learn manual |

---

## 2. Devices

Each family has a short account of its grammar, a gesture table for the common acts, then what people praise and complain
about. The Sources section lists the manual each claim comes from; manual sections are cited inline where they matter.

### 2.1 Elektron: Digitakt II, Syntakt, Digitone II

**Grammar.** The three boxes share one grammar, defined in the [Digitakt II manual][dt2] §6 and §17:

- **One modifier.** [FUNC] is the only modifier and is never latching. Its secondary functions are printed on the panel:
  orange on Digitakt II, red on Syntakt, turquoise on Digitone II.
- **Page keys follow the signal chain:**
  - Digitakt II: TRIG, SRC, FLTR, AMP, FX, MOD.
  - Syntakt: TRIG, SYN, FLTR, AMP, LFO.
  - Each key is a radio button. Re-pressing it, or ▲▼, reaches its subpages ([DT2][dt2] §11.1).
  - Syntakt reaches its second page only by pressing twice, so a double press means something different on different
    keys ([ST][st] §10.1, §17).
- **Knobs and screen.** The 8 encoders A–H appear on screen as a 2×4 grid where the knobs sit. Sibling pages keep one
  layout: every LFO page has SPD/MULT/FADE/DEST/WAVE/SPH/MODE/DEP on A–H ([DT2][dt2] §11.9–11.11).
- **Value resolution.** Push-and-turn moves in coarse steps. [FUNC]+turn snaps to musical values, such as octaves for
  NOTE ([DT2][dt2] §6.2.1).
- **[FUNC]+page key opens a side menu, not page 2:** Quantize, Machine, Setup, Sequencer (Euclid), Send FX, Mixer
  ([DT2][dt2] §17).
- **Copy, paste and clear: a scope key plus a transport key.** [REC] = copy, [STOP] = paste, [PLAY] = clear. The key
  held picks what they act on ([DT2][dt2] §10.8.5):

  | Held key | What it affects |
  |---|---|
  | [FUNC] | the pattern |
  | [TRIG] | trigs |
  | [PAGE] | a page |
  | [TRK] | the track's sound |
  | a page key | that page's parameters |

- **YES and NO.** They answer every dialog, and they also act as verbs on a held key ([DT2][dt2] §6.1, §17):
  - [PARAMETER]+[YES] randomizes a page; [PARAMETER]+[NO] reloads it from the last save.
  - [TRIG]+[YES] previews a trig.

| Act | Digitakt II | Syntakt | Digitone II |
|---|---|---|---|
| **Sound parameter** | [TRK]+[TRIG n] picks the track → a page key → turn A–H | [TRK]+[TRIG 1–12] → page key (twice for page 2) → turn | as Digitakt II; SYN has 4 pages |
| **Step edit** | [REC] (grid recording). Hold [TRIG] + turn = **parameter lock**. [FUNC]+[TRIG] = a lock-only trig. Hold a trig and press a knob to drop that lock. Hold trig + ◄► = micro-timing. | as Digitakt II, plus hold trig + ▲▼ = retrig | as Digitakt II, plus [NOTE EDIT] for per-note editing |
| **Copy / paste** | scope key + [REC] / [STOP] / [PLAY] | same | same |
| **Save** | Project: [FUNC]+[SETTINGS]. Pattern: [FUNC]+[YES] makes a temporary save. Preset: [PRESET/KIT] → SAVE → slot → name → [YES]. | Sound: [FUNC]+[SONG MODE] → SAVE SOUND | as Digitakt II |
| **Undo** | Repeat the paste or clear combo. [FUNC]+[NO] reloads the temporary save. [NO] before releasing [TRK] reverts a Control All. | same | same |
| **Mute** | [FUNC]+[TRK] = mute mode; [FUNC]+[TRK]×2 = pattern mutes. Hold [FUNC] to pre-arm mutes, which apply on release. | [FUNC]+[BANK] | [FUNC]+[TRK] |
| **Tempo** | [TEMPO] → knob A or LEVEL. [FUNC]+[TEMPO] = tap. Turning with [FUNC] held stages the change, applied on release. | [TEMPO] → LEVEL; ▲▼ = ±0.1 | [TEMPO] |
| **Settings** | [SETTINGS]; ▲▼ or LEVEL to move, [YES] to enter, [NO] to go back | same | same |

**Differences.**
- **Digitakt II against mk1.** Digitakt II added the FX and MOD keys and a dedicated [KEYBOARD] key.
  - On Digitakt mk1, [FUNC]+[FLTR]/[AMP]/[LFO] opened Delay, Reverb and Master ([DT mk1][dt1] §3.1).
  - [FUNC]+[TRK] is mute on Digitakt II and Digitone II, but keyboard mode on Syntakt and Digitakt mk1. The same combo
    means different things on sibling boxes.
- **Digitone II against mk1.** Digitone II dropped mk1's four track keys and its [MIDI] key. It selects tracks with
  [TRK]+[TRIG] instead, and spends the freed panel space on transpose, arpeggiator and Note Edit
  ([SOS][sos-dn2]; [DN mk1][dn1] §3.1).

**Praise.**
- Copy, paste and erase "are very consistent across the device" ([Elektronauts][en-dt2-fr]).
- Digitakt and Digitone owners feel at home on Syntakt ([MusicRadar][mr-st]).
- Hold-step plus arrow for micro-timing is "super easy" ([Synthtopia comment][synthtopia-st]).
- Note Edit is "a much more precise way to edit sequences" ([SOS][sos-dn2]).

**Complaints.**
- **Menu sprawl.** Digitakt II "does nothing to address this, adding more menu screens"; "workflow can still feel
  convoluted" ([MusicRadar][mr-dt2]). Modulation destinations come from a long scroll list ([SOS][sos-dt2]).
- **Undo.** There is none, and the repeat-to-undo trick is hard to discover ([Elektronauts][en-dt2-fr]). The
  [2018 "No undo" thread][en-noundo] says "Every other device and daw has undo".
- **Press-length toggles.** On Syntakt, [FUNC]+[TRK] is a toggle that depends on press length. Owners report that
  keyboard mode gets stuck and "you have to toggle it really, really quickly" ([Elektronauts][en-st-kb]).
- **Destructive combos on the transport keys.** "So easy to accidentally lose work" ([Elektronauts][en-st-fr]).
- **A common toggle hidden behind [FUNC].** Toggling the arpeggiator with [FUNC] is "confusing and awkward", because
  [KEYBOARD] works the other way round ([Elektronauts][en-dn2-fr]).
- **Errors in the manual.** [PARAMETER]+[PLAY] is described both as reset and as clear ([DT2][dt2] §6.2, §10.8.5).

**Model:Cycles and Model:Samples, for contrast.**
- About a dozen printed single-function knobs and 6 pads that both trigger and select ([M:C][mc] §3; [M:S][ms] §3).
- No YES/NO keys: you push LEVEL/DATA to select and press [BACK].
- [BACK] also reverts the last knob change within about 3 s, a micro-undo the Digi boxes lack ([M:C][mc] §10.1.2).
- A red LED beside the physical knob shows a parameter lock ([M:C][mc] §9.12.1).
- CDM found the "one knob per feature" claim "stretching it a bit" ([CDM][cdm-ms]).

### 2.2 Teenage Engineering: OP-1 field, OP-XY, OP-Z, EP-133 K.O. II, Pocket Operators

**OP-1 field.**
- **Mode keys × pages.** Four mode keys (synth, drum, tape, mixer) times T1–T4 pages. For a synth, T1–T4 are engine,
  envelope, FX and LFO ([guide, track keys][op1-tk]).
- **Colour.** Four encoders, coloured blue, ochre, grey and orange. "You control the parameter with the corresponding
  color" ([guide, encoder commands][op1-enc]).
- **Shift.** One momentary [shift] does fine-tuning, the second page of a screen and menu access
  ([guide, shift][op1-shift]). Its functions are mostly unprinted.
- **Confirming.** You press the same key again, or tap the encoder ([guide][op1-synth]).
- **Help.** A dedicated [help] key overlays help on any screen, [help]+key explains that key, and [shift]+[help] opens
  the guide ([guide, help][op1-help]).

**OP-XY.**
- **Modes and modules.** Four modes (instrument, auxiliary, arrange, mix), each with modules on M1–M4 under the screen
  ([guide, main modes][opxy-modes]).
- **Encoders.** Four push-encoders in four greys.
- **Hold layers.** Track, step, bar and record keys act as holds.
- **Undo.** [shift]+[record], one level ([guide, sequencer][opxy-seq]).

**OP-Z.**
- **No screen.** There is no display.
- **Index keys.** project, mixer, tempo and screen are held for a temporary context, and a triple-click latches it
  ([guide, interface][opz-if]).
- **Shift does four jobs:**
  - a tap turns the parameter page;
  - held with keys, it plays punch-in FX;
  - held with a dial, it makes a tweak that reverts on release;
  - held with steps, it edits step components.

**EP-133.**
- **One printed SHIFT** "works with almost every button" ([guide, buttons][ep-btn]).
- **Pads as a keypad.** The 12 pads double as a number pad: settings are typed as codes ([guide, system][ep-sys]), and
  so are tempos.

**Pocket Operators.** The purest form of the "hold a function key + a number" grammar: [sound]+[n], [pattern]+[n],
[FX]+[n] ([PO-12][po12], [PO-33][po33]). OP-Z and EP-133 grew out of it.

| Act | OP-1 field | OP-XY | OP-Z | EP-133 |
|---|---|---|---|---|
| **Sound parameter** | [synth] → [T1–T4] → turn the encoder of that colour. Hold [shift] for the second page; [shift]+turn = fine. | [instrument] → [M1–M4] → turn a grey encoder; [shift]+turn = sub-functions | Tap [shift] to the page → turn a dial | [SHIFT]+[SOUND] → [−/+] for the page → X / Y |
| **Step edit** | No step keys: 7 sequencer types, each with its own screen ([guide][op1-seq]) | Hold step + encoder = lock. Hold step + key = note. Hold step A + press step B = length. Components: [shift]+steps → a natural key → an accidental for the value ([guide][opxy-comp]). | Hold step + dial = lock. Hold step + keys = notes. Components: [shift]+step → white key → black key. | [−/+] to the step, hold [RECORD]+pad. [SHIFT]+X/Y = velocity / length. |
| **Copy / paste** | [lift] / [drop] (tape, presets) | Hold a step, then press an empty step. [track]+[M2] / [M3] for a track. | Hold a step, then press an empty step. [project]+[shift]×1/2/3 + destination. | [SHIFT]+[C] (×2 = pattern), then [SHIFT]+[D] |
| **Save** | Autosave. Hold [1–8] for 2 s to save a preset. | Autosave. [project] → [M2] saves a version. Hold [track]+[M4] saves a sound. | Autosave. Hold [track] + white key for 2 s. | Autosave. [SHIFT]+[MAIN] commits; hold [SHIFT]+[SOUND] 2 s saves the sound. |
| **Undo** | Hold [tape]+◄►, tape only, 7 levels ([MusicRadar][mr-op1-undo]) | [shift]+[record], 1 level | none; [project]+[+]/[−] snapshot | [SHIFT]+[B] |
| **Mute** | mixer T1: [shift]+[T1–T4] | Mix: [shift]+[track]. Anywhere: hold [instrument]+[track]. | Hold [mixer] + track key | [FX]+[GROUP] solos; no mute found |
| **Tempo** | [tempo] → blue encoder; tap the key to tap tempo | [tempo] → dark grey; tap the key | Hold [tempo] + green dial, or type the value, or tap | [TEMPO] + X, or hold [TEMPO] and type it |
| **Settings** | [shift]+[output] (COM) → [T1] | [com] → [M1] | None on the device: JSON files over USB | [SHIFT]+[ERASE], then numeric codes |

**Praise.**
- OP-1 field: "impossible to get lost in deep menus" ([Gearnews][gn-op1]).
- OP-XY is "way more accessible and productive" than OP-1 ([SOS][sos-opxy]).
- OP-Z is learned in about a week and needs no screen afterwards (comments, [Synthtopia][synthtopia-opz]).
- EP-133 "can be operated almost blindly" ([Gearnews][gn-ep]).

**Complaints.**
- **No undo.** OP-1 went 15 years without one ([Bonedo][bonedo-op1]), and erasing tape is "a little too easy"
  ([MusicRadar][mr-op1]).
- **OP-1 tapes don't recall the mixer or instruments** ([SOS][sos-op1f]; [CDM][cdm-op1]).
- **Inconsistent OP-XY selection.**
  - The engine is picked with [shift]+[M1] but FX with [shift]+track: "it makes no sense".
  - Grey encoders make navigation "a bit tricky" compared with OP-1's colours ([Mehatronika][meh-opxy]).
- **OP-XY's fonts and encoders.** "Silly micro fonts" ([Elektronauts][en-opxy-58]). Clicky encoders make synth
  tweaking "inherently steppy" ([SOS][sos-opxy]).
- **OP-Z's hidden state.** "Difficult to keep track of things", "cryptic icons", "a lot of multi-button presses"
  ([MusicRadar][mr-opz]). Reviewers are wary of it without the app ([MusicRadar][mr-opz]; [Engadget][eng-opz]).
- **EP-133's hidden features.** "Half of the things you learn" are found by accident ([Engadget][eng-ep]).

### 2.3 Screen maps and trackers: Dirtywave M8, LSDj, Polyend Tracker family, Polyend Play+, 1010music Blackbox

**M8.**
- **Eight keys, no knobs.** All editing is done with a small set of chords ([manual][m8] p.6–7):

  | Chord | Does |
  |---|---|
  | [SHIFT]+arrows | moves between views |
  | [EDIT]+arrows | changes a value (◄► fine, ▲▼ coarse) |
  | [EDIT] | yes |
  | [OPTION] | no or exit |
  | [SHIFT]+[OPTION] | starts a selection |
  | [OPTION]+[SHIFT] | mutes the track |

- **Press order matters.** [SHIFT]+[OPTION] and [OPTION]+[SHIFT] do different things. Releasing the first key before the
  second latches a mute.
- **The screen map.** The middle row is Song, Chain, Phrase, Instrument, Table, the hierarchy you drill into with
  [SHIFT]+→. Project, Groove, Scale, Instrument Modulation and the Instrument Pool sit above that row; Mixer and Effect
  Settings sit below it.
- **A mini-map** in the corner lights the current view ([M8 Companion][m8c-prelude]).
- **Cross-view jumps.** [SHIFT]+◄► from Instrument jumps to Phrase or Table, with the FX command for the highlighted
  parameter already set ([manual][m8] p.17).

**LSDj** is M8's ancestor, and the grammar maps almost one to one ([manual][lsdj] p.15–16, 39–41):

| Function | M8 | LSDj |
|---|---|---|
| Switch screens | SHIFT+arrows | SELECT+arrows |
| Edit a value | EDIT+arrows | A+arrows |
| Delete / cut | EDIT+OPTION | B+A |
| Paste | SHIFT+EDIT | SELECT+A |
| Mute | OPTION+SHIFT | B+SELECT |
| Solo | OPTION+PLAY | B+START |

**Polyend Tracker** ([Tracker+ manual][ptp]).
- **Page keys.** Printed keys open page families, and pressed again they step to the next page.
- **Modifiers.**
  - One [Shift] covers the dual-labelled keys (Copy/Paste, Insert/Home, Delete/Backspace).
  - Mode keys double as holds: [Song]+jog sets the tempo, [Master]+jog the volume.
  - [Rec] switches the jog between scrolling and editing. A green or red cursor shows which, and soft-key labels
    underlined in red work only in Rec mode (§1.1, §5.3).
- **Undo.** Soft keys on the Pattern page, 20 levels (§4.3).
- **Tracker Mini.** Hold [Menu] and steer over a grid of pages with the D-pad; let go to open one ([Mini manual][ptm]
  §1.4).

**Play+.**
- **Knobs.** Printed one-knob-per-function, but each knob has two labels; a double tap reaches the second.
- **Undo.** Holding [Shift] puts Undo and Redo on the soft keys, 16 levels ([manual][play-man] §1.8).

**Blackbox.**
- Touch replaces modifiers. You tap a control to focus it and turn a knob.
- Undo is "not available"; a delete "can't be undone"; there is no autosave ([manual][bb] p.18–19).

| Act | M8 | LSDj | Polyend Tracker | Play+ | Blackbox |
|---|---|---|---|---|---|
| **Sound parameter** | Instrument view → cursor → [EDIT]+arrows; [EDIT]+[OPTION] = default | Instrument screen, A+◄► | [Instrument Parameters] → soft key → jog | Touch and turn the printed knob | Tap the control, turn a knob |
| **Step edit** | Phrase row: [EDIT] inserts; [EDIT]+◄► = semitone, ▲▼ = octave. 3 FX columns act as per-step locks; Tables do the rest. | A inserts; A+◄► = semitone; B+A deletes; a command column | [Rec] → hold [Note]+pad; hold [FX1]/[FX2]+pad → jog | Hold the step pad + turn knobs | SEQS → INFO → piano roll; 4 knobs |
| **Copy / paste** | [SHIFT]+[OPTION] selects; [OPTION] copies; [SHIFT]+[EDIT] pastes | SELECT+B marks; B copies; SELECT+A pastes | [Shift]+arrows selects; [Copy/Paste]; [Shift]+[Copy/Paste] pastes | Hold the source pad until it blinks → destination | Turn a knob on Pads to reveal Cut/Copy/Paste |
| **Save** | Project view → SAVE | Project → LOAD/SAVE SONG; "!" marks unsaved changes | Autosave; [File] → Save | Autosave; [Save] = the pattern state | PSET → Save; no autosave |
| **Undo** | None general | none | soft keys, 20 levels | [Shift] → soft keys, 16 levels | none |
| **Mute** | [OPTION]+[SHIFT]; [OPTION]+[PLAY] solos | B+SELECT; B+START solos | [Shift]+soft key 1–8 | function-pad columns | MIX → INFO → Mute |
| **Tempo** | Project → TEMPO; tap [EDIT] in time | Project → TEMPO; tap A | [Song]+jog | the Tempo knob | SONG → knob |
| **Settings** | Project → SETTINGS | Project screen | [Config] | press the screen knob | [TOOLS] |

**Praise.**
- M8's map is an "intuitive and fast way to move around", one "you stop needing" after a few days ([SOS][sos-m8]).
- M8's combos have "good internal consistency" ([Companion][m8c-prelude]).
- M8 is easier to navigate than Elektron boxes because more is visible ([Elektronauts][en-m8-2]).
- Polyend's coloured keys make jumping between note, instrument and FX easy ([MusicRadar][mr-pt]).
- Play+'s layout makes it "absolutely clear" how to use it ([SOS][sos-play]).

**Complaints.**
- **M8 has no undo**, and a new user "couldn't find" one ([Elektronauts][en-m8-1]).
- **M8 takes muscle memory**, so headless M8 on a computer keyboard is "of limited value"
  ([Companion][m8c-intro]).
- **M8's EDIT changes meaning in name entry** ([Companion][m8c-prelude]).
- **Polyend Tracker feels like a "spreadsheet"** and takes a while to learn ([Engadget][eng-pt]; [MusicRadar][mr-pt]).
- **Polyend's hidden combos.** Many are documented only by staff on the forum ([backstage][pb-shortcuts]).
- **Play+ fires gestures by accident.** Touch-select encoders and the double-tap shortcut go off unintentionally; the
  reviewer turned the shortcut off ([SOS][sos-play]).

### 2.4 Pads and macros: Synthstrom Deluge, Novation Circuit Tracks, Roland MC-101, Sonicware Liven XFM

**Deluge.**
- **The parameter map is printed on the panel.** [SHIFT]+a pad opens the parameter printed above it, and SELECT
  edits it.
- **Gold knobs.** Eight parameter keys pair the two gold knobs with printed upper and lower labels.
- **Hold-a-thing-and-act.** This runs through everything: hold a note pad and turn a gold knob, or hold [LEARN] and
  press ◄►.
- **[BACK] is both cancel and undo.** It cancels inside menus and undoes outside them; [SHIFT]+[BACK] redoes
  ([3.0 manual][deluge]).
- **The community firmware's rule** ([UX principles][dl-ux]):
  - gold knobs for frequent edits;
  - "Shortcuts control infrequently edited paramters" (sic);
  - menus for rare ones;
  - the OLED is "a bonus, not a requirement".
- **Community additions:** Sticky Shift; [SHIFT]+the same pad again cycles layered parameters; value pop-ups
  ([community features][dl-comm]).

**Circuit Tracks.**
- **No screen.** View keys change what the 32 pads show. Holding a view key shows it only while held; tapping it
  switches to it ([guide][ct] p.17).
- **Eight macro encoders** with printed default roles (Oscillator … FX). What each one really drives depends on the
  patch (p.35).
- **No undo** ([SOS][sos-ct]).

**MC-101.**
- **Four macro keys** ([SOUND], [FILTER], [MOD], [FX]) put one macro for each of the four tracks on C1–C4
  ([Reference][mc101-ref] p.4).
- **Deeper editing** goes through [SHIFT]+key into line-by-line list menus on a 16×2 LCD.
- **Undo** arrived in v1.80: [EXIT]+MEASURE ◄►, 10 levels, phrase edits only ([update notes][mc101-up]).

**Liven XFM.**
- **Two modifiers** ([manual][xfm] p.7):
  - [shift], marked with a knob icon, gives the knobs their lowercase labels;
  - [func], marked with a key icon, gives keys and buttons the labels printed under them;
  - [shift] latches with [shift]+[func].
- **Deep FM editing** happens in a separate Sound Edit mode with a printed overlay, and patterns can't play while you
  are in it (p.20–22).

| Act | Deluge | Circuit Tracks | MC-101 | Liven XFM |
|---|---|---|---|---|
| **Sound parameter** | Parameter key + gold knob; or [SHIFT]+printed pad → SELECT | Turn a macro | [FILTER] → C1–C4; deep: [SHIFT]+[SOUND] → list → VALUE | Turn the printed knob; [shift]+turn for the second; deep: [func]+EDIT → overlay |
| **Step edit** | Tap a pad. Hold a note + gold knob (holds until the next note). Hold a note + SELECT = probability. | Hold step + note pad. In [Record]: hold step + macro = automation. | [SEQ] → a lit pad → C1–C4; motion: [SEQ]+[SHIFT]+pad → VALUE | Hold step + knob = lock; [func]+[PRM LOCK] while playing |
| **Copy / paste** | [LEARN]+◄► copies; [LEARN]+[SHIFT]+◄► pastes | Hold [Duplicate] → source → destination(s) | [SHIFT]+[FX] (COPY) → what → source → destination → OK | [func]+COPY → [func]+PASTE |
| **Save** | [SAVE] → name or slot → [SAVE]; "OVER" before an overwrite | [Save]×2 (white, then green) | [SHIFT]+[TEMPO] (WRITE) | [func]+[PTN] → bank → step; a sound is saved on leaving Edit with [OK] |
| **Undo** | [BACK]; [SHIFT]+[BACK] redoes | none | [EXIT]+◄► | none; [CLR]+TRACK → SND restores the saved sound |
| **Mute** | The row's mute pad; ◄►+mute pad solos | Mixer view, top row | Hold TRACK SEL + pad; or the fader | [func]+TRACK |
| **Tempo** | Turn TEMPO; [SHIFT]+turn = swing; [TAP] | [Tempo/Swing] → macro 1 | [TEMPO] → VALUE | The PTN BPM knob; [shift] = global |
| **Settings** | [SHIFT]+press SELECT | [Shift]+[Save]; Shift at power-on | [SHIFT]+[FILTER] (UTILITY) → SYSTEM | Hold [func]+SYSTEM |

**Praise.**
- Circuit Tracks is "simple and minimal", with "immediacy" ([SOS][sos-ct]). Its labelled macros and mode keys replaced
  the first Circuit's combos ([DJTT][djtt-ct]).
- MC-101's faders are "surprisingly useful" ([Attack][attack-mc]).
- Liven XFM's overlay is "comprehensive" ([SOS][sos-xfm]).

**Complaints.**
- **Deluge chords are hard to discover.** They are "unmarked Konami-Code" chords, and the same task uses different
  chords in different views ([Sean Luke][luke]).
- **Deluge knobs give no feedback.** "There is no way to see what the custom knobs are attached to"
  ([forum][dl-f-9675]).
- **Deluge needs memory:** "you really need a good memory" ([forum][dl-f-10128]).
- **Circuit Tracks' settings are "a memory test"** ([SOS][sos-ct]).
- **MC-101 menus.** "A ton of menu diving" ([Attack][attack-mc]), done through a "line-by-line menu process"
  ([SOS][sos-mc]).
- **MC-101 lacks hold-pad-and-turn.** "Why can't you just hold a drum pad… and turn the damn filter knob?"
  ([Elektronauts][en-mc]).
- **Liven XFM** is "the least intuitive box", needs "button gymnastics", and "can't play" while Function is held
  ([SOS][sos-xfm]).

### 2.5 Panel synths and keyboards: MicroFreak, KeyStep Pro, minilogue xd, NTS-1 mk2, volca fm2 / sample2, opsix

These are mostly **one-knob-one-function** panels. What is interesting is how each one handles the parameters that don't
get a knob:

| Device | Where the parameters without a knob go |
|---|---|
| MicroFreak | a partly printed Shift layer, plus one Utility menu ([manual][mf] p.15, p.23) |
| minilogue xd | 77 menu parameters on pages picked with the 16 step keys, plus an unprinted SHIFT ([OM][xd] p.33–34; [SOS][sos-xd2]) |
| NTS-1 mk2 | each section key acts as its own shift: [OSC]+A = LFO rate ([OM][nts] p.16) |
| volca fm2 | a 6-operator parameter list worked with three controls (parameter, operator, value) over a 7-segment display, and a printed list in the box ([OM][fm2]) |
| opsix | the most screen-like: a hub (ALGO home), page keys with a second set under [SHIFT], PAGE ‹ ›, OP SELECT, and 2×3 labels for A–F. [SHIFT] turns the operator mixer into a second layer ([OM][ops] p.13–14, 24–26). |

**KeyStep Pro**, a sequencer keyboard rather than a synth:
- **Noun + verb chords:** [Copy], [Paste], [Erase] or [Save] + [Pattern], [Page], [Scene] or [Project]
  ([cheat sheet][kcs]).
- **Five context encoders** act on a held step.

| Act | MicroFreak | KeyStep Pro | minilogue xd |
|---|---|---|---|
| **Sound parameter** | Turn the knob; [Shift]+knob for the blue labels; matrix: turn → click → turn | n/a (a controller) | Turn the knob; menus: [EDIT MODE] → key 1–16 → VALUE |
| **Step edit** | Stopped: [Rec], Rate scrubs, hold keys; automation: park on a step and move a knob | Hold [Step] + Pitch/Gate/Velocity/Time/Random | Hold [1–16] + key = note; hold step + knob = motion |
| **Copy / paste** | Hold [A] + press [B] | [Copy]+[Pattern] → [Paste]+[Pattern] | none |
| **Save** | [Save] → slot → category → name → [Save]; **[Save] again cancels** | [Save]+[Project] → push the encoder ×2 | [WRITE] → slot → [WRITE]; [EXIT] cancels |
| **Undo** | None; [Shift]+[A]/[B] reloads the sequence | [Shift]+[Exit]: 1 level, Paste/Erase only | none |
| **Mute** | none | [Mute] per track; [Shift]+[Mute] solos | none |
| **Tempo** | The Rate encoder | The Tempo encoder; [Tap] | The TEMPO knob |
| **Settings** | [Utility] | [Shift]+[Project] | [EDIT MODE] → GLOBAL |

| Act | NTS-1 mk2 | volca fm2 / sample2 | opsix |
|---|---|---|---|
| **Sound parameter** | [section] → TYPE / A / B; hold [section] + A/B for deep parameters | Deep FM: [EDIT] → OPERATOR ‹ › → PROGRAM picks the parameter → VELOCITY sets it | The mixer directly; otherwise page key → PAGE ‹ › → OP SELECT → A–F |
| **Step edit** | Long-press [SEQ] → TYPE = step, A = gate, B = velocity, keys = note | fm2: Active Step only. sample2: [STEP MODE] + hold step + knob. | [STEP] → SEQ NOTE page, A–F; a MOTION page for lanes |
| **Copy / paste** | none | none | [DUP] + source + destinations |
| **Save** | Autosave, no slots | [SAVE] → slot → [SAVE]; [EDIT] cancels | [WRITE] → name → [YES] → slot → [YES] |
| **Undo** | none | none | None; [SHIFT]+[WRITE] reverts |
| **Mute** | none | sample2: [MUTE]+step | Steps; operator mute |
| **Tempo** | [ARP]+B | TEMPO knob | [TAP TEMPO] |
| **Settings** | Power on holding [REVERB]: [ARP] = OK, [REVERB] = cancel | Power on holding [FUNC]: [REC] = save, [PLAY] = cancel | [SHIFT]+[EFFECT/GLOBAL] |

**Praise.**
- opsix: the SHIFT mixer is "streets ahead of traditional FM programming", with "not too much menu diving"
  ([SOS][sos-ops]). Its colour coding "significantly simplif[ies] programming" ([MusicRadar][mr-ops]).
- minilogue xd: "using the sequencer is a doddle" ([SOS][sos-xd1]).
- KeyStep Pro: the layout is "immediate and accessible" ([SOS][sos-kp]).

**Complaints.**
- **Edits are lost silently when you browse.**
  - MicroFreak: turning Preset discards edits "without a warning message"; Click to Load is the opt-in fix
    ([manual][mf] p.23).
  - minilogue xd: a program change loses the edit and its sequence ([SOS][sos-xd1]).
  - opsix: the same, with Prog Chg Lock as the mitigation ([OM][ops] p.27, 80).
- **Unprinted shift functions.** On minilogue xd a crib sheet "might be necessary" ([SOS][sos-xd2]). MicroFreak owners
  publish their own cheat sheets ([davetron5000][dt5000]).
- **KeyStep Pro's Shift is far to the left**, so combos take two hands, and users ask for a latch
  ([Arturia forum][af-shift]).
- **opsix packs many sections onto one bank of 6 knobs** ([MusicRadar][mr-ops]).

### 2.6 The FM-1's own firmwares: stock, Felucca, X0X, Skiff today

This is what FM-1 owners have already learned on the same panel.

**Stock firmware (V16).** No manual was found; this comes from [M-VAVE's release notes][mvave-rn].
- **SELECT** turns parameter pages.
- **ALGORITHM** selects steps while the sequencer is stopped or recording, and picks the FX group on the FX page.
- **K1–K4** are per page. With a voice selected they set MIDI channel, level, pan and on/off.
- **Holds:**
  - hold PLAY/STOP = panic;
  - hold SEL on FX = rename;
  - long-press an operator ("OPX") = operator mute.
- **SAVE** offers ALL, Globe, Preset or Pattern. It dims what hasn't changed and won't open if nothing has changed.
- **Arrangement.** An 8×8 grid, one row per voice. Since V15, a long note is recorded by holding a key and turning
  SELECT.
- **Undo.** None documented.

**Felucca 1.8.** These are the current [wiki][fel-controls] pages. Skiff forked at Felucca 1.1.5, and the two have
diverged since. Felucca's [repository][fel] now says it is not actively maintained.
- **Tap or hold.** A key tapped cycles its page family; held, it opens its layer.
  - Double-tap a layer key (FX, GLO, SCL, EDIT, REC, SEQ) to keep its layer open.
  - HOME tapped cycles HOME, MIXER and CLOCK; held, it opens the MENU.
  - GLO tapped opens SONG; held, it opens a layer with mutes, solos, levels and tap tempo.
  - SAVE tapped cycles its pages; held, it undoes.
  - LFO held + a knob makes a momentary change.
- **Encoders.** ALGORITHM is the track and PRESETS the sound, on every page. SELECT turns pages, or plays the mod wheel
  or velocity, set in MENU ([Features][fel-features]).
- **Confirm.** OCT+ confirms and OCT− goes back.
- **Mutes** are on the black keys while FX is held.

**X0X (fm1-x0x)** ([manual][x0x]).
- **HOME is the hub:**

  | Gesture | Does |
  |---|---|
  | HOME+REC | undo, 32 levels |
  | HOME+PLAY | redo |
  | HOME+SELECT | tempo |
  | HOME, tapping SEQ | tap tempo |
  | HOME+white key | pattern, from any screen |
  | HOME+black key | mute |

- **HOME and SEL also answer questions.** HOME means no or back; SEL means yes, runs action rows, and turns the current
  screen into a list of its settings.
- **ENV and LFO are step modifiers.** Held with a key they add an accent or a slide. ENV+turn resets a knob to its
  default.
- **SAVE has three meanings.** Tapped, it saves. Held, it copies a pattern, and a white key pastes it. Held with REC, it
  clears.
- **Hold any key for about a second** to see a help card for it on this screen.
- **Autosave** runs 4 s after the last change, only while stopped.
- **Keys.** The manual counts 27: white keys 1–16 are steps; black keys pick drum tracks.

**Skiff today** ([DESIGN.md](../../DESIGN.md), Rules and Controls).
- **SHIFT.** HOME held is SHIFT. A map shows what every control does on the current page. HOME let go alone opens the
  MENU.
- **Layers.** Each key holds its own layer; SHIFT+key locks it.
- **Undo.** SAVE held, 6 levels; OCT− goes further back and OCT+ redoes.
- **Dialogs.** OCT− cancels (the default) and OCT+ does it.
- **Encoders have one job each.** ALGORITHM = track, PRESETS = sound, step cursor or list, SELECT = page.
- **Tempo** turns only while GLO is held (BPM LOCK).
- **Copy, paste and delete.** SHIFT+OCT−/OCT+ copy and paste on NOTES; SHIFT+EDIT deletes.

**What Felucca owners raised.** These four issues became Skiff rules:
- **SELECT bumped the tempo.** "It's quite easy to accidentally turn the SELECT knob and change the tempo"
  ([Felucca #58][fel-58]). This led to BPM LOCK.
- **Owners asked for HOME held to be a shift**, so they could reach secondary functions without "accidentally
  switching screens or pages" ([#59][fel-59]).
- **The FX hold layer reset on release.** "The moment i release the fx button, they reset" ([#40][fel-40]).
- **Knob turns leaked into the page underneath** a layer ([#39][fel-39]). This led to Skiff's rule 5: a turn made while
  a layer opens or closes is ignored.

---

## 3. Patterns

Each pattern below gives where it appears, how it works, its strengths, where it fails, and what hardware it needs.

### A. Modifiers

**P1. One modifier, labelled secondary functions.**
- **Where:**
  - Elektron [FUNC]; EP-133 [SHIFT]; KeyStep Pro; MC-101; Circuit Tracks; Polyend Tracker.
  - Partly: MicroFreak (blue labels), Model line.
  - Skiff's SHIFT, whose labels are on screen.
- **How:** One key, never latching or latching only by choice. Every second function is printed beside its key, so
  the panel is the map.
- **Strengths:** One rule to learn. The label is where the eye already is. EP-133 "can be operated almost blindly".
- **Failure modes:**
  - **Unprinted layers** become a memory test: minilogue xd needs a crib sheet; OP-1 and Deluge chords are hard to
    find.
  - **A far-off shift** needs two hands (KeyStep Pro).
  - **A stuck shift** (Tracker+ [bug][pb-shift]).
  - **Frequent toggles hidden behind the modifier** (Digitone II's arpeggiator).
  - **Too many entries:** 60+ combos on Digitakt II.
- **Needs:** Room on the panel for second legends, or a screen that shows them while the modifier is held. Sticky Shift
  (Deluge, Circuit Tracks) or a double-click latch (opsix) helps one-handed use.

**P2. Hold-to-peek layer (a key held shows a temporary view or mapping).**
- **Where:**
  - Circuit Tracks (a held view key is momentary); Polyend (hold [Song] to peek).
  - OP-Z index keys; Tracker Mini (hold [Menu] + D-pad).
  - Felucca and Skiff (every key's layer); X0X (hold for a help card).
- **How:** A tap does the key's printed job. A hold shows a layer that disappears on release. A latch (double tap,
  triple tap, SHIFT+key) keeps it open.
- **Strengths:** It keeps the printed meaning of every key. It adds a full layer per key with no new hardware. The view
  can't be forgotten, because it goes away by itself.
- **Failure modes:**
  - **Ambiguous press length:** Syntakt's keyboard toggle "stuck".
  - **Accidental latches:** Play+'s double tap fired by accident; Skiff replaced its double-tap latch because fast page
    flipping set it off (DESIGN.md rule 4, U2).
  - **Knob turns leaking across the layer edge:** [Felucca #39][fel-39].
  - **Values that don't survive release** when the user wanted them to: [#40][fel-40].
  - **Can't play while holding:** Liven XFM.
- **Needs:** Keys with a clean hold threshold, a screen to draw the layer on, and LEDs to show a latched layer.

**P3. Scope key + verb key (noun-verb chords).**
- **Where:**
  - Elektron: [FUNC], [TRIG], [PAGE], [TRK] or a page key + [REC]/[STOP]/[PLAY] = copy, paste, clear.
  - KeyStep Pro: [Copy], [Paste], [Erase] or [Save] + [Pattern], [Page] or [Project].
  - OP-Z: [project]+[shift]×n + a destination.
  - X0X: SAVE+REC clears a part; SAVE + a knob clears its motion.
  - OP-XY: hold [track] + M2/M3.
- **How:** One key names what is acted on; a second names the action. Learning N nouns and M verbs gives N×M
  commands.
- **Strengths:** Elektron's "very consistent across the device"; it scales without new keys.
- **Failure modes:**
  - **Verbs on transport keys** make destruction one chord away (Syntakt: "so easy to accidentally lose work").
  - **A clipboard of one.**
  - **Chord order matters** (KeyStep Pro save, [Gearspace, search excerpt only][gs-ksp]; M8's
    [SHIFT]+[OPTION] against [OPTION]+[SHIFT]).
- **Needs:** Enough keys that can serve as nouns. Verbs that are safe, or guarded (P16, P17).

**P4. A modifier changes a knob's resolution.**
- **Where:**
  - Elektron: push-and-turn is coarse; [FUNC]+turn snaps.
  - Fine-tuning with a modifier: OP-1 [shift], EP-133 [SHIFT], opsix [SHIFT], Polyend [Shift]+jog.
  - M8: [EDIT]+▲▼ is coarse, ◄► fine.
- **Strengths:** One control covers both a wide range and fine detail.
- **Failure modes:** Hidden unless the screen says so.
- **Needs:** Push-encoders, or a free modifier.

### B. Navigation

**P5. Parameter pages per signal-chain stage.**
- **Where:**
  - Elektron (TRIG/SRC/FLTR/AMP/FX/MOD); OP-1 (T1–T4 = engine, envelope, FX, LFO).
  - opsix (EDIT SELECT keys); NTS-1 (OSC/FILTER/EG/MOD/DELAY/REVERB).
  - Polyend (note, instrument, FX columns); Skiff and Felucca (ENV, LFO, FX, EDIT families).
- **How:** One printed key per stage of the sound. The key's LED or the screen title shows where you are.
- **Strengths:** The printed keys are a map of the engine. Elektron keeps one knob layout across sibling pages (every
  LFO page alike), so the knob position carries meaning.
- **Failure modes:**
  - **Pages multiply:** "adding more menu screens" (MusicRadar on Digitakt II).
  - **Subpages are invisible** unless the screen draws a page indicator.
  - **Mixed subpage rules:** Syntakt uses a double press for page 2, but a double press means other things on other
    keys.
- **Needs:** A key per stage, and a page indicator.

**P6. Mode key, again for the next page.**
- **Where:** Felucca, X0X, Polyend Tracker, Digitakt II (re-press), Syntakt (double press), Skiff (plus SELECT).
- **Strengths:** Very few keys reach many pages.
- **Failure modes:**
  - **Only forwards:** a key steps one way, so a second control has to go back. That control is SELECT on the FM-1
    firmwares and ▲▼ on Elektron.
  - **Where am I?** Without a page counter the user loses their place.
- **Needs:** A page counter (Skiff shows the page as n/m) and a second control for going back.

**P7. A screen map navigated with directions.**
- **Where:** M8, LSDj; partly Tracker Mini's menu grid.
- **How:** Views laid out in 2-D. [modifier]+arrow moves between them, with a mini-map. The same arrows move the cursor
  inside a view, and [EDIT]+arrows change values.
- **Strengths:**
  - Eight keys run the whole instrument.
  - The map is learned spatially, and "you stop needing" it after a few days (SOS).
  - There is one consistent chord vocabulary.
  - The hierarchy (song → chain → phrase → instrument) is the map's main axis.
  - A jump can carry context (M8's Instrument → Table jump pre-sets the FX command).
- **Failure modes:**
  - It is all muscle memory: headless M8 loses it when the keys move.
  - Chords depend on press order.
  - There is no undo.
  - Editing values with arrows, with no knobs, makes sound design and playing several parameters at once slow
    ([Companion][m8c-intro]).
- **Needs:** Four direction keys, two or three modifiers, a screen dense enough to show a view plus a mini-map.

**P8. Hub and spoke with a home key.**
- **Where:** Blackbox (mode keys, INFO down, BACK up); opsix ([ALGO] home); EP-133 (MAIN); Elektron ([NO] back to
  main); Skiff (HOME overview).
- **How:** One key always returns to a known overview. The spokes are one or two levels deep.
- **Strengths:** You can always get out. The overview carries the state.
- **Failure modes:**
  - Deep spokes turn into a menu tree (MC-101's "line-by-line" menus).
  - BACK with two meanings (Deluge: cancel in menus, undo elsewhere) can surprise.
- **Needs:** A dedicated home key.

**P9. Encoders with one job everywhere.**
- **Where:**
  - Felucca and Skiff: ALGORITHM = track, PRESETS = sound, SELECT = page.
  - X0X: ALGORITHM = part, PRESETS = pattern.
  - Deluge: TEMPO, and SELECT for menus. Elektron: LEVEL/DATA. MC-101: VALUE.
- **Strengths:** The fixed controls become landmarks. The context-dependent controls (K1–K4) are the only ones that
  move.
- **Failure modes:** A landmark that changes a global value can be bumped by accident: SELECT as tempo,
  [Felucca #58][fel-58].
- **Needs:** Controls set apart physically from the page knobs.

### C. Knobs and the screen

**P10. A spatial knob mirror (the on-screen legend arranged like the knobs).**
- **Where:** Elektron (a 2×4 grid matching A–H); opsix (2×3 for A–F); Skiff (a 1×4 row matching K1–K4, DESIGN.md rule
  1); Polyend soft-key columns.
- **Strengths:** No need to read which knob does what: position answers it.
- **Failure modes:** It breaks when the layout doesn't match the physical one. Skiff's rule exists for this reason: a
  2×2 grid on screen for a 1×4 row of knobs.
- **Needs:** A screen wide enough for one cell per knob.

**P11. Colour-matched encoders.**
- **Where:**
  - OP-1 field: blue, ochre, grey and orange encoders, each value drawn in its knob's colour.
  - OP-Z: four dial colours × page LEDs.
  - opsix: mixer LEDs red for carriers, blue for modulators.
  - Circuit Tracks: macro LEDs in the track's colour.
  - Polyend: coloured step columns matching their keys.
- **Strengths:** Binds a knob to a parameter even when the screen layout doesn't match the knobs (OP-1's graphic
  screens).
- **Failure modes:**
  - **Too little contrast:** OP-XY's four greys are "a bit tricky".
  - **Colours memorised, not shown:** OP-Z documents its page colours only in a chart.
  - **Colour as the only cue:** fails for colour-blind users (Skiff rule 9 forbids it).
- **Needs:** Coloured caps or rings on the hardware, or a colour screen and a position mirror (P10) to carry it.

**P12. One knob, one function, with an overflow layer.**
- **Where:** Model:Cycles and Samples; minilogue xd; MicroFreak; Liven; Play+; volca in PLAY mode.
- **How:** The overflow goes to Shift, a menu or an edit mode.
- **Strengths:** Immediate, with nothing to learn for the main parameters.
- **Failure modes:**
  - **The overflow is the hard part:** 77 menu parameters on minilogue xd; Liven's mode you can't play in.
  - **Pots jump or need catching:** every pot-based synth ships Jump/Catch/Scale settings.
  - **Browsing a preset silently discards edits** (§4).
- **Needs:** Many knobs. A 6-operator FM engine needs dozens; the opsix spends 12 dedicated controls on its operator
  mixer alone.

**P13. Hold a step, turn a knob (parameter locks and motion).**
- **Where:**
  - Elektron, OP-XY, OP-Z, Deluge (until the next note), Circuit Tracks (in Record), minilogue xd.
  - volca sample2, KeyStep Pro, Liven, Play+.
  - Felucca, X0X, Skiff.
- **Strengths:** Per-step editing with no menu. The held step is the selection.
- **Failure modes:**
  - **The device simply lacks it:** an MC-101 user asks for exactly this.
  - **Steps and notes share keys:** a key that is both a step and a note needs a mode (the SEQ page, REC) to say which.
  - **Locks you can't see:** Elektron draws locked values inverted and lights the page keys that hold locks;
    Model:Cycles puts an LED by the knob.
- **Needs:** A key per step (or a step cursor) and knobs.

### D. Committing, cancelling, undoing

**P14. YES and NO for every dialog.**
- **Where:**
  - Dedicated keys: Elektron [YES]/[NO]; opsix [YES]/[NO], which blink while an answer is pending.
  - Stand-ins: M8 [EDIT]/[OPTION]; Felucca and Skiff OCT+/OCT−; X0X SEL/HOME; NTS-1 [ARP]/[REVERB]; volca [REC]/[PLAY]
    in settings.
- **Strengths:** One pair answers everything, and a fixed pair turns into muscle memory. Elektron's [NO] doubles as
  "back" all the way to the main screen. opsix previews a program while browsing: YES keeps it, NO returns.
- **Failure modes:**
  - **Stand-in keys keep their printed meaning elsewhere,** so the screen has to name them every time.
  - **The pair changes between devices** (NTS-1 against volca, same maker).
- **Needs:** Two keys that are free whenever a question is up.

**P15. Repeat the key to confirm.**
- **Where:**
  - Deluge: SAVE…SAVE, LOAD…LOAD. Circuit Tracks: [Save]×2. minilogue xd: [WRITE]…[WRITE].
  - OP-1: press T1 again. volca fm2: [SAVE]…[SAVE]. Digitakt II: repeat a combo to undo it.
- **Strengths:** The key's printed meaning is kept. There is no second key to find.
- **Failure modes:**
  - **A fast double press commits by accident.**
  - **The opposite convention exists:** on MicroFreak, [Save] pressed again cancels.
- **Needs:** A screen or LED state that says a second press will commit (Circuit Tracks: the key flashes white, then
  green).

**P16. Hold to confirm a destructive act.**
- **Where:**
  - OP-Z: a clear fills while held; let go to cancel.
  - EP-133: hold [ERASE]+pad until it blinks.
  - MicroFreak: hold [A] or [B] for 1 s to clear.
  - OP-1 and OP-Z: hold for 2 s to save a preset.
  - Skiff: the REC layer's CLEAR is a named hold.
- **Strengths:** It is safe without a dialog, quick, and cancelled by letting go.
- **Failure modes:** Hidden unless the screen shows the progress.
- **Needs:** A progress display (fill, blink).

**P17. Undo models.** There are four in the survey, from most to least capable.

1. **An undo key with depth:**

   | Device | Undo | Depth and limits |
   |---|---|---|
   | Deluge | [BACK] | limited only by RAM; cleared by sound editing |
   | X0X | HOME+REC | 32 levels |
   | Polyend Tracker | soft keys | 20 levels |
   | Play+ | soft keys | 16 levels |
   | MC-101 | [EXIT]+◄► | 10 levels, phrase edits only |
   | OP-1 field | hold [tape]+◄► | 7 levels, tape only |
   | Skiff | SAVE held | 6 levels |
   | OP-XY | [shift]+[record] | 1 level |
   | KeyStep Pro | [Shift]+[Exit] | 1 level, paste and erase only |

2. **Repeat the combo to undo it:** Elektron, the M8 paste-to-undo. Rarely discovered ([Elektronauts][en-dt2-fr]).
3. **Revert to saved, or a manual checkpoint:**
   - Elektron [FUNC]+[YES]/[NO]; OP-Z [project]+[+]/[−].
   - opsix [SHIFT]+[WRITE]; MicroFreak [Shift]+[A]/[B]; KeyStep Pro [Shift]+[Save].
   - Liven [CLR]+TRACK; Play+ [Shift]+[Save]; M8 song snapshots.
4. **None:** Circuit Tracks, Blackbox, LSDj, NTS-1, volca, minilogue xd, the stock FM-1 (none documented).

- **Strengths of a real undo:** Exploring gets safe.
- **Failure modes:**
  - A scope narrower than users expect (MC-101 phrase-only, OP-1 tape-only, KeyStep paste and erase).
  - History wiped by an unrelated act (Deluge when entering the sound editor; MC-101 on changing track).
- **Needs:** A key free in every context. Few panels print one (EP-133's umbrella, KeyStep Pro's Exit/Undo, Deluge's
  BACK/UNDO).

**P18. Browsing previews, confirming commits, and guards on globals.**
- **Where:**
  - opsix: turning PROGRAM previews a program; YES keeps it, NO returns.
  - MicroFreak: Click to Load, opt-in.
  - opsix: Prog Chg Lock.
  - Elektron: tempo changes staged while [FUNC] is held.
  - Skiff: BPM LOCK, so the tempo turns only with GLO held.
  - Stock FM-1: SAVE dims unchanged items.
- **Strengths:** It fixes the most common silent-loss complaint (§4).
- **Failure modes:** Opt-in guards are found only after the loss.
- **Needs:** A confirm key, or a modifier.

### E. Finding things

**P19. Hold for help, or an on-screen map of the controls.**
- **Where:**
  - OP-1: the [help] key, [help]+key, and a built-in guide.
  - X0X: hold any key for about 1 s to get a help card.
  - Skiff: the SHIFT map under HOME held.
  - LSDj: a HELP screen. M8: a help line plus the mini-map.
  - KeyStep Pro: key LEDs light while [Shift] is held.
  - opsix and Elektron: holding SHIFT or a page key shows values.
  - Deluge community firmware: [SHIFT]+a pad shows the full name.
- **Strengths:** It replaces printed legends the panel lacks, and its content can change with context.
- **Failure modes:**
  - **It fights the hold layer** (P2) for the same gesture.
  - **A flash on every tap is noise;** Skiff's rule is "a tap never flashes a layer screen".
- **Needs:** A screen, and a hold that isn't already taken.

**P20. Keys as a number pad or selector.**
- **Where:**
  - EP-133: pads as a numpad for tempo and setting codes. Pocket Operators: function + number.
  - OP-Z: white keys = components, black keys = values. OP-XY: component icons on the natural keys.
  - X0X: HOME+white key = pattern, black keys = mutes. Felucca and Skiff: mutes on the black keys in a layer.
  - KeyStep Pro: blue labels above the keys.
- **Strengths:** A keyboard is a big, well-ordered row of buttons. White against black gives two sets of controls you
  can find without looking.
- **Failure modes:**
  - **Labels can't be printed** on most keybeds (Skiff ships a printable strip, [keystrip.pdf](../../docs/keystrip.pdf)).
  - **Playing and selecting collide;** X0X makes drum picks silent during playback "so you don't add a stray hit".
- **Needs:** A modifier or mode to switch the keys from notes to selection.

**P21. Autosave with explicit checkpoints.**
- **Where:**
  - Autosave: OP-1, OP-XY, OP-Z, EP-133, Polyend, Play+, NTS-1.
  - X0X: 4 s after the last change, only while stopped. Skiff: RESTORE LAST.
  - Explicit save only: Elektron, Blackbox (no autosave at all), Deluge.
- **Strengths:** It takes "save" out of the grammar for everyday use. SAVE is left for versions and snapshots.
- **Failure modes:**
  - **Autosave without undo** makes every mistake permanent (OP-1 before 1.7).
  - **Users assume a tape or project is a total recall** when it isn't (OP-1: [CDM][cdm-op1]).
- **Needs:** Flash writes that don't glitch playback (X0X defers saves until stop because "the FM-1 plays from the same
  memory it saves to").

---

## 4. Anti-patterns that reviewers and users keep naming

1. **No undo, or an undo nobody finds.**
   - Elektron: "Every other device and daw has undo" ([Elektronauts][en-noundo]); the repeat-to-undo trick goes
     unnoticed ([Elektronauts][en-dt2-fr]).
   - OP-1 went 15 years without one ([Bonedo][bonedo-op1]).
   - Circuit Tracks: undo is "one of the main missing features" ([SOS][sos-ct]).
   - M8: a user "couldn't find" undo ([Elektronauts][en-m8-1]).
   - MC-101 before v1.80 ([Elektronauts][en-mc]).
2. **Destruction one chord away.**
   - Elektron's clear is on [PLAY], so it is "easy to accidentally lose work" ([Elektronauts][en-st-fr]).
   - OP-1 tape erase is "a little too easy" ([MusicRadar][mr-op1]).
   - Blackbox deletes "can't be undone" ([manual][bb] p.19).
3. **Browsing silently discards edits.**
   - MicroFreak discards "without a warning message" ([manual][mf] p.23).
   - minilogue xd ([SOS][sos-xd1]) and opsix ([OM][ops] p.27) do the same.
4. **Unmarked chords and unprinted shift layers.**
   - Deluge: "unmarked Konami-Code" chords ([Sean Luke][luke]); "you really need a good memory"
     ([forum][dl-f-10128]).
   - minilogue xd: a crib sheet "might be necessary" ([SOS][sos-xd2]).
   - MicroFreak cheat sheets made by owners ([davetron5000][dt5000]).
   - Liven XFM: "button gymnastics" ([SOS][sos-xfm]).
   - OP-Z: "cryptic icons" ([MusicRadar][mr-opz]).
5. **Meaning that depends on press length, press order or double taps.**
   - Syntakt's keyboard toggle "stuck" ([Elektronauts][en-st-kb]).
   - M8's [SHIFT]+[OPTION] against [OPTION]+[SHIFT] ([manual][m8] p.7).
   - Play+'s double tap fires by accident ([SOS][sos-play]).
   - Felucca's double-tap latch set off by page flipping (Skiff DESIGN.md rule 4, U2).
6. **The same gesture means different things in different places.**
   - OP-XY: the engine is picked with [shift]+[M1] but FX with [shift]+track; "it makes no sense"
     ([Mehatronika][meh-opxy]).
   - Deluge: one task, different chords per view ([Sean Luke][luke]).
   - Elektron: [FUNC]+[TRK] is mute on one box and keyboard on another (the [Digitakt II][dt2] and [Syntakt][st] manuals).
   - M8: EDIT changes meaning in name entry ([Companion][m8c-prelude]).
7. **Menu sprawl and line-by-line menus.**
   - Digitakt II: "adding more menu screens" ([MusicRadar][mr-dt2]).
   - MC-101: "a ton of menu diving" ([Attack][attack-mc]); a "line-by-line menu process" ([SOS][sos-mc]).
8. **No feedback on what a knob is bound to.**
   - Deluge: "no way to see what the custom knobs are attached to" ([forum][dl-f-9675]).
   - Circuit Tracks' macros act differently in each patch ([guide][ct] p.35).
9. **Memory test instead of a screen.**
   - Circuit Tracks: "a memory test" ([SOS][sos-ct]).
   - OP-Z without the app ([MusicRadar][mr-opz]; [Engadget][eng-opz]).
10. **A global value next to an everyday control.**
    - SELECT bumping the tempo ([Felucca #58][fel-58]).
    - Knob turns leaking into the page under a layer ([#39][fel-39]).
11. **Holding a modifier blocks playing or needs two hands.**
    - Liven XFM: you "can't play" while holding Function ([SOS][sos-xfm]).
    - KeyStep Pro's far-left Shift, with users asking for a latch ([Arturia forum][af-shift]).
12. **Text and controls too small or too coarse.**
    - OP-XY: "silly micro fonts" ([Elektronauts][en-opxy-58]); clicky encoders "inherently steppy" for synth
      tweaking ([SOS][sos-opxy]).
    - Deluge: 128 tiny printed labels ([Sean Luke][luke]).
13. **A mode you can't play in.** Liven XFM's Sound Edit stops patterns ([manual][xfm] p.20). Blackbox can't load a kit
    without stopping ([SOS][sos-bb]).

---

## 5. What the FM-1's controls can carry

### The panel, as the firmware reads it

`firmware/hal/fm1_input.h` describes the controls:
- **Encoders:** seven detented endless encoders, one click to a step: K1–K4, SELECT, PRESETS, ALGORITHM. I found no push
  switch for any of them in the HAL.
- **MASTER volume.**
- **12 buttons with LEDs, plus OCT− and OCT+.**
- **27 keys, F3–G5:** 16 white and 11 black, per the HAL's key table and X0X's manual. The research README says 25.

The panel has none of these:
- printed secondary legends;
- arrow keys;
- YES/NO, STOP, COPY, PASTE or UNDO keys;
- pads, faders or touch.

### Patterns that could fit

| Pattern | Why it could fit | What it costs on this panel | Already on the FM-1 |
|---|---|---|---|
| **P1** One modifier | The secondary map can live on the 240×240 screen instead of the panel | No printed hint, so the map has to appear on hold. The modifier key loses its tap meaning, or gains a press-length rule. | HOME, in X0X and Skiff |
| **P2** Hold-to-peek layers | Every printed key keeps its tap meaning and gains a layer | Press-length ambiguity; latch accidents; knob leaks at the layer's edge (Felucca #39, #40) | Felucca, Skiff |
| **P3** Scope + verb chords | 12 printed nouns (SEQ, ARP, FX, ENV…) and verb-like keys (SAVE, REC, PLAY, EDIT) | There is no STOP key, so Elektron's three-verb set doesn't transfer whole. Verbs on transport keys repeat the Syntakt complaint. | X0X: SAVE+REC clear |
| **P4** Modifier changes resolution | Possible with SHIFT+turn | No push-and-turn | — |
| **P5** Pages per signal-chain stage | ENV, LFO, FX, EDIT, SEQ, ARP are already printed as stages | Sprawl risk if every stage grows subpages | all four firmwares |
| **P6** Key again for the next page | Familiar to every FM-1 firmware's owners | Needs a page counter and a way back (SELECT) | all four |
| **P8** Hub and spoke | HOME is printed HOME | — | Skiff, X0X |
| **P9** Encoders with one job | Three printed encoders set apart from K1–K4 | A global on one of them can be bumped (#58) | Felucca, Skiff, X0X |
| **P10** Spatial mirror | A 1×4 legend row for a 1×4 knob row, about 60 px per card | — | Skiff rule 1 |
| **P11** Colour by position | The colour screen can tint each K1–K4 card consistently | The knobs have no colour caps. Track colours already use the palette, so the two colour codes would compete. | — |
| **P13** Hold a step, turn | 16 white keys = 16 steps | The keys are also notes, so a mode (SEQ page, REC) has to decide | Felucca, X0X, Skiff |
| **P14** YES/NO | OCT+/OCT− or SEL/HOME can stand in | Neither pair is printed YES/NO, so the footer has to name them every time. Two firmwares already use two different pairs. | Felucca and Skiff (OCT), X0X (SEL/HOME) |
| **P15** Repeat to confirm | SAVE…SAVE keeps SAVE's printed meaning | A fast double press | — |
| **P16** Hold to confirm | Any key, with progress shown on screen | — | Skiff's CLEAR |
| **P17** Undo on a key | Possible: SAVE held, or HOME+REC | No key is printed UNDO, so it has to be learned or shown | Skiff, Felucca, X0X |
| **P18** Preview and guards | Browsing on PRESETS can preview; BPM LOCK exists | — | Skiff (BPM LOCK), stock (SAVE dims) |
| **P19** Hold for help | The screen can carry context help | Competes with P2 for the hold gesture | X0X, Skiff |
| **P20** Keys as a selector | 27 keys; white and black are two sets you can find by feel | No room for printed legends except a strip (Skiff's keystrip) | X0X, Felucca, Skiff |
| **P21** Autosave | Already in place | Saves wait for a stop | X0X, Skiff |

### Partial fits

- **P7, the screen map, works only in part.** The panel has no arrow keys. Encoders could stand in as axes: SELECT
  across, another encoder down, or OCT−/OCT+ as one axis. But:
  - none of the surveyed devices steers a map with encoders;
  - M8's strength is one chord vocabulary everywhere, and here every encoder already has a job;
  - M8 edits values with arrows because it has no knobs, and the FM-1 has seven.
- **P12, one knob per function, doesn't scale here.** Four general knobs can't be one-per-function for a six-operator
  engine except page by page. The opsix answer, a dedicated operator mixer, needs hardware the FM-1 lacks.

### Patterns that clearly don't fit

- **Printed secondary legends** (EP-133, Elektron, KeyStep Pro, Circuit Tracks, MC-101). They would need an overlay, as
  Liven's is, or a strip, as Skiff's is.
- **Pad-grid grammars:** Deluge's [SHIFT]+pad parameter map, Circuit Tracks' pads as a display, Play+'s pick and place,
  OP-XY's bar holds.
- **Dedicated keys the panel lacks:** M8-style arrows, Elektron-style [YES]/[NO], [STOP], [COPY]/[PASTE], Deluge's
  [BACK]/UNDO.
- **Push-encoder gestures:** push-and-turn for coarse steps (Elektron), click to confirm (OP-1, MicroFreak, MC-101),
  press to reset.
- **Touch** (Blackbox, Play+'s touch-select, M8's touch).
- **Soft keys under the screen** (Polyend, OP-XY M1–M4). The 12 buttons could only become soft keys by giving up their
  printed meanings.
- **Faders and a per-operator mixer** (opsix, MC-101).
- **Pot pickup modes** (Jump, Catch, Scale): all seven FM-1 encoders are endless, so this is not a problem here.

---

## Sources

The manuals are the versions current in late 2026. Review and forum links are cited where they are used.

**Elektron**

[dt2]: https://www.elektron.se/media/2026/10/Digitakt-2-User-Manual_ENG_OS1.17_260930.pdf
[dn2]: https://www.elektron.se/media/2026/11/Digitone-2-User-Manual_ENG_OS1.12_261125.pdf
[st]: https://www.elektron.se/media/2026/10/Syntakt-User-Manual_ENG_OS1.42_260930.pdf
[dt1]: https://www.elektron.se/media/2026/10/Digitakt-User-Manual_ENG_OS1.54_260930.pdf
[dn1]: https://www.elektron.se/media/2026/10/Digitone-User-Manual_ENG_OS1.44_260930.pdf
[mc]: https://www.elektron.se/media/2024/09/Model-Cycles-User-Manual_ENG_OS1.13_210602.pdf
[ms]: https://www.elektron.se/media/2024/10/Model-Samples-User-Manual_ENG_OS1.13_241030.pdf
[sos-dt2]: https://www.soundonsound.com/reviews/elektron-digitakt-ii
[mr-dt2]: https://musicradar.com/music-tech/samplers/an-all-round-upgrade-to-the-formula-of-the-original-but-its-unlikely-to-convince-any-sceptics-elektron-digitakt-ii-review
[en-dt2-fr]: https://www.elektronauts.com/t/digitakt-ii-feature-requests/212456?page=68
[en-noundo]: https://www.elektronauts.com/t/no-undo/53681
[mr-st]: https://www.musicradar.com/reviews/elektron-syntakt
[synthtopia-st]: https://www.synthtopia.com/content/2022/04/21/elektron-syntakt-in-depth-review/
[en-st-kb]: https://www.elektronauts.com/t/syntakt-keyboard-stuck-on/183625
[en-st-fr]: https://www.elektronauts.com/t/the-syntakt-feature-request-thread/171209?page=22
[sos-dn2]: https://www.soundonsound.com/reviews/elektron-digitone-ii
[en-dn2-fr]: https://www.elektronauts.com/t/digitone-ii-feature-requests/222352?page=34
[cdm-ms]: https://cdm.link/elektron-model-sample-review/

- Manuals: [Digitakt II OS 1.17][dt2], [Digitone II OS 1.12][dn2], [Syntakt OS 1.42][st], [Digitakt mk1 OS 1.54][dt1],
  [Digitone mk1 OS 1.44][dn1], [Model:Cycles][mc], [Model:Samples][ms].
- Reviews and threads: [SOS DT2][sos-dt2], [MusicRadar DT2][mr-dt2], [SOS DN2][sos-dn2], [MusicRadar Syntakt][mr-st],
  [Synthtopia Syntakt][synthtopia-st], [CDM Model:Samples][cdm-ms], [Elektronauts: DT2 requests][en-dt2-fr],
  [No undo][en-noundo], [Syntakt keyboard stuck][en-st-kb], [Syntakt requests][en-st-fr],
  [DN2 requests][en-dn2-fr].

**Teenage Engineering**

[op1-tk]: https://teenage.engineering/guides/op-1#track-keys-t1-t4
[op1-enc]: https://teenage.engineering/guides/op-1#encoder-commands
[op1-shift]: https://teenage.engineering/guides/op-1#shift
[op1-synth]: https://teenage.engineering/guides/op-1#synthesis-selection
[op1-help]: https://teenage.engineering/guides/op-1#help
[op1-seq]: https://teenage.engineering/guides/op-1#sequencers
[op1-pdf]: https://assets.teenage.engineering/_img/69f248938d433104c4dd1846_original.pdf
[sos-op1f]: https://www.soundonsound.com/reviews/teenage-engineering-op-1-field
[mr-op1-undo]: https://www.musicradar.com/music-tech/the-teenage-engineering-op-1-field-finally-gets-undo
[bonedo-op1]: https://www.bonedo.de/artikel/teenage-engineering-op-1-field
[gn-op1]: https://www.gearnews.com/teenage-engineering-op-1-field-review/
[mr-op1]: https://www.musicradar.com/reviews/teenage-engineering-op-1-field
[cdm-op1]: https://cdm.link/teenage-engineering-op-1-field-review-album/
[opxy-modes]: https://teenage.engineering/guides/op-xy/main-modes
[opxy-seq]: https://teenage.engineering/guides/op-xy/sequencer
[opxy-comp]: https://teenage.engineering/guides/op-xy/step-components
[sos-opxy]: https://www.soundonsound.com/reviews/teenage-engineering-op-xy
[meh-opxy]: https://magazinmehatronika.com/en/teenage-engineering-op-xy-review/
[en-opxy-58]: https://www.elektronauts.com/t/op-xy-z-user-thread/224028?page=58
[opz-if]: https://teenage.engineering/guides/op-z/interface-overview
[mr-opz]: https://www.musicradar.com/reviews/teenage-engineering-op-z
[eng-opz]: https://www.engadget.com/2019/02/19/teenage-engineering-op-z-review-synth/
[synthtopia-opz]: https://www.synthtopia.com/content/2019/01/21/teenage-engineering-op-z-review/
[ep-btn]: https://teenage.engineering/guides/ep-133/buttons-and-combos
[ep-sys]: https://teenage.engineering/guides/ep-133/system
[gn-ep]: https://www.gearnews.com/teenage-engineering-ep-133-k-o-ii-review-better-than-an-mpc/
[eng-ep]: https://www.engadget.com/teenage-engineerings-ko-ii-sampler-review-150038528.html
[po12]: https://teenage.engineering/guides/po-12
[po33]: https://teenage.engineering/guides/po-33/en

- OP-1 field guide v1.7.0: the web guide ([track keys][op1-tk], [encoders][op1-enc], [shift][op1-shift],
  [help][op1-help], [sequencers][op1-seq]) and the [PDF][op1-pdf] the web text was read from.
- The OP-XY guide ([main modes][opxy-modes], [sequencer][opxy-seq], [step components][opxy-comp]), the OP-Z guide
  ([interface][opz-if]), the EP-133 guide ([buttons and combos][ep-btn], [system][ep-sys]), the [PO-12][po12] and
  [PO-33][po33] guides.
- Reviews and threads: [SOS OP-1 field][sos-op1f], [MusicRadar: undo][mr-op1-undo], [Bonedo][bonedo-op1],
  [Gearnews OP-1][gn-op1], [MusicRadar OP-1][mr-op1], [CDM OP-1][cdm-op1], [SOS OP-XY][sos-opxy],
  [Mehatronika OP-XY][meh-opxy], [Elektronauts OP-XY][en-opxy-58], [MusicRadar OP-Z][mr-opz],
  [Engadget OP-Z][eng-opz], [Synthtopia OP-Z][synthtopia-opz], [Gearnews EP-133][gn-ep], [Engadget EP-133][eng-ep].

**Screen maps and trackers**

[m8]: https://cdn.shopify.com/s/files/1/0455/0485/6229/files/m8_operation_manual_v20260421.pdf
[m8c-intro]: https://cs.uwaterloo.ca/~plragde/flaneries/TM8C/Introduction.html
[m8c-prelude]: https://cs.uwaterloo.ca/~plragde/flaneries/TM8C/Prelude.html
[sos-m8]: https://www.soundonsound.com/reviews/dirtywave-m8-model02
[en-m8-1]: https://www.elektronauts.com/t/m8-tracker-part-1/125103?page=43
[en-m8-2]: https://www.elektronauts.com/t/m8-tracker-part-2/243500?page=47
[lsdj]: https://www.littlesounddj.com/lsd/latest/documentation/LSDj_9_2_6.pdf
[ptp]: https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2024/05/29122414/Polyend-TrackerPlus-Manual-1v2v0a.pdf
[ptm]: https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2023/11/10111213/Polyend-Tracker-Mini-Manual-2v2v1b.pdf
[mr-pt]: https://musicradar.com/reviews/polyend-tracker
[eng-pt]: https://www.engadget.com/polyend-tracker-groovebox-sampler-review-170118746.html
[pb-shortcuts]: https://backstage.polyend.com/t/what-are-the-polyend-trackers-shortcuts/245
[pb-shift]: https://backstage.polyend.com/t/shift-key-can-get-stuck/17369
[play-man]: https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2023/11/14185311/Polyend-Play-Manual-1v3.0.pdf
[sos-play]: https://www.soundonsound.com/reviews/polyend-play
[bb]: https://1010music.com/wp-content/uploads/2023/05/Blackbox-User-Manual-3.0-2023-05-04a.pdf
[sos-bb]: https://www.soundonsound.com/reviews/1010music-blackbox

- Manuals: [M8 v6.5.2][m8], [LSDj 9.2.6][lsdj], [Tracker+ 1.2][ptp], [Tracker Mini 2.2][ptm], [Play+ 1.3][play-man],
  [Blackbox 3.0][bb].
- The M8 Companion: [Introduction][m8c-intro], [Prelude][m8c-prelude].
- Reviews and threads: [SOS M8][sos-m8], [Elektronauts M8 part 1][en-m8-1], [part 2][en-m8-2],
  [MusicRadar Tracker][mr-pt], [Engadget Tracker][eng-pt], [Polyend backstage: shortcuts][pb-shortcuts],
  [stuck Shift][pb-shift], [SOS Play][sos-play], [SOS Blackbox][sos-bb].

**Pads and macros**

[deluge]: https://docs.google.com/document/d/1FAeJ5f1sl3kKJgvbKmGRe3PIMjkaYrh3eAXF05PAV6k/mobilebasic
[dl-ux]: https://mgabor3141.github.io/DelugeFirmware/development/deluge/ux_principles
[dl-comm]: https://mgabor3141.github.io/DelugeFirmware/features/community_features
[luke]: https://people.cs.gmu.edu/~sean/projects/synth/deluge.html
[dl-f-9675]: https://forums.synthstrom.com/discussion/comment/9675
[dl-f-10128]: https://forums.synthstrom.com/discussion/comment/10128
[ct]: https://fael-downloads-prod.focusrite.com/customer/prod/downloads/Circuit%20Tracks%20User%20Guide%20Version%202%20-%20EN.pdf
[sos-ct]: https://www.soundonsound.com/reviews/novation-circuit-tracks
[djtt-ct]: https://djtechtools.com/2021/05/27/review-novations-circuit-tracks-is-an-even-better-circuit-groovebox/
[mc101-ref]: https://static.roland.com/assets/media/pdf/MC-101_Reference_eng01_W.pdf
[mc101-up]: https://static.roland.com/assets/media/pdf/MC-101_update_eng09_W.pdf
[sos-mc]: https://www.soundonsound.com/reviews/roland-mc-101-mc-707
[attack-mc]: https://www.attackmagazine.com/reviews/gear-software/roland-mc-101/
[en-mc]: https://www.elektronauts.com/t/mc-707-101-roland-grooveboxes/103675?page=152
[xfm]: http://www.klangfarbe.com/files/xfm_manual_en_r2.pdf
[sos-xfm]: https://www.soundonsound.com/reviews/sonicware-liven-xfm

- Manuals and guides: [Deluge 3.0 manual][deluge], [community UX principles][dl-ux], [community features][dl-comm],
  [Circuit Tracks guide v2][ct], [MC-101 Reference][mc101-ref], [MC-101 v1.80 notes][mc101-up],
  [Liven XFM manual][xfm].
- Reviews and threads: [Sean Luke's Deluge critique][luke], [Synthstrom forum 9675][dl-f-9675],
  [10128][dl-f-10128], [SOS Circuit Tracks][sos-ct], [DJTT][djtt-ct], [SOS MC-101/707][sos-mc],
  [Attack MC-101][attack-mc], [Elektronauts MC][en-mc], [SOS Liven XFM][sos-xfm].

**Panel synths and keyboards**

[mf]: https://dl.arturia.net/products/microfreak/manual/microfreak_Manual_5_0_1_EN.pdf
[dt5000]: https://davetron5000.github.io/synth-docs/synths/arturia-microfreak.html
[kcs]: https://www.arturia.com/images/kb/articles_faq/keystep_pro_2.0/ksp_2.0_CheatSheet-v3.pdf
[sos-kp]: https://www.soundonsound.com/reviews/arturia-keystep-pro
[af-shift]: https://forum.arturia.com/t/feature-request-shift-latch/1388
[gs-ksp]: https://gearspace.com/threads/keystep-pro-not-saving-projects-patterns.1347171/
[xd]: https://www.korg.com/us/support/download/manual/0/837/4277/
[sos-xd1]: https://www.soundonsound.com/reviews/korg-minilogue-xd
[sos-xd2]: https://www.soundonsound.com/reviews/korg-minilogue-xd?page=2
[nts]: https://www.korg.com/us/support/download/manual/0/933/5214/
[fm2]: https://www.korg.com/us/support/download/manual/0/892/4866/
[ops]: https://www.korg.com/us/support/download/manual/0/946/5046/
[sos-ops]: https://www.soundonsound.com/reviews/korg-opsix
[mr-ops]: https://www.musicradar.com/reviews/korg-opsix

- Manuals: [MicroFreak 5.0.1][mf], [KeyStep Pro 2.0 cheat sheet][kcs], [minilogue xd][xd], [NTS-1 mk2][nts],
  [volca fm2][fm2], [opsix][ops].
- Reviews and threads: [davetron5000 MicroFreak notes][dt5000], [SOS KeyStep Pro][sos-kp],
  [Arturia forum: Shift latch][af-shift], [Gearspace KeyStep Pro][gs-ksp], [SOS minilogue xd p.1][sos-xd1],
  [p.2][sos-xd2], [SOS opsix][sos-ops], [MusicRadar opsix][mr-ops].

**The FM-1**

[mvave-rn]: https://yms-file-store.oss-cn-hongkong.aliyuncs.com/software/releaseNote/firmware/FM-1.txt
[fel]: https://github.com/hugelton/Felucca
[fel-controls]: https://github.com/hugelton/Felucca/wiki/Controls
[fel-features]: https://github.com/hugelton/Felucca/wiki/Features
[fel-58]: https://github.com/hugelton/Felucca/issues/58
[fel-59]: https://github.com/hugelton/Felucca/issues/59
[fel-40]: https://github.com/hugelton/Felucca/issues/40
[fel-39]: https://github.com/hugelton/Felucca/issues/39
[x0x]: https://charlesvestal.github.io/fm1-x0x/manual/

- [M-VAVE FM-1 release notes][mvave-rn], up to V16.
- Felucca: [repository][fel], [wiki: Controls][fel-controls], [wiki: Features][fel-features], issues [#58][fel-58],
  [#59][fel-59], [#40][fel-40], [#39][fel-39].
- [X0X manual][x0x].
- Skiff: [DESIGN.md](../../DESIGN.md), and `firmware/hal/fm1_input.h` for the panel.
