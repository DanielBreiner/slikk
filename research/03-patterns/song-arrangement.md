# Building songs from patterns: how other devices do it

Phase 3 research for the Skiff UX fork (see [../README.md](../README.md)), written 2026-12-03.

This document describes and compares how other hardware grooveboxes, samplers and trackers let people turn loops
and patterns into songs. It does not recommend anything; the short closing section only sorts the patterns found
into those that could fit the FM-1's controls and screen and those that clearly can't.

**Method and limits**
- Official manuals came first. The manual or firmware version used is named in each device section, and the
  section numbers refer to that version. Reviews and forum threads came second, for how the design feels in
  practice and what people complain about.
- The research ran as five parallel passes. Every link was opened by whoever cites it. Key claims behind the
  closing section were spot-checked against the manual text: the Lofi-12 XT song row, MPC pad entry, M8 play
  positions, and Elektron Song Mode exits.
- Reddit, MPC-Forums, Gearspace, ModWiggler and some retailers refused automated fetching. User voices therefore
  come mostly from Elektronauts, op-forums, Polyend Backstage, the Synthstrom and Ableton forums, chipmusic.org and
  reviews (Sound On Sound, MusicRadar, Digital DJ Tips, Audiofanzine).
- No videos were watched.
- Some things could not be confirmed. Where that matters, they are marked *unverified*.
- User opinion is thin for the Roland MC-707/101, Yamaha SEQTRAK, Korg and Sonicware.

**Words used here**
- **Pattern:** the device's basic loop. Depending on the device it holds one track or all tracks.
- **Locked across tracks:** one arrangement step decides what every track plays, for example a song row that
  names one multitrack pattern, or one scene.
- **Track-independent:** each track picks its own pattern, clip or chain, and may advance on its own clock.
- **Concepts:** the named ideas a user must hold in their head to build and play a song. The counts are rough.
  They were made by different researchers and are useful for ranking, not as exact numbers.
- **Gestures (a)–(f)** follow the brief:
  - (a) make a song from existing patterns;
  - (b) repeat a section;
  - (c) insert, delete or reorder a section;
  - (d) see where you are while playing, and jump;
  - (e) perform it live;
  - (f) capture a live performance into a song.

---

## 1. Comparison table

| Device | Unit of arrangement | Locked across tracks or track-independent | How repeats and lengths are expressed | Linear, live or both | Concepts | Screen (and pads) |
|---|---|---|---|---|---|---|
| **Elektron Song Mode**: Digitakt II, Digitone II, Syntakt, Digitakt I (OS 1.40+) | Song row naming one pattern | Locked: one pattern for all tracks, plus per-row track mutes | Play count per row (including infinite); row length 2–1024 steps overrides the pattern length | Linear song. Live: jump to a row, loop the current row, mutes. Picking a pattern leaves Song mode | ~14 | 128×64 mono OLED, 16 trig keys |
| **Elektron classic chain**: Digitakt I, Model:Samples, Model:Cycles | Temporary chain of up to 64 patterns | Locked | Enter the same pattern again | Live only, not saved | 3 | 128×64 mono display |
| **Elektron Octatrack Arranger** | Arrangement row: pattern + scene pair + mutes + transpose + BPM | Locked, with per-row mutes | REP (repeats), OF (offset), LN (length) per row; LOOP, JUMP and HALT command rows | Both: linear, plus live row queuing | ~20 | 128×64 mono LCD |
| **TE OP-1 field** | Tape: audio on 4 tracks | Independent audio lanes | Copy the audio (lift, then drop); loop in and out points | Both: you record live onto tape | 9 | Colour screen, no pads |
| **TE OP-XY** | Scene (a pattern per track, plus mutes and volumes), then a song list of scenes | Pattern choice is per track inside a scene; song steps are locked | Enter the scene again (no count); a scene lasts as long as its longest pattern | Both | 9 | 480×222 IPS, keyboard |
| **TE OP-Z** | Pattern chain of up to 32 | Locked; tracks may have different lengths inside a pattern | Repeat in chain *unverified*; workaround is to stretch a track's step length | Mostly live | 8 | None: LEDs, optional phone app |
| **TE EP-133 K.O. II** | Scene (a pattern per group A–D), then song positions 1–99 | Per group inside a scene; song steps are locked | Add the same scene at another position, or make the pattern longer; LOOP holds | Both | 8 | Segment and icon display, 12 pads |
| **TE Pocket Operators** | Chain | Locked | Press the pattern again ("1,1,1,4") | Live chain that loops | 2 | Segment LCD, 16 keys |
| **Ableton Live** (reference) | Session: clip in a slot, scene = row. Arrangement: timeline | Independent clips; a scene launches a whole row | Clip loop length; Follow Action time and multiplier; timeline duration | Both, plus Arrangement Record capture | ~16 | Computer screen and mouse |
| **Ableton Push 3** (standalone) | Clip and scene on an 8×8 grid | As Live | Clip length; follow actions; scene length | Live only. The timeline is not available standalone | ~21 | 8×8 RGB pads + display |
| **Synthstrom Deluge** | Song view: clip rows grouped into colour sections. Arranger: clip instances on lanes | Independent clips; sections group them | Section repeat count (INFI / N / SHAR); an instance's span loops its clip | Both, plus RECORD+SONG capture | ~13 | 16×8 RGB grid; 4-character 7-segment or small OLED |
| **Novation Circuit Tracks / Rhythm** | Per-track pattern chain, then scene (16), then scene chain | Chains per track (polymetric); scenes lock | No counts: chain length, or duplicate scenes | Live, plus a looping scene chain | 9 | None: 4×8 RGB pads |
| **Roland MC-707 / MC-101** | Clip, then scene (up to 128), then scene chain; plus a clip chain per clip | Clip chains per track; scenes lock | Scene LENGTH in master clocks; clip NEXT CLIP and LENGTH | Live, plus automatic chains | ~10 | 256×80 LCD (707) or 16×2 character LCD (101); 16 pads |
| **Yamaha SEQTRAK** | Scene, then song (up to 16 scenes) | Scenes lock | Scene length AUTO or N measures | Both | 7 | None: LEDs |
| **Polyend Tracker / Tracker+** | Song slot naming one pattern | Locked. Perform mode swaps patterns per track but isn't saved | Duplicate slots; loop pattern | Both | 7 | 7″ 800×480 + 48 pads |
| **Polyend Play / Play+** | Run of adjacent pattern pads = chain | Locked | Copy the pattern into the next pad | Both | 6 | 240×320 + 8×16 pad grid |
| **Dirtywave M8** | Song row of 8 chain cells; chain → phrase | Independent: each track has its own play position | Same chain on the next row; repeat a phrase inside a chain; transpose per chain entry | Both (Live mode) | 11 | 320×240-class colour IPS, 8 keys |
| **LSDJ** (Game Boy) | Song row of 4 chain cells; chain → phrase | Independent | As M8 | Both (Live mode) | 10 | 160×144, D-pad + 4 buttons |
| **picoTracker** | As M8 (8 columns) | Independent | As M8 | Both | ~6 | 320×240 LCD, buttons |
| **nanoloop** one / two | Song steps naming stored patterns | *Unverified* | Copy a value to the next step | Linear, plus manual loading | ~4 | Game Boy / Game Boy Advance |
| **Akai MPC** (OS 3.x) | Song step (sequence + repeats); Arrange timeline; clips with the paid Pro Pack | Locked: a sequence holds every track | Repeats 1–999, or Hold | Both | 10 (14 with Pro Pack) | 7″ touchscreen + 16 pads |
| **Squarp Hapax** | Section (every track's pattern + mutes), then song of section + duration | Per-track launching; sections lock | Duration per song entry | Both | 10 | Two screens + 128-pad grid |
| **1010music Blackbox** 3.x | Scene (sequence grid + pad grid + play count), then song (up to 32) | Independent sequences; a scene sets all of them except cells marked Keep | Play count × the longest sequence | Both | 13 | 3.5″ touchscreen, no pads |
| **Sonicware Liven** (XFM, 8bit Warps, Lofi-12, Bass&Beats, Ambient Ø) | Temporary chain | Locked | None | Live | 5 | Segment LCD + 16 step keys |
| **Sonicware Lofi-12 XT** | Song row: pattern, repeats, steps, tempo | Locked | Repeats and steps per row | Linear | 6 | 1.5″ OLED + 4 knobs + D-pad |
| **Korg volca** (sample2, drum, fm2) | Contiguous range of memory slots | Locked | None | Live range | 5 | LED digits + 16 step keys |
| **Korg electribe 2** | Each pattern stores CHAIN TO and CHAIN REPEAT; Pattern Set for launching | Locked | CHAIN REPEAT 1–64 | Both, thinly | 7 | Mono LCD + 16 pads |
| Roland SP-404MKII | Pattern chain (16 per project) | Locked | REMAIN repeat modes | Linear chain | ~4 | Small LCD + 16 pads |
| Arturia BeatStep Pro / KeyStep Pro | Chain per sequencer or track; scenes store chains | Independent | Enter a pattern twice | Live | ~5–6 | LEDs / small OLED |

---

## 2. Devices

### 2.1 Elektron Song Mode: Digitakt II, Digitone II, Syntakt (and Digitakt I)

**Sources**
- Digitakt II manual, OS 1.17 ([PDF](https://www.elektron.se/media/2026/10/Digitakt-2-User-Manual_ENG_OS1.17_260930.pdf)): §10.1.3 Chains, §10.9 Song Mode, §8.5.3 Mute Mode.
- Digitone II manual, OS 1.12 ([PDF](https://www.elektron.se/media/2026/11/Digitone-2-User-Manual_ENG_OS1.12_261125.pdf)): §10.13.
- Syntakt manual, OS 1.42 ([PDF](https://www.elektron.se/media/2026/10/Syntakt-User-Manual_ENG_OS1.42_260930.pdf)): §9.11–9.12.
- Digitakt I manual, OS 1.54 ([PDF](https://www.elektron.se/media/2026/10/Digitakt-User-Manual_ENG_OS1.54_260930.pdf)): §10.10–10.11.

All four share one Song Mode, with near-identical manual text. Only the way in differs: Digitakt II and Digitone II
have a dedicated [SONG] key, while Syntakt and Digitakt I use [SONG MODE] + [YES].

**History**
- Digitakt II and Digitone II had Song Mode at launch.
- Syntakt got it in OS 1.10 (September 2022), when the [···] key became [SONG MODE] ([release notes](https://www.elektron.se/release-notes/syntakt-os-release-notes)).
- Digitakt I got it in OS 1.40 ([announcement](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-and-digitone-keys/180351), [CDM](https://cdm.link/elektrons-song-mode-os-updates-at-a-glance/)).

**Model**
- A project holds 16 songs. A song holds up to 99 rows plus a fixed END row, set to LOOP or STOP.
- Each row names one of 128 patterns (banks A–H × 16) and has these columns:
  - **LABEL:** a keyword from a list (Verse, Chorus, Fill…) or the pattern's name. It is not free text.
  - **PTN:** the pattern.
  - **PLAY COUNT:** how many times the row plays.
  - **LENGTH:** 2–1024 steps. It defaults to the pattern's length. Values from 1000 up show as K00–K24, to fit in
    three characters.
  - **TEMPO:** BPM and swing. One song-wide BPM can override every row.
  - **MUTE:** per-track mutes. They start as a copy of the pattern's mutes.
- A row has no offset, transpose, scene or fill.
- A **chain** is a separate, temporary object: up to 64 patterns, lost on power-off or when a new pattern is
  picked.
- Song mode is a playback **state** you enter and leave. Picking a pattern leaves it.

**Concepts (~14):** pattern and bank, chain, song, Song mode state, row, label, play count, row length, row tempo vs
song tempo, row mutes vs pattern mutes vs global mutes, END row, playhead vs selected row (two cursors), temporary
row loop, and pattern change length (CHANGE or CH.LEN).

**Gestures** (Digitakt II and Digitone II; Syntakt and Digitakt I where they differ)
- **(a) Make a song**
  - [SONG] + [TRIG 1–16] picks a song and enters Song mode. On Syntakt: [SONG MODE], then [YES].
  - [FUNC] + [SONG], or [SONG] twice, opens the edit screen.
  - An empty song offers two ways in:
    - INSERT ROW ([FUNC] + [DOWN]);
    - **CREATE ROWS FROM CHAIN** ([YES]). This uses the current chain, or lets you build one on the trig keys.
  - Set PTN with the data knob. [FUNC] + turn jumps a whole bank.
- **(b) Repeat**
  - Use the play count column. It repeats a single row only; a multi-row section has to be duplicated row by row.
  - END = LOOP repeats the whole song.
  - Live: [SONG] + [LEFT] loops the current row until pressed again. On Syntakt: [SONG MODE] + [LEFT].
- **(c) Insert, delete, reorder**
  - [FUNC] + [DOWN] inserts a copy of the row below it. [FUNC] + [UP] deletes.
  - [FUNC] + [REC] copies a row, [FUNC] + [STOP] pastes, [FUNC] + [PLAY] resets a row to the pattern's defaults.
  - There is **no move-row**. To reorder, copy and paste or re-pick PTN.
- **(d) Where you are, and jumping**
  - Outside the edit screen, a one-line header shows song, row n/total, label and pattern. It doubles as a
    progress bar for the current row.
  - The edit screen shows a playhead arrow.
  - [SONG] + [UP]/[DOWN] moves the "play next" pointer. In the edit screen, a row number + [YES] moves the playhead.
  - [STOP] then [PLAY] resumes; [STOP] twice returns to the start.
- **(e) Live**
  - **Queuing a pattern:** [PTN] + [TRIG] queues it. The number flashes, and it switches at the end of the pattern
    or after CHANGE steps. But it **leaves Song mode**.
  - **No Direct Jump:** Digitakt II has no Direct Jump mode ([SOS](https://www.soundonsound.com/reviews/elektron-digitakt-ii)).
  - **Chains on the fly:** use the chain creator ([PTN], then [FUNC] + [YES]), or the old gesture of holding
    [PTN] + [TRIG].
  - **Mutes:** global, per pattern, or "prepared" (hold [FUNC], press trigs, and they apply on release).
    - Prepared mutes are not bar-quantised.
    - Pattern-mute moves made while a song plays are **written into the row**, but global mutes are not ([thread](https://www.elektronauts.com/t/song-mode-and-purple-mute-mode/195461)).
  - **Switching songs:** [SONG] + [TRIG] switches at once, and the next song starts at row 2 ([thread](https://www.elektronauts.com/t/digitakt-ii-song-cueing/219547)).
- **(f) Capture a performance**
  - **Not possible.** Picking a pattern exits Song mode (§10.9.3; [thread](https://www.elektronauts.com/t/performing-pattern-changes-and-recording-in-song-mode/194132)).
  - Partial routes:
    - play a chain live, then use CREATE ROWS FROM CHAIN (empty songs only);
    - mute moves during playback land in the rows.

**Praise**
- **Easy to read and reuse:**
  - The progress bar makes changes easy to time, and the row loop stretches a section ([intro thread p.25](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-and-digitone-keys/180351?page=25)).
  - One pattern can be reused across rows with different mutes ([same page](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-and-digitone-keys/180351?page=25)).
  - Turning a chain into a song is liked ([same page](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-and-digitone-keys/180351?page=25)).
- **Predictable:**
  - Fixed, predictable order ([p.37](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-digitone-keys/180351?page=37)).
  - "Set and forget" backing for players with busy hands ([thread](https://www.elektronauts.com/t/song-mode-and-purple-mute-mode/195461)).
  - Section labels on the Mk2 boxes ([thread](https://www.elektronauts.com/t/new-to-song-mode-confused-with-99-row-limit/235488)).

**Complaints**
- **Row and loop limits:**
  - The 99-row cap fills up when mute changes are automated with extra rows ([thread](https://www.elektronauts.com/t/new-to-song-mode-confused-with-99-row-limit/235488)).
  - No multi-row loop or jump ([Digitone II requests](https://www.elektronauts.com/t/digitone-ii-feature-requests/222352?page=3), [Syntakt requests](https://www.elektronauts.com/t/the-syntakt-feature-request-thread/171209?page=48)).
  - Row loop is a song-wide state that has to be re-enabled on each row ([thread](https://www.elektronauts.com/t/song-mode-loop-question/208859)).
- **Mutes are confusing:**
  - Live changes overwrite the stored row mutes.
  - Loading a song doesn't revert them.
  - Pattern and global mutes can't be seen together.
  - Sources: [thread](https://www.elektronauts.com/t/song-mode-and-purple-mute-mode/195461), [p.37](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-digitone-keys/180351?page=37).
- **Missing features:**
  - No song-to-song chaining; the END row only offers LOOP or STOP ([thread](https://www.elektronauts.com/t/digitakt-ii-song-cueing/219547)).
  - No per-row offset, so users make shifted copies of patterns ([p.25](https://www.elektronauts.com/t/introducing-song-mode-on-digitakt-syntakt-digitone-and-digitone-keys/180351?page=25)).
  - Labels can't be renamed ([Syntakt requests](https://www.elektronauts.com/t/the-syntakt-feature-request-thread/171209?page=48)).
  - Prepared mutes aren't bar-quantised ([Digitakt II requests](https://elektronauts.com/t/digitakt-ii-feature-requests/212456?page=4)).
- **Notes and effect tails are cut at row changes** ([2026 thread](https://www.elektronauts.com/t/while-recording-in-song-mode-continuous-sounds-get-cut-between-pattern/244881)).

**Screen (128×64)**
- **Edit screen**, from top to bottom:
  - a header with the song and a position counter;
  - a column header: #, LABEL, PTN, and icons for count, length, tempo and mute;
  - **5 rows plus END**, with the selected row between dotted lines and a playhead arrow in the margin.
- **Mutes** show as one icon per row. [YES] opens a sub-screen where the trig keys toggle tracks.
- **Editing:** the arrow keys move between cells, and any data knob edits the highlighted field. Pressing a knob
  while turning it scrolls faster ([thread](https://www.elektronauts.com/t/new-to-song-mode-confused-with-99-row-limit/235488)).

### 2.2 Elektron classic chains: Digitakt I, Model:Samples, Model:Cycles

**Sources:** Digitakt I §10.10 ([PDF](https://www.elektron.se/media/2026/10/Digitakt-User-Manual_ENG_OS1.54_260930.pdf)), Model:Samples OS 1.13 §8.13 ([PDF](https://www.elektron.se/media/2024/10/Model-Samples-User-Manual_ENG_OS1.13_241030.pdf)), Model:Cycles OS 1.13 §9.13 ([PDF](https://www.elektron.se/media/2024/10/Model-Cycles-User-Manual_ENG_OS1.13_241030.pdf)).

**Gesture**
- Digitakt I: hold [PTN] + [TRIG] for the first pattern, release [PTN], then press further trigs in order, each
  while holding the previous one.
- Model:Samples and Model:Cycles: the same, with [PATTERN] held for the bank.
- Pressing a trig again repeats that pattern.

**Model**
- Up to 64 patterns.
- **Not saved:** a chain is lost when a new pattern is picked or the power goes off.
- A queued pattern flashes and switches at the end of the pattern, or after CH.LEN steps on Digitakt I.
- The Model:Samples and Model:Cycles manuals have no song mode at all.
- **Concepts:** 3 (pattern, bank, chain).

**Users:** before 2022, the fact that chains could not be saved was the main Digitakt gripe ([thread](https://www.elektronauts.com/t/song-mode-digitakt/48441?page=20)).
The gesture itself is liked because it can be done mid-performance with one hand.

### 2.3 Elektron Octatrack Arranger

**Source:** manual OS 1.40A, §14 The Arranger ([PDF](https://elektron.se/wp-content/uploads/2024/09/Octatrack-User-Manual_ENG-OS1.40A_220204.pdf)). This is the MkI edition with MkI key names.

**Model**
- 8 arrangements per project, up to 256 rows each.
- A row has these columns:
  - PAT (pattern) and REP (repeats);
  - OF (start offset) and LN (length override);
  - SCENE A and SCENE B;
  - T (MIDI transpose) and B (BPM);
  - M (mutes for 8 audio + 8 MIDI tracks).
- **Command rows:**
  - HALT;
  - LOOP: back to a row, a set number of times or forever. Loops can be nested;
  - JUMP: to a row number;
  - REM: a text comment.
- An arrangement can chain to one other arrangement.
- Needs an explicit SAVE; an asterisk marks unsaved changes. Sends and receives MIDI Song Position.

**Concepts (~20):** all of Elektron's pattern concepts, plus scenes, arrangement, row columns, command rows, loop
nesting, arrangement chain and save/reload.

**Gestures**
- [FUNCTION] + [PATTERN] enters arranger mode. [FUNCTION] + [BANK] opens the arranger menu (EDIT, copy, paste,
  clear, undo).
- [FUNCTION] + [DOWN]/[UP] inserts or removes a row.
- PAT can be set with the LEVEL knob or with [BANK]/[PATTERN] + [TRIG].
- Command rows are reached by turning LEVEL anticlockwise past A01.
- **Live:** move to a row and press [ENTER/YES]. Hollow arrows mark the row as queued, and it starts when the
  current row ends.

**Screen**
- The edit view shows about 6 rows of ROW PAT REP OF LN SCENE T B M, with a bars:beats:steps counter.
- The main screen keeps a 4-row mini list of the arrangement.

**Praise**
- Underrated once learnt ([thread](https://www.elektronauts.com/t/octatrack-arranger-jump-backwards/142132)).
- Good for dropping in and out during a performance ([thread](https://www.elektronauts.com/t/song-mode-experience/140334)).
- Used as a *live launcher*: each pattern sits in a forever-looping row with its own scene pair ([thread](https://www.elektronauts.com/t/arranger-as-alternative-pattern-play-mode/557)).
- The only way to automate tempo ([tips p.3](https://www.elektronauts.com/t/arranger-tips/8741?page=3)).

**Complaints**
- JUMP only goes forward ([thread](https://www.elektronauts.com/t/octatrack-arranger-jump-backwards/142132)).
- LN tops out at 512 steps. Stopping mid-row resumes mid-row. Re-entering the mode jumps back to the last row
  ([tips p.3](https://www.elektronauts.com/t/arranger-tips/8741?page=3)).
- Tedious to program ([thread](https://www.elektronauts.com/t/arranger-as-alternative-pattern-play-mode/557)).
- Static compared with switching patterns by hand ([thread](https://www.elektronauts.com/t/song-mode-experience/140334)).

### 2.4 Teenage Engineering OP-1 field: tape

**Source:** [OP-1 field guide](https://teenage.engineering/guides/op-1), sections tape mode, tape tricks, shift functions, mixdown and sequencers (firmware 1.7.0).

**Model**
- Arrangement happens on the **tape**, not in the sequencers. The sequencers hold note data, only one plays at a
  time, and there is no pattern chain or song mode.
- A tape has 4 stereo tracks, 6 minutes per track at normal speed, and up to 8 tapes in memory.
- A tape holds audio only. "Reels are not Projects": no instrument or mixer state is saved with them
  ([SOS](https://www.soundonsound.com/reviews/teenage-engineering-op-1-field)).
- Mixdown bounces the tape to "album" side A or B.

**Concepts (9):** tape, track T1–T4, take, lift/drop/split/join, loop in/out/toggle, tape tricks, tape browser,
mixdown, and sequencers as separate note data.

**Gestures**
- **(a) Make a song:** there is no step from patterns to song. You play the sequencer or the keys onto a tape track:
  hold record, play, press stop. shift + rec arms with a count-in.
- **(b) Repeat**
  - Set loop in (key 1) and loop out (key 2).
  - shift + lift lifts all four tracks inside the loop. Drop pastes them at the tape head; on the original OP-1,
    pressing drop again pastes another copy ([original guide](https://teenage.engineering/guides/op-1/original/tape-mode)).
- **(c) Insert, delete, reorder**
  - lift (cut), drop (paste at head), split (scissors), join (shift + split).
  - tape + ←/→ undoes and redoes. shift + blue encoder slides a take.
  - A ripple insert that opens a gap is *unverified*.
- **(d) Where you are, and jumping**
  - The screen shows a time counter, reels, four lanes of coloured takes, a centre head line and a loop bar.
  - The blue encoder scrubs; the arrow keys rewind and fast-forward.
  - The original OP-1 jumps by bar with shift + `<`/`>`.
- **(e) Live:** "tape tricks" on keys 1–8: loop in, loop out, loop on/off, break, reverse, chop, memo 1 and memo 2.
  The grey encoder sets tape speed.
- **(f) Capture a performance:** inherent. Everything is recorded in real time.

**Praise**
- An "interesting workflow for creating complex loops" ([MusicRadar](https://musicradar.com/news/8-things-op-1-field)).
- Loops can be copied and pasted, so you are not stuck with one take ([Elektronauts p.56](https://www.elektronauts.com/t/teenage-engineering-op-1/30505?page=56)).

**Complaints**
- An "archaic" way to arrange; users feel "stuck in 4-bar loops", and the tape tricks have to be relearned each
  time ([same page](https://www.elektronauts.com/t/teenage-engineering-op-1/30505?page=56); these posts may be
  about the original OP-1).
- Moving loop points by encoder is never fast enough ([op1tips](https://github.com/ratbag98/op1tips)).
- A tape keeps no sound or mixer state ([SOS](https://www.soundonsound.com/reviews/teenage-engineering-op-1-field)).

**Hardware notes**
- The tape screen is itself the arrangement view: one head, four lanes, one loop bar.
- Editing means "put the take under the head, then press a verb key".
- There are no named sections. The structure is wherever the audio happens to sit.

### 2.5 Teenage Engineering OP-XY: scenes and song

**Sources:** [guide: arrange](https://teenage.engineering/guides/op-xy/arrange) (v1.2.0) and [guide: workflow](https://teenage.engineering/guides/op-xy/workflow); [release notes](https://teenage.engineering/downloads/op-xy) up to OS 1.2.5.

**Model**
- The hierarchy is pattern → scene → song → project.
- A scene stores which pattern each track plays, plus track volumes and mutes. It "is as long as its longest
  pattern".
- Since OS 1.1.0 a project setting can change how scene length is calculated.

**Limits** (the documents disagree)
- Patterns per track: 16 (raised from 9 in OS 1.1.15).
- Scenes: 99.
- Scenes per song: 96 (32 at launch).
- Songs per project: 14 in the arrange guide; 9 on the workflow page and product page; SOS says 10.

**Concepts (9):** track, pattern, sound link, link track, scene, song, project, queued/delayed scene, song loop.

**Gestures**
- **(a) Make a song**
  - In arrange mode, track button + white knob picks each track's pattern.
  - Scenes are picked with shift + accidental key. d# opens scenes 10–99, typed on the accidentals.
  - **Selecting an empty scene duplicates the current one.**
  - shift + arrange enters song mode. shift + accidentals appends scenes in order: the song is *typed as scene
    numbers on the keyboard*.
- **(b) Repeat:** add the scene again. No repeat count is documented.
- **(c) Insert, delete, reorder**
  - shift + M2/M3 moves between song slots, which "allows you to insert scenes between others".
  - shift + M4 removes a scene from the song; shift + M1 clears the order.
  - There is no move.
- **(d) Where you are, and jumping**
  - shift + (−)/(+) cues a later scene, which takes effect at the end of the current one.
  - SOS notes "no persistent indication of playback position" ([SOS](https://www.soundonsound.com/reviews/teenage-engineering-op-xy)). Since OS 1.1.3 the song screen scrolls to
    follow playback.
- **(e) Live**
  - Scene changes are instant by default and keep the current step position.
  - To queue: hold shift, tap play, then pick a scene.
  - Mutes: click the white knob, or shift + track button inside a scene.
  - Scene edits are destructive.
- **(f) Capture a performance:** not possible. Users record the audio of their jams instead ([Katmat #7412](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7412)).

**Praise**
- Like the Octatrack arranger ([#7004](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7004)).
- "Song mode is very easy - just type in the numbers" ([#7866](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7866)).
- Scenes are "very powerful" ([#7415](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7415)).

**Complaints**
- A "jumble of scene numbers that I need to write down"; no way to edit, insert or ripple-delete ([#7412](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7412)).
- Arranging is "a chore" ([#6996](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/6996)).
- "Glorified scene switcher", on the launch firmware ([p.158](https://www.elektronauts.com/t/teenage-engineering-op-xy/222698?page=158)).
- Wants per-track clip launching rather than preset scenes ([#7838](https://www.elektronauts.com/t/op-xy-z-user-thread/224028/7838)).
- The song looped forever until OS 1.0.45 added stop-at-end ([thread](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=290)).

**Hardware notes**
- The arrange screen shows each track's patterns as stacked clips.
- Song mode is a grid of slots filled by typing scene numbers.
- Scenes have numbers but no names, which is the root of the "jumble" complaint.

### 2.6 Teenage Engineering OP-Z

**Sources:** [guide: project](https://teenage.engineering/guides/op-z/project), [track](https://teenage.engineering/guides/op-z/track) and [mixer](https://teenage.engineering/guides/op-z/mixer) (firmware 1.2.45).

**Model**
- 10 projects × 16 patterns. A pattern holds all 16 tracks.
- Each track has its own step count and step length: polymetric inside a pattern, from 1 up to 144 steps.
- A song is a **pattern chain** of up to 32 patterns. It can be saved to a white piano key.
- The active mute group is stored per pattern.

**Concepts (8):** project, pattern, track length, chain mode, saved chain, mute group, snapshot, instant vs queued
switching.

**Gestures**
- **(a) Make a song:** hold PROJECT + PLAY, then keep holding PROJECT and press pattern keys. PROJECT + a white
  key saves the chain.
- **(b) Repeat:** repeating a pattern inside a chain is *unverified*. The workaround is to slow one track's step
  length so the pattern lasts longer ([op-forums](https://op-forums.com/t/op-z-song-limits-possible-to-chain-songs-or-make-a-pattern-repeat-so-not-to-lose-a-slot/20410)).
- **(c) Insert, delete, reorder:** not possible. A chain can only be re-recorded ([op-forums](https://op-forums.com/t/anyone-worked-out-how-to-unchain-edit-chained-patterns/7806)).
- **(d) Where you are:** LEDs only, unless a phone app is attached.
- **(e) Live**
  - PROJECT + pattern key switches **instantly** and keeps each track's step position.
  - To queue a switch, make a one-pattern chain ([Elektronauts](https://www.elektronauts.com/t/problem-with-program-change-from-op-z/140402)).
  - MIXER + track keys mutes.
- **(f) Capture a performance:** not possible.

**Praise**
- Instant switching is a quick way to throw in variations and fills ([SOS](https://www.soundonsound.com/reviews/teenage-engineering-op-z)).
- Patterns remember their mute group, so copied patterns can sequence mutes ([op-forums](https://op-forums.com/t/chaining-mute-groups-instead-of-patterns/7703)).

**Complaints**
- Chains can't be edited ([op-forums](https://op-forums.com/t/anyone-worked-out-how-to-unchain-edit-chained-patterns/7806)).
- Saving a chain erased the previous one ([op-forums](https://op-forums.com/t/saving-songs-cant-be-done/15455)).
- The 32-slot cap ([op-forums](https://op-forums.com/t/op-z-song-limits-possible-to-chain-songs-or-make-a-pattern-repeat-so-not-to-lose-a-slot/20410)).
- "Interface can be cryptic" ([MusicRadar](https://www.musicradar.com/reviews/teenage-engineering-op-z)).

### 2.7 Teenage Engineering EP-133 K.O. II

**Sources**
- [guide: workflow](https://teenage.engineering/guides/ep-133/workflow), [modes §8.3](https://teenage.engineering/guides/ep-133/modes), [system](https://teenage.engineering/guides/ep-133/system) and [what's new](https://teenage.engineering/guides/ep-133/whats-new).
- Song mode arrived in **OS 2.0** (April 2025). The latest OS is 2.5.1.

**Model**
- 9 projects, each with 4 groups (A–D) of 99 patterns. A pattern can be up to 99 bars.
- 99 scenes. Each scene is one pattern per group ([unofficial manual](https://gabrielroth.com/ko2/)).
- A song has up to 99 positions, each naming a scene. A position lasts as long as its longest pattern.

**Concepts (8):** project, group, pattern, scene, commit, song position, scene-timing setting, loop.

**Gestures**
- **(a) Make a song**
  - Hold a group + (−)/(+) to pick its pattern.
  - SHIFT + MAIN "commits", which duplicates the current scene.
  - Hold MAIN + ENTER opens the song editor. SHIFT + GROUPA appends a scene; SHIFT + (−)/(+) changes a position's
    scene.
- **(b) Repeat:** repeat the position, or make the patterns longer. LOOP (SHIFT + TEMPO) pauses the song's progress
  while active.
- **(c) Insert, delete, reorder:** SHIFT + GROUPC cuts a position; SHIFT + GROUPD inserts.
- **(d) Where you are, and jumping**
  - The display shows the position number.
  - (−)/(+) moves between positions. PLAY plays from the selected position; SHIFT + PLAY plays from the top.
- **(e) Live**
  - MAIN + (−)/(+) or the numpad switches scenes.
  - A **system setting** decides when: 410 = immediately, 411 = at the end of the bar, 412 = at the end of the
    pattern. Song loop is on or off (420/421).
- **(f) Capture a performance:** not documented.

**Praise**
- "Intuitive and fits the KO's workflow perfectly" ([p.290](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=290)).
- Changing scene at the end of the pattern is "very nice" ([p.284](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=284)).

**Complaints**
- "Looked like more than I wanted to do" ([p.284](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=284)).
- The song always looped, before 2.0.1 ([p.290](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=290)).
- A scene could only be deleted if its patterns were empty ([same page](https://www.elektronauts.com/t/teenage-engineering-ep-133-k-o-ii/203660?page=290)).

**Hardware notes**
- The song editor is a **single position counter** on a numbers-and-icons display. There is no list view.
- The EP-1320 has scenes and commit but no song mode ([guide](https://teenage.engineering/guides/ep-1320/workflow)).

### 2.8 Teenage Engineering Pocket Operators

**Sources:** [PO-12 guide](https://teenage.engineering/guides/po-12), [PO-33 guide](https://teenage.engineering/guides/po-33/en).

- **Gesture:** hold PATTERN and press keys 1–16 in order. Repeats are allowed ("1,1,1,4"), and the chain loops.
- **Length:** up to 16 patterns (PO-12) or 128 (PO-33).
- **Scope:** one gesture and two concepts. There is no editing.
- SOS calls it "a friendly method of chaining them" ([SOS](https://www.soundonsound.com/reviews/teenage-engineering-pocket-operators)).
- It is the floor of this survey: **a song typed as a sequence of key presses**.

### 2.9 Ableton Live: Session vs Arrangement (the reference model)

**Sources:** Live 12 manual: [Session View](https://www.ableton.com/en/live-manual/12/session-view/), [Arrangement View](https://www.ableton.com/en/live-manual/12/arrangement-view/), [Launching Clips](https://www.ableton.com/en/live-manual/12/launching-clips).

**Model**
- **Session view** is a grid of clip slots, with tracks as columns and scenes as rows. Each track plays one clip at
  a time.
- A scene launches every clip in its row, then selects the next scene, so a set can be played from top to bottom.
  Scenes can carry their own tempo and time signature.
- **What a clip carries:**
  - a launch mode (Trigger, Gate, Toggle, Repeat), legato and launch quantisation;
  - **Follow Actions**: A/B with chance, time, multiplier and linked; actions are Stop, Play Again,
    Previous/Next/First/Last, Any, Other and Jump.
- **Scenes** have Follow Actions too. Once triggered, they override the clips' own.
- **Arrangement view** is a linear timeline. In each track, Session and Arrangement playback exclude each other:
  launching a clip takes that track off the timeline until **Back to Arrangement** is pressed.

**Concepts (~16):** clip, slot, track, scene, Session view, Arrangement view, launch quantisation, launch mode,
legato, stop button, follow action, scene follow action, Back to Arrangement, Arrangement Record, locator, and the
"…Time" commands.

**Gestures**
- **(a) Make a song.** Three ways:
  - Arm **Arrangement Record** and launch clips and scenes. Live writes the launches, clip changes and automation
    onto the timeline.
  - Drag clips from Session onto the timeline ([MusicRadar](https://musicradar.com/how-to/how-to-arrange-tracks-in-ableton-live-from-session-to-arrangement-view)).
  - Stay in Session: **Capture and Insert Scene** turns what is playing now into a new scene, and the scenes are
    played in order.
- **(b) Repeat:** Duplicate Time or the loop brace on the timeline; in Session, a scene follow action of Play Again
  with a multiplier.
- **(c) Insert, delete, reorder:** Cut, Paste, Duplicate and Delete Time, and Insert Silence, act on all tracks at
  once (§6.11). In Session, scenes are dragged with the mouse.
- **(d) Where you are, and jumping:** an overview strip, Follow mode and locators. Jumping to a locator obeys launch
  quantisation.
- **(e) Live**
  - Launch clips and scenes with global quantisation; stop buttons; legato.
  - Removing stop buttons stops scene launches from killing tracks that should keep playing ([SOS](https://www.soundonsound.com/techniques/ableton-live-session-arrangement-views?amp)).
- **(f) Capture a performance:** Arrangement Record "logs all of your actions" as clips. Shift-click Record waits
  for the first launch.

**Praise**
- Session is "for trying out different song ideas, sections" ([forum](https://forum.ableton.com/viewtopic.php?p=1737817)).
- Arrangement Record works especially well with a hardware controller ([MusicRadar](https://musicradar.com/how-to/how-to-arrange-tracks-in-ableton-live-from-session-to-arrangement-view)).
- Launches are "painted" into the timeline ([SOS](https://www.soundonsound.com/techniques/ableton-live-session-arrangement-views?amp)).

**Complaints**
- "I really don't understand the relationship between session view and arrangement" ([forum](https://forum.ableton.com/viewtopic.php?p=1737817)).
- Session work can leave you with "a set of repeating loops" rather than a song, and recording leaves many small
  clips to consolidate ([MusicRadar](https://musicradar.com/how-to/how-to-arrange-tracks-in-ableton-live-from-session-to-arrangement-view)).
- Jumping between sections across two views is hard ([SOS](https://www.soundonsound.com/techniques/ableton-live-session-arrangement-views?amp)).

### 2.10 Ableton Push 3 (standalone)

**Sources:** [Push manual](https://www.ableton.com/en/push/manual/) and [Push release notes](https://www.ableton.com/en/release-notes/push-12/).

**Model:** Live's Session model on an 8×8 RGB grid.
- **Session Pad Mode:** columns are tracks and pads are clips, with scene buttons on the right. Pad colour shows a
  clip, and a flashing green pad is queued. Pressing an empty pad stops that track.
- **Session Screen Mode:** the jog wheel scrolls through scenes, and pressing it launches.
- **Session Overview:** hold Layout to see the grid zoomed out, where each pad stands for an 8×8 block.
- **Capture into a new scene:** Duplicate or New makes a scene from the clips playing now.
- **Firmware history:**
  - Push 2.1 lets scenes be moved with the jog wheel "to create a song structure".
  - 2.2 (June 2025) adds follow actions, scene rename, colour and tempo.
  - 2.3 (November 2025) adds scene length.
- **Concepts:** Live's, plus Session Pad Mode, Session Screen Mode, Session Overview, the scene vs clip workflow,
  and standalone vs control mode (~21).

**Arrangement:** standalone Push 3 has **no timeline**. Arrangement Record works only in Control mode, with a
computer attached ([Tape Op](https://tapeop.com/reviews/gear/157/push-3)).
- Users: "super disappointed" ([forum](https://forum.ableton.com/viewtopic.php?p=1817340)); "I can't believe there is no way to arrange a song in SA mode" ([forum](https://forum.ableton.com/viewtopic.php?p=1820739)).
- Praise: "the full power of Live's Session view on the couch" ([Tape Op](https://tapeop.com/reviews/gear/157/push-3)).

**Hardware demands:** a pad grid with one column per track and colour for clip state, a separate column of scene
buttons, a display for names, and a zoomed-out overview for navigation. Even with all that, the timeline was left
out.

### 2.11 Synthstrom Deluge (official and community firmware)

**Sources**
- [Manual v3.0](https://docs.google.com/document/d/1FAeJ5f1sl3kKJgvbKmGRe3PIMjkaYrh3eAXF05PAV6k/mobilebasic).
- DelugeDocs: [Song row view](https://seangoodvibes.github.io/DelugeDocs/documentation/ui/views/session/session-row-view), [Arranger view](https://seangoodvibes.github.io/DelugeDocs/documentation/ui/views/arranger-view).
- Community firmware: [changelog](https://mgabor3141.github.io/DelugeFirmware/changelogs/changelog), [features](https://github.com/SynthstromAudible/DelugeFirmware/blob/release/1.2/docs/community_features.md).

**Model**
- **Song view, row layout**
  - One clip per pad row. The sidebar has a LAUNCH pad (green = playing, red = stopped) and a SECTION pad.
  - Clips that share an instrument can't play together.
- **Sections** group clips across rows. Each section has a repeat mode:
  - **INFI:** forever;
  - **N:** N times, then on to the next section;
  - **SHAR:** doesn't stop other sections.
- **Arranger**
  - One lane per instrument. Pads are **linked clip instances**: editing the source clip changes every instance.
  - **White** instances are arranger-only copies.
- **Grid layout** (community firmware)
  - Columns are tracks and the sidebar lists sections. It shows 128 clips without scrolling, but only the first
    clip of each section is visible.
  - **Green mode** arms, launches, mutes and records. **Blue mode** opens, creates, deletes, copies and sets repeat
    counts.
- Community firmware 1.2 adds clip modes Infinite, Fill and Once, a launch countdown in bars, and arranger
  auto-scroll.

**Concepts (~13):** clip, track/instrument, Song view (row or grid), section, section repeat, arming, immediate
launch, clip mode, Arranger, clip instance, white instance, record-to-arranger, cross-screen scrolling.

**Gestures**
- **(a) Make a song**
  - In Song view, press SONG again to enter the Arranger.
  - Press a pad on a lane to place an instance. Hold the pad and turn SELECT to change its clip.
- **(b) Repeat**
  - Arranger: hold the instance's first pad, then press a later pad. The longer span loops the clip.
  - Song view: hold SECTION and turn SELECT to set a repeat count.
- **(c) Insert, delete, reorder**
  - SHIFT + turn SCROLL◄► inserts or deletes time.
  - Instances can only be moved rightwards. Undo is available.
- **(d) Where you are, and jumping**
  - A white column on the grid is the playhead. CROSS-SCREEN toggles auto-scroll.
  - Hold SCROLL◄► + PLAY plays from the scroll position.
  - No bookmarks ([forum](https://forums.synthstrom.com/discussion/comment/16919)).
- **(e) Live**
  - LAUNCH arms a clip, which starts "in time with the longest currently playing clip". The display counts down,
    and SELECT changes the count.
  - SHIFT + LAUNCH launches immediately. Pressing a SECTION pad launches the whole section.
- **(f) Capture a performance**
  - **RECORD + SONG** in Song view turns launches into arranger instances from the scroll position onwards.
    Anything to the right is overwritten, and Undo works.
  - Shown in a 2018 tutorial ([matrixsynth](https://www.matrixsynth.com/2018/12/record-to-arranger-21-synthstrom-deluge.html?m=1)).

**Praise**
- Record-to-arranger shows "how easy it is now to compose tracks by performing them" ([matrixsynth](https://www.matrixsynth.com/2018/12/record-to-arranger-21-synthstrom-deluge.html?m=1)).
- Grid view: "Loving this upgrade!" ([forum](https://forums.synthstrom.com/discussion/comment/23837)).
- The Arranger "ought to be the Deluge's golden goose" ([Sean Luke](https://people.cs.gmu.edu/~sean/projects/synth/arranger.html)).

**Complaints**
- No loop region in the Arranger: "punished to hit the stop and start buttons" ([forum](https://forums.synthstrom.com/discussion/comment/3123)).
- Colours mean sections rather than instruments; clips move only rightwards; zoom is limited ([Sean Luke](https://people.cs.gmu.edu/~sean/projects/synth/arranger.html)).
- Button combinations differ between views, and the 7-segment display is hard to read ([Sean Luke](https://people.cs.gmu.edu/~sean/projects/synth/deluge.html)).
- Lanes scrolled off-screen look "missing" ([forum](https://forums.synthstrom.com/discussion/comment/20401)).
- "Nomenclature and process a tad confusing" ([forum](https://forums.synthstrom.com/discussion/comment/12907)).

**Hardware demands**
- Everything is drawn on the 16×8 RGB grid plus two sidebar columns: rows are clips, colours are sections, a moving
  column is the playhead.
- The display is secondary. It is a 4-character 7-segment display on older units and a small OLED on newer ones,
  which "doesn't change what your Deluge can do" ([DelugeDocs](https://seangoodvibes.github.io/DelugeDocs/documentation/getting-started/device-overview/display)).

### 2.12 Novation Circuit Tracks / Circuit Rhythm

**Sources**
- [Circuit Rhythm User Guide v1.0](https://fael-downloads-prod.focusrite.com/customer/test/s3fs-public/downloads/Circuit%20Rhythm%20User%20Guide%20v1.0%20English%20-%20EN.pdf), and an [unofficial mirror](https://entorwellian.neocities.org/novation/Novation/Circuit%20Rhythm/Patterns.html) for Tracks.
- Firmware notes: [Tracks 1.2](https://novationmusic.com/en/news/circuit-tracks-12-firmware-update), [Rhythm 2.0](https://novationmusic.com/en/news/circuit-rhythm-firmware-20).

**Model**
- 8 patterns per track, each 16 or 32 steps, with start and end points, play order and a sync rate.
- **Pattern chains** are set per track and must be consecutive pattern numbers. Each track loops its own chain, so
  tracks run polymetrically.
- **16 scenes**, each storing every track's chain. Mutes were added to scenes later (Tracks 1.2, Rhythm 2.0).
- **Scene chains** must be a contiguous range too. They play in order and repeat.

**Concepts (9):** pattern, pattern length and end point, sync rate, pattern chain, scene, scene chain, queued vs
immediate switching, mutes in scenes, project.

**Gestures**
- **(a) Make a song**
  - Hold the lowest pattern pad and press the highest to chain them.
  - Shift + scene pad stores the scene.
  - Hold the first scene pad and press the last to chain scenes.
- **(b) Repeat**
  - No count: "Each Scene will play the Pattern Chain assigned to it once and then switch to the next."
  - Duplicate the scene into the next slot, or lengthen the chains.
  - User trick: empty patterns of a chosen length set how long a scene lasts ([Elektronauts](https://www.elektronauts.com/t/novation-circuit-rhythm-and-circuit-tracks/145048?page=63)).
- **(c) Insert, delete, reorder:** fixed slots 1–16 with no insert. Clear resets a scene. To reorder, duplicate
  scenes into other slots.
- **(d) Where you are:** a pulsing pad shows what is playing. There is no bar counter.
- **(e) Live**
  - A queued pattern or scene flashes and starts at the end of the pattern playing on track 1.
  - Shift + pad switches immediately, keeping the step position.
  - Mute pads sit on row 1 of the Mixer view.
- **(f) Capture a performance:** not possible.

**Praise**
- The Mixer page is "the ideal place to coordinate a live performance" ([SOS](https://www.soundonsound.com/reviews/novation-circuit-tracks?amp)).
- "16 scenes is more than enough imo" ([Elektronauts](https://www.elektronauts.com/t/novation-circuit-rhythm-and-circuit-tracks/145048?page=63)).
- Mutes in scenes let you "arrange without filling your project with empty patterns" ([Novation](https://novationmusic.com/en/news/circuit-tracks-12-firmware-update)).

**Complaints**
- No "pattern off" state; no undo; hard to know where you are in a loop ([SOS](https://www.soundonsound.com/reviews/novation-circuit-tracks?amp)).
- It needs "forward planning in your head" ([Digital DJ Tips](https://www.digitaldjtips.com/reviews/novation-circuit-tracks-standalone-groovebox/)).
- Users want a scene repeat count and chained projects to get past 16 scenes ([Elektronauts](https://www.elektronauts.com/t/novation-circuit-rhythm-and-circuit-tracks/145048?page=63)).
- Multi-song live sets are "sortof hacky" ([Elektronauts](https://www.elektronauts.com/t/novation-circuit-rhythm-and-circuit-tracks/145048?page=102)).

**Hardware demands**
- **No screen at all.** Pad colour, brightness, pulsing and flashing carry every piece of state. Lengths and
  positions are never shown as numbers.
- SOS: the missing display is "mostly a blessing", but settings become "a memory test".

### 2.13 Roland MC-707 / MC-101

**Sources:** [MC-707 update addendum](https://static.roland.com/assets/media/pdf/MC-707_update_eng09_W.pdf); version histories for the [MC-707](https://tr.roland.com/support/by_product/mc-707/updates_drivers/506199) and [MC-101](https://www.roland.com/us/support/by_product/mc-101/updates_drivers/c6fc66b8-d5d0-4b3b-a6d0-db156217129f/). The main manuals sit behind a licence page.

**Model**
- The MC-707 has 8 tracks × 16 clips; the MC-101 has 4 tracks.
- **Scenes** store a combination of clips, up to 128 since Ver.1.50.
- **Clip chain** (Ver.1.30) is set per clip and works as a per-track follow action:
  - NEXT CLIP: STAY, STOP or CLIP 1–16;
  - LENGTH: OFF (= the clip's end) or 1–512 steps.
- **Scene chain** (Ver.1.71) plays scenes in order from 1-1. Each scene has CHAIN on/off and LENGTH OFF–127 master
  clocks.
- Whether scenes store mutes is *unverified*.

**Concepts (~10):** track type, clip, clip view (MULTI or SINGLE), scene, scene bank and call type, scene chain,
clip chain, master clock and quantise, mute pad mode.

**Gestures**
- **(a) Make a song:** save scenes (PAD MODE [MUTE], bank, long-press a SCENE button), then hold SHIFT + a step
  button to open SCENE CHAIN.
- **(b) Repeat:** a longer scene LENGTH, clip chain STAY, or copies of a scene in the following slots.
- **(c) Insert, delete, reorder:** delete with CLEAR + scene. Insert and reorder are *not documented*.
- **(d) Where you are:** a blinking scene number marks the next scene (Ver.1.80). FUNC + START/STOP recalls the
  first scene.
- **(e) Live:** pads launch clips (MULTI shows 2 clips × 8 tracks); scene buttons recall scenes.
- **(f) Capture a performance:** not documented.

**Users**
- Pre-chain review praised the "neat" Ableton-like clip grid but said there was "no way to automatically string
  clips together into a full song" ([MusicRadar](https://www.musicradar.com/reviews/roland-mc-707)). The chains were
  added later.
- "Lots of menu-diving" (same review).

### 2.14 Yamaha SEQTRAK (short)

**Sources:** [user guide §5](https://manual.yamaha.com/mi/de/seqtrak/en/SEQTRAK_user_guide_En_D0_005.html) and [§13](https://manual.yamaha.com/mi/de/seqtrak/en/SEQTRAK_user_guide_En_D0_013.html).

- **Model**
  - 11 tracks with 3–6 patterns each.
  - Pattern switching is instant or "reserved", in which case it waits for Launch Quantize (16 steps by default).
  - A song is one per project, with up to 16 scenes. A scene holds the pattern combination plus mutes and solos.
- **What it adds**
  - A per-scene **length**: AUTO (the longest pattern) or N measures.
  - **Double-tap** a scene key to loop that scene inside Song mode.
  - Pressing an empty key **adds a copy** of the selected scene.
  - DELETE + scene key removes a scene and **closes the gap**.
- **Display:** no screen. An LED meter shows measures, and the keys show steps.
- **Gaps:** capture and user opinion are *unverified*.

### 2.15 Polyend Tracker / Tracker+

**Sources**
- [Tracker+ manual 1.2](https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2024/05/29122414/Polyend-TrackerPlus-Manual-1v2v0a.pdf): ch. 9 Song Mode, ch. 12 Performance Mode.
- [Tracker manual 1.9](https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2023/11/08112616/Polyend-Tracker-Manual-1v9v0e.pdf).

**Model**
- One song per project, with up to 255 **slots**. Each slot names one pattern. A pattern has up to 128 steps and
  covers all 8 tracks (Tracker) or 16 tracks (Tracker+).
- The song page draws each track of a slot as a thin "clip":
  - dark: empty;
  - dimmed: muted;
  - white: audible.
- Clips are a **view of the pattern**. Copying a clip edits the pattern itself, and so every slot that uses it.
- Mutes are not stored in the song.

**Concepts (7):** pattern, song, slot, track clip, view vs edit mode (green/red), Play Song / Loop Pattern /
Continue Song, and Perform remix (queued vs immediate).

**Gestures**
- **(a) Make a song:** [Song], then [Rec] for edit mode.
  - Move between slots with the jog wheel or Up/Down.
  - [Add Slot] inserts a copy of the current slot below it.
  - Change a slot's pattern with ◀/▶ or Shift + jog.
- **(b) Repeat:** add slots with the same pattern. There is **no repeat count**; a moderator declined one as
  "typical of old-school trackers" ([Backstage](https://backstage.polyend.com/t/third-pattern-repeat-row-in-song-mode/6257)).
  Shift + Play loops the current slot.
- **(c) Insert, delete, reorder**
  - [Add Slot]; Shift + [Add Empty Slot]; [Delete Slot] closes the gap. Undo does not restore deleted slots.
  - There is no move.
- **(d) Where you are, and jumping**
  - In view mode the list scrolls with playback. The header shows time and pattern.step, with a progress bar.
  - [Play] plays from the current slot. [Continue Song] goes back from looping one pattern to song playback.
  - Holding [Song] peeks at the song from other pages.
- **(e) Live, in Perform mode**
  - [Track x] + ◀/▶ queues a new pattern **for that track** at the end of its current pattern. [Track x] +
    ▲/▼/jog switches immediately.
  - Several track buttons can be held at once. Shift + [Track] mutes.
- **(f) Capture a performance:** not possible. "Changes made in performance mode are disabled upon exit."

**Praise**
- Very easy to sequence patterns in Song mode; Perform is fun on the pads ([AudioCookbook](https://audiocookbook.org/polyend-tracker-mini-vs-dirtywave-m8/)).
- The performance page for live remixing ([SOS](https://www.soundonsound.com/reviews/polyend-tracker-plus)).
- "Full songs can still be made with the current song mode" ([Elektronauts](https://www.elektronauts.com/t/polyend-tracker/122004?page=449)).

**Complaints**
- No repeat column; deleting slots is "a bit risky" ([Backstage](https://backstage.polyend.com/t/polyend-tracker-mini-improved-song-mode-workflow/5718)).
- Can't loop a *range* of slots, called the "main missing function". Patterns stop at 128 steps; the queue is
  forgotten when you change screens; editing drops the loop ([Backstage](https://backstage.polyend.com/t/looping-multiple-patterns-in-song-mode/4481), 2023–2026).
- Mixing per-track patterns means "tedious" copy and paste ([Backstage](https://backstage.polyend.com/t/single-track-patterns-updated/23626)).
- No mute states or jump/loop commands in the song ([Elektronauts](https://www.elektronauts.com/t/polyend-tracker/122004?page=449)).

**Hardware notes:** even with a 7″ 800×480 screen, the song page is a plain list: one row per slot, a decimal
pattern number, and the track lanes beside it.

### 2.16 Polyend Play / Play+

**Sources:** [Play online manual](https://polyend.com/manuals/play/) and [Play+ manual 1.3](https://polyend-website.fra1.digitaloceanspaces.com/wp-content/uploads/2023/11/14185311/Polyend-Play-Manual-1v3.0.pdf) §7.3–7.6.

**Model**
- Up to 128 patterns, each a pad on the **8×16 grid**, read left to right and top to bottom.
- A **chain is a run of adjacent pads**. Playback "plays until an empty pad is reached and then loops", so several
  chains can sit on the grid separated by blank pads.
- Each track also has up to 16 Variations that can be launched by hand but "not chain[ed]".
- There is no song object.

**Concepts (6):** pattern slot, chain by adjacency, loop vs sequential playback, cued vs immediate launch,
variation, perform.

**Gestures**
- **(a) Make a song:** copy patterns into consecutive pads (hold the source pad, press the destination) and leave a
  blank pad after the last one. Shift + Play plays the chain.
- **(b) Repeat:** copy the pattern into the next pad. The copy is independent, so later edits must be repeated.
- **(c) Insert, delete, reorder:** delete with pads + Shift + Fill. No insert or move.
- **(d) Where you are:** the loaded pad lights orange; a cued pad flashes.
- **(e) Live:** [Pad] cues a pattern or chain; Shift + [Pad] switches immediately. Variations launch per track.
- **(f) Capture a performance:** not possible. Chains and stems can be exported as audio.

**Complaints**
- Users want "pattern 1 (x4), then pattern 2 (x2)…", plus insert, delete and move, and an on-screen view of the
  play order ([Backstage wishlist](https://backstage.polyend.com/t/allow-patterns-to-play-in-certain-orders-and-certain-times-song-mode/116)).
- Chance conditions such as "play 1, skip 3" never fire in a chain, because every copy restarts at step 1
  ([Backstage](https://backstage.polyend.com/t/is-the-pattern-chain-playback-behaviour-incorrect/965)).

### 2.17 Dirtywave M8

**Sources:** [Operation manual v6.5.2](https://cdn.shopify.com/s/files/1/0455/0485/6229/files/m8_operation_manual_v20260421.pdf) (Song View, Live Mode, Chain View, Key Shortcuts); firmware 6.6.4A ([changelog](https://raw.githubusercontent.com/Dirtywave/M8Firmware/main/changelog.txt)).

**Model**
- Song → chain → phrase.
- The song view is **8 track columns × up to 256 rows**. Each cell holds a two-digit hex **chain** number, or
  "--".
- A chain is up to 16 rows, each a phrase number plus a transpose (TSP). A phrase is 16 steps.
- **Every track has its own play position.** A track walks down its column until it reaches "--", then loops back.
  - Chains of different lengths therefore drift apart.
  - The manual recommends equal-length chains, and an empty "spacer" chain (00 or FE) for tracks that should stay
    silent.
- Rows below the song can hold isolated "islands" for experiments.
- Chains with no notes are greyed out.

**Concepts (11):** song, track, chain, phrase, chain transpose, empty row / island, spacer chain, clone vs deep
clone, Live mode and cueing, bookmark, hex numbers.

**Gestures**
- **(a) Make a song**
  - EDIT on "--" inserts the last-used chain. Double-tapping EDIT creates a new chain. EDIT + a direction changes
    the number.
  - SHIFT + a direction moves between views.
- **(b) Repeat:** enter the same chain number on the next row, or repeat a phrase inside the chain. HOP and SNG
  commands give jumps.
- **(c) Insert, delete, reorder**
  - Select with SHIFT + OPTION. Then OPTION copies, SHIFT + EDIT pastes, and EDIT + OPTION cuts.
  - EDIT + UP/DOWN moves a selected block.
  - Clone: SHIFT + OPTION, then EDIT. Deep clone: double-tap EDIT.
  - Firmware 6.6 selects whole rows.
  - Pitfall: pasting pushes lower chains down and can push them past row FF and off the song ([tips](https://github.com/pauley-unsaturated/DirtyWave-M8-Tips)).
- **(d) Where you are, and jumping**
  - Each column has its own play-head arrow.
  - PLAY starts from the cursor; SHIFT + PLAY plays all tracks from the song cursor.
  - OPTION + UP/DOWN jumps 16 rows. OPTION three times sets a bookmark.
- **(e) Live**
  - SHIFT + LEFT toggles **Live mode**. PLAY then cues the chain under the cursor **for that track**. It waits for
    the current chain to end, set by LIVE QUANTIZE.
  - Double-tapping PLAY switches at the end of the phrase.
  - LEFT + PLAY cues a whole row. SHIFT + PLAY stops a track.
  - OPTION + SHIFT mutes and OPTION + PLAY solos.
- **(f) Capture a performance:** not documented. Rendering captures audio only.

**Praise**
- "Incredibly fast to work with" once it clicks ([SOS](https://www.soundonsound.com/reviews/dirtywave-m8-model02)).
- Live mode with a Launchpad is "joyful and intuitive" ([AudioCookbook](https://audiocookbook.org/polyend-tracker-mini-vs-dirtywave-m8/)).
- "The numbers aren't as important as where they are"; selecting rows and moving them makes builds and bridges easy
  ([Elektronauts](https://www.elektronauts.com/t/m8-tracker-part-2/243500?page=47)).
- Chain numbers are best thought of as labels ([The M8 Companion](https://cs.uwaterloo.ca/~plragde/flaneries/TM8C/Prelude.html)).

**Complaints**
- "I haven't really found that M8 helps me with broader structure" ([Elektronauts](https://www.elektronauts.com/t/m8-tracker-part-2/243500?page=47)).
- The phrase, chain and song relationship "needs time to sink in", and hex "threw me off" ([Sunwarper](https://www.sunwarper.com/post/the-dirtywave-m8-looks-intimidating-is-it-actually-hard-to-learn)).
- Hex codes make the song hard to read, and the display is "très petit" ([Audiofanzine](https://fr.audiofanzine.com/sequenceur-sampleur/dirtywave/m8/avis/)).
- Tracks drift when chain lengths differ (manual).

**Screen:** 8 columns × 16 visible rows (00–0F), with tempo, a per-track note monitor and a mini-map of views on the
right. Live mode is a separate screen to the left of Song view. The whole thing runs on a D-pad plus 4 keys (SHIFT,
PLAY, OPTION, EDIT).

### 2.18 LSDJ (Little Sound DJ, Game Boy)

**Source:** [manual v9.2.6](https://www.littlesounddj.com/lsd/latest/documentation/LSDj_9_2_6.pdf) §2.3–2.4, §3.

**Model**
- The same song → chain → phrase tree as the M8, and its origin.
- The song has **4 columns** (PU1, PU2, WAV, NOI) of chains. A chain lists phrases, each with an optional transpose.
- Chains and phrases are shared between channels.
- An empty song step ends a channel's loop.

**Concepts (10):** song, chain, phrase, transpose, Live mode, queue, chain loop / empty step, deep vs slim clone,
bookmark, hex.

**Gestures**
- **(a) Make a song:** A on an empty step inserts a chain; A twice makes a new one. SELECT + a direction changes
  screens.
- **(b) Repeat:** put the same chain on the next row.
- **(c) Insert, delete, reorder**
  - B + A cuts and SELECT + A pastes.
  - SELECT + B marks a block, row or column.
  - SELECT + (B, A) clones; deep or slim clone is a project setting.
- **(d) Where you are, and jumping:** bookmarks (B, B, B; then B + UP/DOWN). The side border shows channel status
  and a screen map.
- **(e) Live**
  - SELECT + LEFT toggles song and live mode. START queues the chain under the cursor for its channel;
    LEFT + START queues the whole row.
  - Changes wait for the current chain to end; pressing START twice switches at the end of the phrase.
  - B + SELECT mutes and B + START solos. SELECT + A loads the next song for a set.
- **(f) Capture a performance:** not possible.

**Praise**
- Per-channel queueing "independently of the others" ([chipmusic](https://chipmusic.org/forums/post/7586)).
- Short chains mean you don't commit "to 16 bars" when switching ([chipmusic](https://chipmusic.org/forums/post/206179/)).
- Its layout "inspired many other trackers" ([Battle of the Bits](https://battleofthebits.com/lyceum/View/lsdj%20(format))).

**Complaints**
- The manual itself admits the concepts "may seem a bit overwhelming".
- Empty steps and chains confuse beginners ([chipmusic](https://chipmusic.org/forums/post/206179/)).
- Smooth live transitions are hard ([chipmusic](https://chipmusic.org/forums/post/7586)).
- Users keep relearning how they set up a song for live play, so they adopt numbering conventions (10 = leads,
  20 = bass…) ([chipmusic](https://chipmusic.org/forums/post/247000/)).

**Screen:** 160×144, with **4 columns × 16 rows** of hex chain numbers. Everything is driven by a D-pad, A, B, START
and SELECT. This is the smallest screen and button set in this survey that still has a full song editor.

### 2.19 picoTracker and nanoloop (short)

**picoTracker** ([README](https://github.com/democloid/picoTracker), [manual: songs](https://picotracker-manual.web.app/songs.html), [key combos](https://picotracker-manual.web.app/keypadcombos.html))
- An M8-style song of 8 chain columns on a 320×240 LCD.
- NAV + UP/DOWN jumps to the next filled row after a blank one, which is "great for live mode entire row queuing".
- The manual contradicts itself on the gesture that toggles song and live mode.

**nanoloop** ([one 1.8](https://www.nanoloop.com/one/18/nanoloop18.html), [two 2.8](https://www.nanoloop.com/two/nanoloop28.html), [specs](https://www.nanoloop.com/two/specs.html))
- Song steps refer to stored 16-step patterns.
  - On nanoloop one, channel 1's length and tempo decide when the song moves on.
  - On nanoloop two, the song has 15 pages and up to 240 patterns.
- B + ◀/▶ copies the current value to the next step, which is how a repeat is entered.
- START plays from the cursor.

### 2.20 Akai MPC (standalone OS 3.x)

**Source:** [MPC Standalone OS User Guide v3.10](https://cdn.inmusicbrands.com/Software/M310PCFIN26OCT/MPC%20Standalone%20OS%20-%20User%20Guide%20-%20v3.10.pdf): Song Mode (pp. 326–328), Next Sequence Mode (pp. 316–317), Arrange Mode (pp. 151–156), Track Mute (pp. 256–257), MPC Clip Launching (pp. 485–490).

**Model**
- A project holds sequences. A sequence is a full multitrack loop with its own length and tempo.
- **Song mode**
  - Up to 32 songs, each up to 999 steps.
  - A step holds a sequence, a repeat count (1–999, or **Hold** = loop until stopped), a tempo, and a bar count
    that is worked out for you.
- **Mutes:** a "Track Mute State Per Sequence" option.
- **Arrange mode** is a DAW-style timeline inside one sequence:
  - a loop brace and six locators;
  - cut, copy, paste and duplicate;
  - insert and delete bars.
- **Paid Pro Pack** (3.6+) adds:
  - a clip matrix (tracks × scene rows) with row follow actions;
  - launch quantise;
  - copying between clips and the arrangement.

**Concepts:** 10 (project, track, sequence, song, step, repeats, Next Sequence with Next Bar / Sudden / Hold,
per-sequence mutes, Arrange timeline, convert song to sequence), or 14 with the Pro Pack.

**Gestures**
- **(a) Make a song**
  - You **must stop playback** first, because Song mode can't be entered while playing. Then Menu → Song Mode.
  - Tap a step, tap Insert, then turn the data dial to pick the sequence.
  - **Fast path:** press Rec or Overdub, then press pads. "Each press adds a step", and "press or tap a pad multiple
    times to add to the number of times it plays". Nothing plays while you enter steps this way (p. 327).
- **(b) Repeat:** the Repeats field (1–999 or Hold).
- **(c) Insert, delete, reorder:** Insert, Delete and Clear soft buttons. There is no move; change a step's
  sequence instead.
- **(d) Where you are, and jumping**
  - A time counter, and the list follows playback.
  - Next switches at the next bar; Sudden switches at once.
  - How to jump to an arbitrary step while playing is *unverified*.
- **(e) Live**
  - **Next Sequence mode:** each pad is a sequence. A press queues it; otherwise the current one repeats.
  - Next Bar, Sudden and Hold soft buttons set the timing.
  - Track Mute mode quantises mutes from 1/16 to 2 bars.
- **(f) Capture a performance**
  - Next Sequence has "Copy to Song" (when stopped). It copies the "sequence playlist", which the guide calls a
    "list-style overview of all used sequences". So it is not clearly a record of what you played (pp. 316–317).
  - In Arrange mode you can record live, and mutes can be written as automation.
  - Convert > Seq flattens a song into one sequence.

**Praise**
- The dedicated Next Seq button makes performing "more fluid" ([SOS](https://www.soundonsound.com/reviews/akai-mpc-live-ii)).
- The Arranger is liked, and recording lands "straight onto the timeline" ([Elektronauts p.13](https://www.elektronauts.com/t/mpc-thread-mpc-live-mpc-x-mpc-one-part-3/219118?page=13), [p.26](https://www.elektronauts.com/t/mpc-thread-mpc-live-mpc-x-mpc-one-part-3/219118?page=26)).
- Mutes per sequence ([#9745](https://www.elektronauts.com/t/the-all-things-mpc-thread-part-4/240914/9745)).

**Complaints**
- No "fluid scene system" ([SOS](https://www.soundonsound.com/reviews/akai-mpc-live-ii)).
- Mutes per sequence were missing in 3.0 ([p.14](https://www.elektronauts.com/t/mpc-thread-mpc-live-mpc-x-mpc-one-part-3/219118?page=14)).
- "I really don't see the point of the arrangement tab" ([p.13](https://www.elektronauts.com/t/mpc-thread-mpc-live-mpc-x-mpc-one-part-3/219118?page=13)).
- Editing the arrangement on the touchscreen "always feels clunky" ([p.25](https://www.elektronauts.com/t/mpc-thread-mpc-live-mpc-x-mpc-one-part-3/219118?page=25)).
- Clicks when switching sequences ([#9745](https://www.elektronauts.com/t/the-all-things-mpc-thread-part-4/240914/9745)).

**Hardware notes**
- The Song screen is a list (step, sequence, repeats, BPM, bars) with a pad map beside it.
- Every edit is "tap a field, then turn the data dial". The fastest entry path relies on 16 pads.

### 2.21 Squarp Hapax

**Sources:** [Pattern mode](https://squarp.net/hapax/manual/modepattern/), [Shortcuts](https://squarp.net/hapax/manual/shortcuts/), [Firmware changelog](https://squarp.net/hapax/firmware/) (hapaxOS 3.22).

**Model**
- 16 tracks with 16 patterns each, from a 1/16 note up to 32 bars long.
- Each pattern has a run mode, a trig mode and **follow actions** (NEXT, PREVIOUS, ANY, OTHER, FIRST, LAST, STOP,
  RSTR).
- A **section** "recalls all pattern states for the 16 tracks" and keeps the mute state. Sections are named.
- A **song** is an ordered list of entries, each a section plus a duration.

**Concepts (10):** project, track, pattern, row, section, song, mode, sync, trig mode, follow action.

**Gestures**
- **(a) Make a song**
  - Set up the 128-pad grid, then turn the main encoder to SAVE SECTION and give it a name.
  - Pattern toggles to the song tab. Scroll, press the encoder, and pick a section and a duration.
  - The Mode encoder chooses PLAY SONG or LOOP SONG.
- **(b) Repeat:** a longer duration (SET TIME), or the section again.
- **(c) Insert, delete, reorder:** press the main encoder on an entry for LAUNCH, SET TIME, **MOVE** and DELETE.
  Sections have LAUNCH, OVERRIDE, RENAME, MOVE and DELETE.
- **(d) Where you are, and jumping**
  - Per-track progress bars and the sync progress on the left screen; position numbers on song entries.
  - LAUNCH "resets the song cursor to this section".
- **(e) Live**
  - A pad launches a pattern for its own track; a row button launches a row.
  - SYNC sets the timing: end of the pattern, or end of a given track's pattern.
  - In song mode, manual launches are overridden by the next scheduled section. Switching the Mode encoder to
    PERFORM pauses the song so you can improvise.
- **(f) Capture a performance:** no timeline capture. OVERRIDE saves the current arrangement of patterns as the
  section, which captures a state rather than a performance.

**Praise**
- Sections are "like Ableton Rows" but needn't sit on a row ([Elektronauts](https://www.elektronauts.com/t/squarp-instruments-hapax-vs-oxi-one/173271?page=4)).
- Record pattern after pattern, then rearrange: "very fluid" ([p.43](https://www.elektronauts.com/t/squarp-instruments-hapax-polychronic-performance-sequencer/168655?page=43)).

**Complaints**
- "'Song' mode is a misnomer". Users keep blank patterns to mute tracks, and probabilities reset at every section
  change ([Elektronauts](https://www.elektronauts.com/t/squarp-instruments-hapax-vs-oxi-one/173271?page=4)).
- Section changes didn't send program changes ([p.43](https://www.elektronauts.com/t/squarp-instruments-hapax-polychronic-performance-sequencer/168655?page=43)).
- Song mode hang bugs, since fixed ([changelog](https://squarp.net/hapax/firmware/)).

**Hardware notes:** editing the song uses **one encoder**: turn to scroll, press for a menu, hold and turn for fine
duration. Building a section relies on the pad grid.

### 2.22 1010music Blackbox

**Sources:** [User Manual 3.0](https://1010music.com/wp-content/uploads/2023/05/Blackbox-User-Manual-3.0-2023-05-04a.pdf) (Work With Songs pp. 77–81; Upgrading Presets p. 93) and [Manual 2.0](https://1010music.com/wp-content/uploads/2021/11/blackbox-user-manual-2.0.pdf) (Song Sections pp. 74–76).

**Model**
- 16 pads and 16 sequence cells. Each cell has patterns A–D and its own launch quantise.
- A song has up to 32 **scenes**. Each scene has:
  - a name;
  - a pad grid of one-shot events fired at the start of the scene;
  - a sequence grid saying which cells and patterns play;
  - "M × N": the longest sequence in 16-step units × the play count.
- **Keep** lets a cell run on across scene changes.
- The Loop button cycles off, Loop1 (loop the current scene) and LoopA (loop the whole song).

**History**
- In 2.x, "song sections" *recorded sequence on/off events over time*. Hold REC + PLAY and toggle sequences.
- 3.0 replaced this with scenes that act only at their start, and **removed** the recording (p. 93).

**Concepts (13):** preset, pad, sequence cell, pattern A–D, quantise size, song mode, scene, pad grid, sequence
grid, play count, Keep, loop type, Grab.

**Gestures**
- **(a) Make a song:** SONG, then Edit > Add. Touch cells in the sequence grid, and use A–D to pick patterns.
- **(b) Repeat:** play count, or Loop1.
- **(c) Insert, delete, reorder:** Cut, Copy, Paste, Add, Delete, Rename and Grab. "Scenes cannot be directly
  reordered": add a blank, cut, then paste.
- **(d) Where you are, and jumping**
  - bar:beat, the scene name and a progress bar; the current scene is pink.
  - Touching a scene queues it for the next bar. MIDI notes 2–33 trigger scenes 1–32.
- **(e) Live:** toggle sequence cells while the song plays. Cells that aren't in the scene play only if marked
  Keep.
- **(f) Capture a performance:** **Grab** adds what is playing now to the scene and removes what is stopped. This
  captures a state, not a timeline.

**Praise**
- You can launch and stop sequences while a song plays ([SOS](https://www.soundonsound.com/reviews/1010music-blackbox)).
- "Sequences are the 'pads' of song mode" ([p.112](https://www.elektronauts.com/t/1010music-blackbox/86718?page=112)).
- Song mode was "punched up" in 3.0 ([p.196](https://www.elektronauts.com/t/1010music-blackbox/86718?page=196)).

**Complaints**
- No reordering (manual).
- Sequence editing is "a pain in the neck" ([p.112](https://www.elektronauts.com/t/1010music-blackbox/86718?page=112)).
- Some users export stems and arrange in a DAW ([p.196](https://www.elektronauts.com/t/1010music-blackbox/86718?page=196)).

**Hardware notes**
- No physical pads: the pads, grids and scene list are all on the 3.5″ touchscreen, with 4 knobs.
- A scene line is compact: name, two mini-grids, and "M × N".

### 2.23 Sonicware Liven series, and the Lofi-12 XT

**Liven sources:** [Lofi-12 v2.1](https://www.sonicware.co.jp/DL/LIVEN_Lofi-12/DOC/Lofi-12_v2_1_manual_en.pdf) pp. 14–17, [XFM r2](https://klangfarbe.com/files//xfm_manual_en_r2.pdf), [Bass&Beats r1](https://www.sonicware.co.jp/DL/LIVEN_BB/DOC/bassandbeats_manual_en_r1.pdf), [Ambient Ø v1.5](https://www.sonicware.co.jp/DL/LIVEN_Ambient/DOC/Ambient0_manual_en_r3.pdf).

**Liven model**
- A pattern holds 4 tracks and 1–4 bars. There is **no song object**, only a temporary chain.
- **Chain:** press PTN twice, then press step buttons in play order, then PLAY.
- **Chain loop** (CN.LP): OFF repeats the last pattern; LOOP repeats the whole chain.
- Pressing a selected step again removes it. This suggests a pattern can't appear twice, so there are no repeats
  (inferred).
- **Live:** PTN + step queues a pattern for when the current one ends. FUNC + TRACK mutes.
- **Capture a performance:** not possible.
- **Exception:** Ambient Ø's "relaxation" mode adds a repeat count (2–10) and a fade-out.
- **Concepts:** 5.

**Liven users**
- SOS calls the XFM sequencer "a riot", but "you never seem to know which mode you're in" ([SOS](https://www.soundonsound.com/reviews/sonicware-liven-xfm)).
- The Liven UI is "a tad impenetrable" ([Gearnews](https://www.gearnews.com/sonicware-lofi-12-xt-groovebox-sampler-xtra-crunch/)).

**Lofi-12 XT**
- **Source:** [manual v1.5](https://www.sonicware.co.jp/DL/Lofi-12XT/DOC/Lofi-12XT_v1_5_manual_en.pdf), pp. 125–129. Checked against the manual text.
- **Why it matters here:** its hardware is close to the FM-1's: a 1.5″ OLED, **4 knobs A–D**, a D-pad, and no song
  view bigger than a list.
- **Model**
  - 16 songs per project, each up to 99 rows. A row names a pattern.
  - SONG EDIT maps the knobs to the row's fields:

    | Knob | Field |
    |---|---|
    | A | pattern (its name pops up) |
    | B | repetitions |
    | C | number of steps (func + C moves in 16-step increments) |
    | D | tempo |

  - On the end-mode row, knob A sets ONCE or LOOP.
- **Gestures**
  - The D-pad moves the cursor.
  - MENU offers INSERT (after the selected row), DELETE and ENABLE, which mutes a row without deleting it.
  - Pressing play on a row plays from that row.
  - While a song plays, OK + PTN loops the current pattern, and PTN returns to the song.
- **Concepts (6):** project, pattern, song, row, end mode, row enable.

### 2.24 Korg volca and electribe

**volca sample2** ([owner's manual](https://www.korg.com/us/support/download/manual/0/867/4622/))
- Hold MEMORY and press the first and last M buttons: that **range** of slots plays in order.
- Recording and some editing are disabled while a chain plays.
- **Active step** (FUNC + PLAY, then steps) skips steps.
- **Step jump** (FUNC + STEP MODE) jumps immediately while held. A setting decides whether playback returns or
  continues when you let go.
- SOS: the chain replaced the original's song mode, and the order "can only be changed in the Librarian"
  (paraphrased) ([SOS](https://www.soundonsound.com/reviews/korg-volca-sample-2)).

**volca drum** ([manual](https://www.korg.com/us/support/download/manual/0/809/4195/)) and **volca fm2** ([manual](https://www.korg.com/us/support/download/manual/0/892/4866/))
- Both use the same hold-plus-two-presses range chain.
- volca drum sets active steps per part, which gives polyrhythms.

**electribe 2** ([owner's manual](https://www.korg.com/us/support/download/manual/0/368/2007/), [parameter guide](https://www.korg.com/us/support/download/manual/0/368/3174/))
- Each pattern stores **CHAIN TO** (the next pattern) and **CHAIN REPEAT** (1–64). The song is a linked list
  spread across the patterns.
- **Pattern Set:** 64 pad slots for launching patterns live.
- **Event Recorder:** records pattern changes and knob moves to an SD file, but "cannot save data on a pattern".
- At launch, SOS said it "doesn't have a song mode" and is "all about performance"; chaining came later in system
  2.0 ([SOS](https://www.soundonsound.com/reviews/korg-electribe)).

### 2.25 Others in one line each

- **Roland SP-404MKII** ([Pattern Chain](https://static.roland.com/manuals/sp-404mk2_reference_v4/en-US/7925133978493323.html)): 16 chains per project of up to 16 patterns each.
  - Pads append patterns; VALUE moves an insert cursor; DEL deletes; REMAIN chooses repeat all, current or off.
  - COPY bounces the chain to a sample pad.
- **Arturia BeatStep Pro** ([manual 2.0](https://www.arturia.com/api/download/products/beatstep-pro/manual/beatstep-pro_Manual_2_0_EN.pdf) §6.1.3, §9.4): each sequencer has its own chain of up to 16 patterns.
  - Hold SHIFT + SEQUENCER and press steps to build one.
  - Picking a pattern by hand drops the chain. Chains persist only inside scenes.
- **Arturia KeyStep Pro** ([manual 2.5.2](https://www.arturia.com/api/download/products/keystep-pro/manual/keystep-pro_Manual_2_5_2_EN.pdf) §6.5): a chain per track, built with Chain + steps.
  - Repeat by entering a pattern twice; an empty "dummy" pattern gives silence. Scenes snapshot chains and mutes.
  - Users: "chain mode is definitely not a usable song mode" ([Arturia forum](https://forum.arturia.com/t/song-mode/7499)).
- **Korg NTS-1 mkII:** sequencer only, no chain or song ([manual](https://www.korg.com/us/support/download/manual/0/933/5214/)).
- **Roland TR-8S:** not covered.

---

## 3. Cross-cutting patterns

Each pattern below has:
- a name;
- the devices that use it;
- what it does well;
- how it fails, with the evidence from section 2;
- what it asks of the hardware.

Most devices combine several patterns. The patterns come in four groups:
- **A:** what a song is made of;
- **B:** how songs are entered and edited;
- **C:** how they are played and performed;
- **D:** how a performance is captured.

### A. What a song is made of

#### P1. Temporary chain ("hold and press")
- **Devices**
  - Elektron classic chains and the chain creator
  - Model:Samples / Model:Cycles
  - Pocket Operators
  - Sonicware Liven
  - OP-Z, which can save one chain to a key
  - per-track chains: BeatStep Pro, KeyStep Pro
  - SP-404MKII, saved
- **Strengths**
  - One gesture and two or three concepts.
  - It can be done with one hand in the middle of a performance, and needs no screen.
  - A repeat is just pressing the pattern again ("1,1,1,4").
- **Failure modes**
  - Not saved, and lost when you pick a pattern: the main Digitakt gripe for years.
  - Can't be edited: OP-Z.
  - Sometimes no repeats: Liven.
  - Hard caps: 16 to 64 entries.
  - Users say plainly that a chain "is definitely not a usable song mode" (KeyStep Pro).
- **Hardware:** a row of numbered keys plus a held modifier. LEDs are enough.

#### P2. The order of slots is the song (contiguous range)
- **Devices**
  - volca: hold + first + last
  - Circuit: pattern chains and scene chains must be contiguous
  - Polyend Play: adjacent pads up to a blank pad
  - MC-707: scene chain from 1-1
- **Strengths**
  - No extra data at all.
  - The gesture is tiny.
  - Your position in the song is simply which slot is lit.
- **Failure modes**
  - Repeating or reordering means copying or moving *pattern data*:
    - Play's copies drift apart when one is edited;
    - Circuit duplicates scenes into other slots;
    - volca can only reorder in the Librarian app.
  - The slot count caps the song: 16 scenes on Circuit.
  - Copies restart their chance conditions: Play.
- **Hardware:** a visible slot grid, because the order is spatial. Without pads, the order has to be drawn.

#### P3. The next step is stored in the pattern (follow actions, "chain to")
- **Devices**
  - electribe 2: CHAIN TO + CHAIN REPEAT
  - MC-707 clip chain: NEXT CLIP + LENGTH
  - Ableton clip and scene follow actions
  - Hapax follow actions
  - Deluge clip modes Once and Fill
- **Strengths**
  - The structure travels with the material.
  - Fills and per-track variation come without any song object.
  - Probabilistic variants (A/B with chance) are possible.
- **Failure modes**
  - The song is **invisible**, spread across many patterns. To read the order you have to open each one.
  - It is easy to make loops you didn't mean to.
  - MC-707 reviews complain of "menu-diving".
- **Hardware:** only a per-pattern settings page. Reading it as a song needs an overview that no device here
  provides.

#### P4. Linear song list: one row = one multitrack pattern + repeats (the playlist)
- **Devices**
  - Elektron Song Mode
  - Octatrack Arranger
  - MPC Song mode
  - Sonicware Lofi-12 XT
  - Polyend Tracker, without repeat counts
  - nanoloop
  - SP-404MKII chain editor
- **Row fields seen:** pattern, repeats, length override, tempo/swing, mutes, label, offset, scene pair, transpose.
- **Strengths**
  - Predictable, and the easiest pattern to read.
  - It works on a 128×64 screen, showing 5 rows (Elektron).
  - A cursor plus one data knob edits everything. One knob per field also works: the Lofi-12 XT maps pattern,
    repeats, steps and tempo to knobs A–D.
  - Users praise its "fixed, predictable" order and its use as set-and-forget backing.
- **Failure modes**
  - **Locked across tracks.** Any variation on one track means a new pattern: shifted copies on Elektron, copied
    clips on Polyend.
  - **Row caps** fill up when rows are used for mute changes (99 on Elektron).
  - **No range loop.** A multi-row section can only be repeated by duplicating rows. This is the most-requested
    missing feature on Elektron and Polyend Tracker.
  - **Song is a separate state** that a live pattern pick drops you out of (Elektron).
  - **Two cursors**, the playhead and the edit row.
  - **Notes and tails cut** at row changes.
- **Hardware:** a screen of at least about 5 rows × 4–9 short columns, arrow keys, and a data knob. Nothing else.

#### P5. Scene = a row across tracks (a snapshot of each track's pattern, often with mutes)
- **Devices:** OP-XY, EP-133, Circuit, MC-707, SEQTRAK, Hapax sections, Blackbox scenes, Ableton/Push scenes,
  KeyStep Pro scenes. Deluge sections are a looser version that groups clips.
- **Strengths**
  - Per-track patterns can be recombined without copying a whole multitrack pattern.
  - Mutes live with the scene. Circuit added this after users asked; it lets you "arrange without filling your
    project with empty patterns".
  - It is the natural unit for live switching.
  - "Capture what's playing" (P15) produces scenes for free.
- **Failure modes**
  - A second object to manage, usually **numbered rather than named**. OP-XY users describe a "jumble of scene
    numbers that I need to write down".
  - Edits can be destructive (OP-XY).
  - Without a song above it, it is "a glorified scene switcher".
  - The "blank pattern to mute a track" workaround persists where scenes lack mutes (Hapax, KeyStep Pro).
- **Hardware:** a way to set each track's pattern, which is natural on a pad column per track. On a screen it
  becomes a row of per-track cells.

#### P6. Song = a list of scenes (two levels)
- **Devices**
  - OP-XY song
  - EP-133 song
  - SEQTRAK
  - Hapax: section + duration
  - Blackbox: scenes with a play count
  - Circuit scene chain
  - MC-707 scene chain: LENGTH in clocks
- **Collapsed variant:** the row *is* the scene. Blackbox 3.x shows each scene line as name + mini-grid of what
  plays + "M × N". The Octatrack and Elektron rows carry pattern + mutes (+ scenes) themselves.
- **Strengths:** separates "what plays together" from "in what order". A song step stays a single number, or a
  single line.
- **Failure modes**
  - **Double indirection:** from the song you can't see what a step plays.
  - **Missing repeat counts:** OP-XY, EP-133 and Circuit have none, so you make copies.
  - **Missing edits:** insert and ripple-delete (OP-XY); reordering (Blackbox).
  - **Single-counter view:** the EP-133 shows the song one position at a time.
- **Hardware:** as P4, plus somewhere to build and store scenes.

#### P7. Per-track chains with no shared song row (polymetric)
- **Devices:** Circuit pattern chains, BeatStep Pro and KeyStep Pro chains, MC-707 clip chains, Hapax per-track
  patterns with follow actions. OP-Z per-track lengths are the same idea inside a pattern.
- **Strengths:** long, evolving combinations from short parts, and per-track variation.
- **Failure modes**
  - Tracks **drift** apart.
  - Chains need scenes to be stored at all.
  - Hard to tell where you are.
  - Users ask for a scene repeat count and "a usable song mode" (Circuit, KeyStep Pro).
- **Hardware:** a per-track selection and per-track state display.

#### P8. Song grid of per-track chains (the tracker model: song → chain → phrase)
- **Devices:** Dirtywave M8, LSDJ, picoTracker. Polyend Tracker draws per-track lanes, but its slots are locked.
- **Strengths**
  - Track-independent, yet laid out in rows so it reads like a score.
  - Material is reused by number, so one edit reaches every use.
  - Transpose works at the chain level.
  - Rows below the song serve as "islands" for alternatives.
  - Live mode works on the same screen.
  - It runs on 160×144 with six buttons (LSDJ).
- **Failure modes**
  - **Three levels plus hex.** "Needs time to sink in"; the manual itself warns the concepts "may seem a bit
    overwhelming".
  - **Rows aren't sync points.** Chains of different lengths drift, so spacer chains are needed.
  - **Weak on broad structure:** "I haven't really found that M8 helps me with broader structure".
  - **Recall depends on convention.** Live users invent numbering conventions to remember their songs.
  - **Paste can push** chains off the end of the song.
- **Hardware:** a screen of about 16 rows × N two-character cells, a D-pad, and 2–4 keys used in combinations.
  This is the lowest hardware demand of any full song editor in the survey.

#### P9. Session grid: launch clips per track
- **Devices**
  - Ableton Session and Push
  - Deluge Song view
  - Hapax and MC-707 clip pads
  - Blackbox SEQS
  - Polyend Tracker Perform, which swaps patterns per track and is not saved
  - M8 and LSDJ Live mode, which is the on-screen, cursor-driven version
- **Strengths:** improvisation, auditioning combinations, and per-track variation on the fly.
- **Failure modes**
  - Ends as "a set of repeating loops" rather than a song unless something captures it (P14).
  - Scene launches stop tracks you wanted to keep (Ableton stop buttons).
  - Needs every track's state visible at once.
- **Hardware**
  - Normally an RGB grid that shows state and launches with one press each.
  - M8 and LSDJ show the alternative: a cursor on an on-screen grid. Launches happen one at a time, and the
    chain-end queue makes them land together.

#### P10. Timeline arranger: clip instances on per-track lanes
- **Devices:** Ableton Arrangement, Deluge Arranger, MPC Arrange.
- **Strengths**
  - What you see is what plays.
  - Insert or delete time ripples across all tracks.
  - Variation happens in place.
  - Instances can be linked (Deluge) or arranger-only copies.
- **Failure modes**
  - Needs zoom and scroll.
  - Deluge has no loop region, so users feel "punished to hit the stop and start buttons".
  - Lanes scrolled off-screen look "missing".
  - Touch editing "always feels clunky" (MPC).
  - **Push 3 left the timeline out of standalone mode entirely**, to strong user complaint.
- **Hardware:** a wide display or a grid, and scroll and zoom controls.

#### P11. Tape: arrange recorded audio
- **Devices:** OP-1 field.
- **Strengths:** capturing is built in, the editing verbs are immediate, and the result is final.
- **Failure modes**
  - Audio only, with no way back to patterns or sounds; reels store no instrument state.
  - Users feel "stuck in 4-bar loops" and call it archaic.
  - No named sections.
- **Hardware:** audio recording memory and a transport.

### B. Entering and editing songs

#### P12. Type the song on numbered keys
- **Devices**
  - Pocket Operators: 1,1,1,4
  - Elektron: play a chain, then CREATE ROWS FROM CHAIN
  - MPC: Rec + pads; each press adds a step, pressing the same pad again adds a repeat, and nothing plays while
    entering
  - OP-XY: scene numbers typed on the accidentals ("Song mode is very easy - just type in the numbers")
  - EP-133 numpad
  - SP-404MKII: pads append
  - Liven: step buttons
- **Strengths**
  - The fastest way to enter a structure.
  - Reuses keys the device already has.
  - Pressing again for a repeat is a natural extension.
- **Failure modes**
  - Entry only. Editing afterwards still needs a list (P4 or P6).
  - Users can't tell whether the song plays while they enter it (MPC: it doesn't).
- **Hardware:** at least 16 keys mapped to pattern numbers, plus a bank.

#### P13. Adding means "copy the current one"
- **Devices**
  - Elektron: [FUNC] + [DOWN] inserts a copy of the row
  - Polyend Tracker: [Add Slot] copies the slot
  - OP-XY: selecting an empty scene duplicates the current one
  - SEQTRAK: pressing an empty key adds a copy
  - EP-133: "commit" duplicates the scene
  - Push: Duplicate makes a scene from what is playing
- **Strengths:** the common case, "same again, then change one thing", takes one press.
- **Failure modes:** near-identical items pile up and fill the caps.

#### P14. Repeats: a count vs duplication, and length overrides
- **Count:**
  - Elektron play count
  - Octatrack REP
  - MPC repeats 1–999 or Hold
  - Lofi-12 XT, knob B
  - electribe CHAIN REPEAT 1–64
  - Blackbox play count
  - Deluge section repeat
- **Duration instead of count:** Hapax, SEQTRAK, MC-707 scene LENGTH.
- **Duplication only:** Polyend Tracker and Play, OP-XY, EP-133, Circuit, M8, LSDJ, Pocket Operators.
- **The evidence:** users of duplication-only devices keep asking for a count:
  - Polyend Backstage, more than once;
  - Circuit on Elektronauts;
  - Play users asking for "pattern 1 (x4), then pattern 2 (x2)".
- **Length override** lets a row cut a pattern short or run it on, for fills, odd bars and polymeter:
  - Elektron LENGTH, 2–1024 steps
  - Octatrack LN and OF (offset)
  - Lofi-12 XT steps, knob C
  - Hapax fine duration

#### P15. Control rows: loop, jump and stop inside the list
- **Devices**
  - Octatrack: LOOP (nestable, counted), JUMP, HALT and REM rows
  - Elektron: END row set to LOOP or STOP
  - Lofi-12 XT: ONCE or LOOP
  - M8: HOP and SNG commands
  - Hapax: PLAY SONG or LOOP SONG
  - electribe: a pattern can chain to itself
- **Strengths:** structure such as "verse–chorus twice" without duplicating rows.
- **Failure modes and demand**
  - Where loops are missing, the multi-row loop is the most-requested song feature: Elektron and Polyend Tracker
    threads, 2023–2026.
  - Where they exist, they are partial: Octatrack's JUMP only goes forward.
  - EP-133 and OP-XY looped forever until a "stop at end" option was added.

#### P16. Named sections
- **Devices**
  - Elektron LABEL, a keyword list rather than free text
  - Hapax section names
  - Blackbox scene names
  - Push scene rename
  - Octatrack REM rows
- **Without names:**
  - the OP-XY "jumble of scene numbers";
  - M8 hex is "harder to read";
  - LSDJ players invent numbering conventions.
- **Hardware:** a keyword list needs only an encoder. Free text needs a text-entry screen.

#### P17. Linked references vs copies
- **Linked:**
  - M8 and LSDJ chain numbers
  - Deluge arranger instances
  - Polyend Tracker clips, which edit the pattern
  - every song row or scene that points at a pattern
- **Copies:**
  - Polyend Play pattern copies
  - Deluge white instances
- **Trade-off:** linked edits ripple, sometimes as a surprise. Copies drift: "any changes in a pattern must be then
  replicated manually".

### C. Playing and performing

#### P18. Queue with a visible pending state and a choice of launch point
- **Used by** practically every device.
- **Launch points seen:**
  - end of pattern: Elektron, Circuit (track 1's pattern), Liven, Polyend, M8 and LSDJ chain end
  - after N steps: Elektron CHANGE
  - next bar: MPC Next Bar, Blackbox, EP-133 setting 411
  - end of the longest clip: Deluge
  - end of track N's pattern: Hapax
  - immediate, **keeping the step position**: OP-Z, OP-XY default, Circuit Shift, MPC Sudden, Polyend ▲/▼
  - end of phrase: double-tap on M8 and LSDJ
- **Pending indicators:**
  - a flashing number: Elektron
  - flashing pads: Circuit, Play
  - a countdown on the display: Deluge
  - a blinking scene number: MC-707, added in a later firmware
  - hollow arrows: Octatrack
- **Failure mode:** the queue is forgotten when you change screens (Polyend Tracker).

#### P19. "Hold here": a temporary loop on a playing song
- **Devices**
  - Elektron row loop
  - EP-133 LOOP, which pauses song progress
  - Lofi-12 XT: OK + PTN
  - Polyend Tracker: Loop Pattern / Continue Song
  - MPC Hold
  - Blackbox Loop1
  - SEQTRAK: double-tap a scene
  - Hapax: PERFORM mode pauses the song
  - Octatrack: infinite LOOP rows used as a launcher
- **Strengths:** live elasticity on a fixed song, with one button.
- **Failure mode:** sticky state. Elektron's row loop is song-wide and easy to leave on or forget.

#### P20. Song playback and live changes: exclusive or layered?
- **Exclusive:**
  - Elektron: picking a pattern exits Song mode
  - Ableton: a launched clip takes its track off the timeline until Back to Arrangement
  - Polyend Tracker: Perform changes vanish on exit
- **Layered:**
  - Blackbox: launch sequences over the song; Keep cells survive scene changes
  - Hapax: manual launches last until the next section
  - Elektron mutes: pattern mutes are written into the row; global mutes ride on top
- **Failure modes**
  - Exclusive models make capture (P22) impossible.
  - Layered models raise the question "is what I hear now saved?", as in the Elektron mute confusion.

#### P21. Mutes in the arrangement
- **Devices**
  - Elektron row mutes
  - Octatrack M column
  - OP-XY, SEQTRAK, Circuit (added after user demand) and Hapax scenes and sections
  - MPC mutes per sequence, an option added after complaints
  - OP-Z mute group per pattern
- **Strengths:** stored mutes are the cheapest form of arrangement. One pattern can serve as build-up, drop and
  breakdown.
- **Failure modes**
  - Live mutes and stored mutes interact confusingly (Elektron).
  - Row caps fill with mute-only rows.
  - Without stored mutes, users fall back on blank patterns.

### D. Capturing a performance

#### P22. Record the performance into the arrangement
- **Devices**
  - Ableton Arrangement Record
  - Deluge RECORD + SONG
  - Blackbox 2.x, which recorded sequence toggles into song sections; **removed in 3.0** when sections became
    scenes
  - MPC, which records MIDI live into Arrange
  - OP-1 tape, as audio
- **Strengths:** composing by performing, which users praise ("how easy it is now to compose tracks by performing
  them").
- **Failure modes**
  - Fragments that need tidying: Ableton's many small clips.
  - Overwrites everything to the right of the cursor: Deluge.
  - Only exists where the song model can hold arbitrary-time events: a timeline, or Blackbox 2's sections.
  - Missing on every playlist and scene device here: Elektron, Polyend, OP-XY, EP-133, Circuit, MC-707,
    M8 and LSDJ.
  - Users ask for it, for example on Elektronauts and OP-XY threads.

#### P23. Capture the current state as a scene or row ("grab")
- **Devices**
  - Live and Push: Capture and Insert Scene, Duplicate
  - Blackbox Grab
  - Hapax OVERRIDE
  - OP-XY: an empty scene takes the current state
  - EP-133 commit
  - Elektron: CREATE ROWS FROM CHAIN captures order but not timing; mute moves are written into rows
  - MPC "Copy to Song" copies a playlist; *unclear* whether it reflects what you played
- **Strengths:** cheap, one press. It builds the song's vocabulary out of whatever is sounding good right now.
- **Failure mode:** captures *what* but not *when* or *how long*. Order and repeats still have to be entered.

### Complaints that recur across devices

| Complaint | Devices | Pattern |
|---|---|---|
| No repeat count, so rows or slots are duplicated | Polyend Tracker, Polyend Play, OP-XY, Circuit | P14 |
| No loop or jump over a range of rows | Elektron (DN II, Syntakt), Polyend Tracker, Octatrack (backward jump) | P15 |
| A live performance can't be saved as a song | Elektron, OP-XY, Polyend Tracker, EP-133, M8, LSDJ | P20, P22 |
| Numbers instead of names | OP-XY, M8, LSDJ | P16 |
| Can't see the whole song or where you are | OP-XY (before 1.1.3), EP-133 (single counter), Circuit, OP-Z, Deluge (lanes off-screen) | P4, P6 |
| Confusing mute semantics, or no stored mutes | Elektron, Hapax, Circuit (before 1.2), MPC (before 3.10) | P21 |
| Edits can't be made after entry (no insert, move or ripple-delete) | OP-Z, OP-XY, Polyend Play, Blackbox (reorder), Circuit | P2, P6 |
| Song ends or loops in the wrong way; no song-to-song chaining | Elektron, EP-133, OP-XY, Circuit, OP-Z | P15 |
| Notes cut, or probabilities reset, at section changes | Elektron, Hapax, Polyend Play | P4, P5 |

---

## 4. Which patterns could fit the FM-1

This section only sorts the patterns by fit. The design decision comes later.

### The FM-1's budget, compared with the devices above

**Screen**
- 240×240 colour: about 7× the pixels of Elektron's 128×64 and 2.5× LSDJ's 160×144, but narrower than the M8's
  320-pixel-wide screen.
- At a small monospaced font that is roughly 12–16 text rows of about 30 characters. That leaves room for:
  - a row number;
  - **6 two- or three-character track cells**;
  - one or two narrow fields such as ×4.

  This is an estimate, not a mockup.

**Controls**
- K1–K4 sit in a row, matching the Lofi-12 XT's knobs A–D, which edit pattern, repeats, steps and tempo on a song
  row.
- 3 encoders can serve as cursor, scroll and value controls.
- 12 labelled buttons can act as modifiers and verbs.
- 27 keys (16 white, 11 black) plus OCT−/OCT+ give numbered entry. A 64-pattern pool means some kind of bank or octave paging.

**What's missing:** pads, a grid and touch. So no state is visible anywhere except the screen (and any button
LEDs), and nothing can be pressed directly "in place".

### Patterns that fit the controls and screen

| Pattern | Closest analogue with similar hardware | What it would ask of the FM-1 | Known costs (from section 3) |
|---|---|---|---|
| **P4 Linear song list** with repeats and length per row | Elektron (128×64, data knob); Lofi-12 XT (1.5″ OLED, 4 knobs, D-pad) | Cursor + K1–K4 per field. 10 or more rows fit | Locked across tracks; needs range loops (P15) and mutes (P21) to avoid row explosion |
| **P5/P6 collapsed: the row is the scene**, showing each track's pattern as 6 cells | Blackbox scene line (name + grid + M×N); Octatrack row (pattern + scenes + mutes); Polyend Tracker lanes | 6 cells + repeat field per row. A per-cell cursor or K1–K4 for the focused cell | Wider rows mean fewer columns for other fields; per-track variety still needs a pattern per cell |
| **P8 Tracker grid** of per-track chains | LSDJ (160×144, 6 buttons); M8 (8 keys) | 16 rows × 6 columns fit; the button count is more than LSDJ needs | 10–11 concepts, hex or numbers, drift between tracks, weak on overall structure |
| **P9 on screen** (cursor-driven live mode) | M8 and LSDJ live mode | Cursor + PLAY to queue per track; a row-queue gesture | One launch per press; relies on the queue (P18) so launches land together |
| **P12 Type the song on the keys** | Pocket Operators, MPC Rec + pads, OP-XY accidentals | Keys = pattern numbers in a bank; pressing again = +1 repeat | Entry only; needs P4 or P6 for editing |
| **P13 Add = copy current**, P14 repeat counts and length override, P15 control rows, P16 keyword labels | Elektron, Octatrack, Lofi-12 XT | List + knob; no new hardware | Concept count goes up with each column |
| **P18 Queue with pending state and launch point**, P19 Hold here | Elektron, EP-133, Lofi-12 XT, MPC | A screen indicator and one button | Sticky loop state; queue lost on screen change (Polyend) |
| **P21 Mutes stored in rows or scenes** | Elektron, Octatrack, Circuit after 1.2 | A per-row mute field with a 6-cell sub-view | Live vs stored mute semantics must be visible |
| **P23 Grab the current state** | Push, Blackbox, Hapax, OP-XY | One button | Captures what, not when |
| **P22 Record launches into the song**, as rows rather than a timeline | Nobody does this on a playlist device. Blackbox 2.x did it into sections, Deluge and Ableton into timelines | If launches are quantised to pattern ends, each launch maps to a row and consecutive same rows collapse into a repeat count. No hardware barrier | Needs song playback and live changes to be layered, not exclusive (P20). Unproven on this class of device |

### Patterns that fit poorly

- **P2 Slot order is the song.** The gesture fits: hold a key and press the first and last. But repeats and
  reordering consume copies from a 64-pattern pool, and the order is only legible when slots are laid out
  spatially.
- **P3 Next step stored in the pattern.** It fits the controls, being one more per-pattern setting. But the song
  becomes invisible unless a separate overview screen reconstructs it.
- **P7 Per-track chains without a shared row.** It fits the controls, but drift and "where am I" problems grow with
  6 tracks. Users of this family (Circuit, KeyStep Pro) ask for scenes with repeat counts and "a usable song mode".
  - The brief's one-line description of Skiff's current model (per-track lists with REPS / CHAIN / REST, plus
    scenes and SONG OFF/ON/ONCE) places it in this family, with P5 on top. That is only a classification.
- **P10 Timeline arranger.** A 6-lane timeline can be drawn at 240×240. But editing clip instances with encoders and
  no touch or grid is exactly what MPC (touch) and Deluge (grid) users already find awkward, and what Ableton left
  out of standalone Push 3.
- **OP-Z-style chains that can't be edited.** They fit the controls, but users rejected them because a chain can
  only be re-recorded. The FM-1 has a screen, so there is no need to accept that limit.
- **Touch-first editing** (MPC tap-a-field, Blackbox touch grids). It translates to cursor + encoder, but loses the
  direct manipulation it was designed around.

### Patterns that clearly can't fit

- **Pad grid as the main display:** Circuit (no screen at all), the Deluge song and arranger grids, Push's session
  grid, Polyend Play chains by pad adjacency, and Hapax building sections on 128 pads.
  - Their information can be redrawn on the screen. What can't be reproduced is seeing every track's state and
    pressing any cell directly.
  - That includes holding several cells at once for simultaneous launches; held keys are only a partial
    substitute.
- **P11 Tape.** It needs audio recording and storage. That would change the engines, which the fork's README
  keeps as they are.
