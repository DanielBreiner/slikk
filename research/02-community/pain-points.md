# Community pain points: FM-1 firmware UI and UX

Phase 2 of the [research](../README.md), collected 2026-12-03. What owners of the M-VAVE FM-1 found confusing, slow or
frustrating in the stock firmware, Felucca, Skiff, Sloop and the other community firmwares, clustered by theme.
**Evidence only: nothing here proposes a design.** Feature wishes are in [requests.md](requests.md); every source
consulted, useful or not, is in [sources.md](sources.md).

## How to read this

- **Where it comes from.** Every GitHub issue and Discussion of Skiff (154 issues), Felucca (101 issues, 193 Discussions),
  Sloop (247), Sloop 3 (49), X0X (42), LOOM-8 (40), h1 (37), Hortator (32), Melodee (92 issues, 25 Discussions) and
  about 30 smaller firmware and tool repositories; the whole Elektronauts FM-1 thread (1,299 posts), the whole
  sequencer.de thread (871 posts, German), the M-VAVE forum, KVR, Synthtopia, Synth Anatomy, Hacker News and YouTube
  descriptions. About 860 evidence entries, grouped into 151 pain points in 12 themes.
- **Each pain point** opens with a line of recurrence and a line of Skiff status, then the evidence: link, date,
  firmware and version, a paraphrase, at most one exact quote under 15 words, and in italics what the thread says was
  done about it.
- **Recurrence** counts distinct users (by handle) and threads (including duplicates linked from an entry) inside this
  corpus: **Frequent** 6 or more users, **Recurring** 3–5, **Occasional** 2, **Single** 1. One person who posts the
  same request to several trackers counts once.
- **Skiff status** says whether upstream Skiff (2.7.2) has answered the pain point, from the issue threads, the Skiff
  maintainer's replies and Skiff's own DESIGN.md and README: **Addressed** (version and how), **Partly addressed**
  (what remains), **Open in Skiff** (an issue with no fix yet), **Declined in Skiff** (and why), **Not raised in Skiff**
  (no Skiff user reported it; a line says what Skiff does today where its docs say so plainly), or **Unknown**.
  "Addressed" means upstream changed something, not that the change works for the fork's owner.
- **Link labels:** "Felucca #N" is a Felucca issue and "Felucca D#N" a Felucca Discussion; the same for Melodee and
  FMini. Elektronauts and sequencer.de links point at single posts.

**Caveats.** The corpus is mostly GitHub: Reddit (r/MVaveFM1), lines (llllllll.co), ModWiggler and Gearspace could not
be read, and the web-search budget ran out early (see [sources.md](sources.md)). Song building was searched most
thoroughly, so its counts are a little inflated compared with the other themes. Almost all evidence is from July to
December 2026; firmwares changed weekly, and many complaints were fixed within days. Counts are approximate.

## Overview

| # | Theme | Entries | Users (approx.) | Pain points | The most recurrent one |
|---|---|---|---|---|---|
| 1 | [Song and arrangement building](#1-song-and-arrangement-building) | 188 | 117 | 31 | Only one song or four slots on the device: no set list, no sketchbook (16 users) |
| 2 | [Saving, projects and lost work](#2-saving-projects-and-lost-work) | 43 | 37 | 11 | Saves fail outright, often without saying why (9 users) |
| 3 | [Navigation and finding things](#3-navigation-and-finding-things) | 40 | 32 | 6 | Users can't find a setting or feature that already exists (15 users) |
| 4 | [Control meanings and mappings](#4-control-meanings-and-mappings) | 87 | 59 | 12 | SELECT, the easiest encoder to reach, spent on tempo or idle (11 users) |
| 5 | [Modifiers and holds](#5-modifiers-and-holds) | 39 | 32 | 8 | Holding a layer button ties up a hand (8 users) |
| 6 | [Sequencer editing](#6-sequencer-editing) | 122 | 77 | 22 | Setting a note's length means stacking TIE steps (11 users) |
| 7 | [Performance](#7-performance) | 45 | 36 | 10 | Muting tracks and drum sounds live is clumsy or missing (12 users) |
| 8 | [Feedback and legibility](#8-feedback-and-legibility) | 149 | 94 | 22 | Text too small and pages too crowded to read on the device (21 users) |
| 9 | [Learning curve and discoverability](#9-learning-curve-and-discoverability) | 50 | 49 | 8 | Manuals missing, thin, out of date or contradictory (13 users) |
| 10 | [Sounds and presets](#10-sounds-and-presets) | 35 | 28 | 8 | Finding a sound means scrolling long lists (10 users) |
| 11 | [MIDI and external gear (UX side)](#11-midi-and-external-gear-ux-side) | 53 | 41 | 10 | An external keyboard plays the wrong track (13 users) |
| 12 | [Scope and complexity](#12-scope-and-complexity) | 7 | 7 | 3 | Firmwares pile on features until the core workflow gets lost (5 users) |

By distinct users, the five biggest themes are song building, feedback and legibility, sequencer editing, control
meanings, and learning and discoverability. Navigation (3.1, 3.2) and learning (9.3, 9.4) overlap: many users asked
for features that already existed.

## 1. Song and arrangement building

**Synthesis.** Song building draws more evidence than any other theme: 185 entries from about 120 distinct users across some 20 firmwares. The most common problem is capacity. There is one song (or four slots) per device, and too few patterns or sections inside a song, and users of Sloop, Felucca, LOOM-8, X0X, h1, Melodee and Skiff all ask for set lists, sketch slots and more variations; maintainers mostly decline for flash or RAM reasons. The next most common problems are losing work in save/load layers (above all Sloop's side-by-side load and save keys), a song model that is hard to grasp (projects vs sections vs patterns vs scenes), and slow arrangement editing: no insert, playback only from the top, and variations made by copying and cleaning up. Users disagree about the unit of a song. Owners of whole-device sections ask for per-track patterns, while a user of Skiff's per-track lists asks for a section timeline, and scenes or sections that pick each track's pattern are what several users call intuitive. Skiff answered most of the song-editing requests filed in its own tracker between 1.2.1 and 2.5 (REST, NEW, COPY+, CHAIN, SONG ONCE, entry sounds, bar counter, play from an entry). Still open in Skiff: a section timeline, song export, SONG-page legibility, insert/delete, and per-entry level. Skiff declined to change the four-project, shared-pool limit.

**How songs work in each firmware (for reading the evidence)**
- **Skiff:** six tracks share a pool of 64 patterns, which all four projects also share. Each track has its own list of 16 entries (A–P), and each entry names a pattern or a REST, with REPS 1–16 or CHAIN and optionally a sound. SEQ › SONG (the last SEQ page) edits the lists, and KNOB 4 sets SONG OFF (each track loops its entry), ON (each track walks its list at its own pass end) or ONCE. PERFORM (hold ARP) launches entries and 16 scenes (each track's entry plus mutes) at LOOP, BAR, BEAT or NOW. Patterns are kept automatically, with no save step (README › Patterns, lists and the song).
- **Felucca:** four project slots A–D each hold one 64-step pattern per track. Since 1.4 a song is a list of up to 16 sections on GLO › SONG, and each section picks a slot A–D (or a rest) per track, with repeats. Patterns are also recalled as phrases.
- **Sloop 2.x:** there is one song of four sections A–D (once called projects), each a snapshot of all four tracks. Holding SAVE with keys 1–4 loads a section (at the next bar while playing) and keys 5–8 save one. The SONG page orders sections with repeats, up to 16 entries. **Sloop 3** moved to up to 8 patterns per track, each with its own sound, arranged in SONG lines.
- **LOOM-8:** eight tracks have patterns P1–P8, switched at the next bar. 32 scenes each combine one pattern per track with mutes and key, a song is built from scenes, and there are three projects.
- **Others:** X0X keeps one song as a list of bars (with a repeat count since 1.0). h1 0.4.0 builds up to 16 song parts from layer mutes. Melodee has song sections plus a jam log ("Take jam"). Optimist switches scenes and clips with LFO held. ChoralRoot and FMini-1 have no song mode. Stock V15 added chain playback, and V16 replaced it with an 8x8 arrangement grid.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 1.A.1 | One song or four slots: no set list, no sketchbook | Frequent · 16 users · 30 threads | Sloop, Sloop 3, Clipper, LOOM-8, X0X, h1, ChoralRoot, Felucca, Skiff, stock FM-1 | Declined in Skiff |
| 1.A.2 | Running out of patterns, sections or variations | Frequent · 10 users · 23 threads | Felucca, Sloop, LOOM-8, Melodee, FMini-1, Hortator, Skiff | Open in Skiff |
| 1.A.3 | No song mode, or parts queued by hand | Frequent · 10 users · 20 threads | Felucca, h1, ChoralRoot, DUB-1, Sloop, stock FM-1, InfeKt | Not raised in Skiff |
| 1.A.4 | Whole-device sections: no per-track patterns, short parts copied | Frequent · 9 users · 12 threads | Felucca, Sloop, h1 | Not raised in Skiff |
| 1.A.5 | The song model is hard to grasp | Frequent · 6 users · 12 threads | Sloop, LOOM-8, Optimist, Skiff, ELECTRO SIX | Partly addressed |
| 1.A.6 | Per-track lists vs a section/scene timeline | Recurring · 5 users · 10 threads | Skiff, Optimist, LOOM-8, Sillage | Open in Skiff |
| 1.A.7 | Four tracks too few for an arrangement | Occasional · 2 users · 3 threads | Felucca | Not raised in Skiff |
| 1.B.1 | Making the next part from the last | Frequent · 8 users · 14 threads | Skiff, Sloop, Felucca, Optimist, h1 | Addressed |
| 1.B.2 | Rests, drop-outs and repeat counts | Frequent · 8 users · 11 threads | Skiff, Felucca, X0X, Optimist, Sloop 3, LOOM-8 | Addressed |
| 1.B.3 | Sound, level, tempo and FX per section | Frequent · 7 users · 10 threads | Skiff, Felucca, Sloop 3, LOOM-8, Optimist | Partly addressed |
| 1.B.4 | Long phrases and parts of different lengths | Recurring · 3 users · 8 threads | Skiff, LOOM-8 | Addressed |
| 1.B.5 | Inserting and deleting parts | Recurring · 3 users · 4 threads | Felucca, Skiff | Partly addressed |
| 1.C.1 | Song and save screens hard to read | Frequent · 8 users · 15 threads | Skiff, Sloop, Melodee, KARMA | Open in Skiff |
| 1.C.2 | Which pattern or section an edit goes into | Frequent · 8 users · 8 threads | Skiff, Sloop, KARMA, Optimist | Partly addressed |
| 1.C.3 | Parts shown as bare letters and numbers | Frequent · 7 users · 7 threads | Felucca, Skiff, h1 | Partly addressed |
| 1.C.4 | Can't see part lengths or song position | Single · 1 user · 5 threads | Skiff | Partly addressed |
| 1.D.1 | Can't audition without playing from the top | Recurring · 4 users · 7 threads | Felucca, Sloop 3, Skiff | Partly addressed |
| 1.D.2 | Restart / play-once hard to find | Recurring · 3 users · 4 threads | Skiff | Partly addressed |
| 1.E.1 | Switching parts live, on the bar | Frequent · 7 users · 13 threads | Felucca, Melodee, Hortator, Sloop | Not raised in Skiff |
| 1.E.2 | Pattern changes land wrong without explanation | Frequent · 8 users · 11 threads | Skiff, Sloop 3, X0X, h1, ELECTRO DRUM/SIX, stock FM-1 | Addressed |
| 1.E.3 | No song control from MIDI or pedals | Recurring · 4 users · 6 threads | Sloop, X0X, stock FM-1 | Not raised in Skiff |
| 1.E.4 | No fills or saved states for transitions | Single · 1 user · 6 threads | Felucca | Not raised in Skiff |
| 1.F.1 | Getting a song into a DAW (stems, MIDI) | Frequent · 10 users · 17 threads | Felucca, Sloop, Sloop 3, LOOM-8, Skiff | Open in Skiff |
| 1.F.2 | Moving one song without a full restore | Recurring · 3 users · 11 threads | Felucca, Skiff, LOOM-8 | Open in Skiff |
| 1.F.3 | A performance can't become the song | Recurring · 3 users · 6 threads | Melodee, Optimist, Sloop | Not raised in Skiff |
| 1.G.1 | A wrong press or switch replaces unsaved work | Frequent · 9 users · 10 threads | Sloop, Optimist | Not raised in Skiff |
| 1.G.2 | Not knowing what is saved or survives | Frequent · 6 users · 14 threads | Sloop, Felucca, Skiff, Groove OS, Jiant, various | Partly addressed |
| 1.G.3 | Clearing a song, slot or take to start over | Frequent · 6 users · 10 threads | Felucca, Skiff, Sloop, Hortator | Partly addressed |
| 1.G.4 | Stray knob/key creates scenes or switches project | Recurring · 3 users · 7 threads | LOOM-8, FM1 Open | Not raised in Skiff |
| 1.H.1 | SONG screen hard to reach | Frequent · 7 users · 8 threads | Sloop, Felucca, stock FM-1 | Addressed |
| 1.H.2 | Manuals lag; users won't read one per firmware | Recurring · 3 users · 7 threads | stock FM-1, LOOM-8, various | Not raised in Skiff |

### 1.A The song model and its capacity

#### 1.A.1 Only one song, or four slots, on the device: no set list and no sketchbook
**Recurs:** Frequent · 16 users · 30 threads · Sloop, Sloop 3, Clipper, LOOM-8, X0X, h1, ChoralRoot, Felucca, Skiff, stock FM-1.
**Skiff:** Declined in Skiff: four projects and one 64-pattern pool shared by them stay, for flash space; the maintainer suggests entry sounds plus scenes to keep several sketches in one project, and the editor's backup ([Skiff #104](https://github.com/illuminus5/skiff/issues/104)).

- [Sloop #175](https://github.com/isod89/sloop-fm1/issues/175) · 2026-10-18 · Sloop 2.7.1 · A guitarist using Sloop as a backing band must rebuild or reload the arrangement before each song in a set. He asks for numbered song slots that load without a computer, and next/previous stepping through a set list. "rebuild or reload a song before I can play the next one" · *declined on the device ("the fm-1 hardware cant handle more than 1 song"); the editor's LIVE section imports a playlist of exported songs*
- [Sloop #271](https://github.com/isod89/sloop-fm1/issues/271) · 2026-11-22 · Sloop 2.8.5 · Asks for a bank of 5–10 songs on the device; a second user would give up sample memory for it. "I would gladly sacrifice any number of samples for this if necessary." · *open, no reply*
- [Sloop3 #38](https://github.com/isod89/sloop3-fm1/issues/38) · 2026-11-26 · Sloop 3.4 · A one-line request for more than one song. "I would like more than one song to be possible." · *open*
- [Sloop #154](https://github.com/isod89/sloop-fm1/issues/154) · 2026-10-16 · Sloop 2.7 · Four save slots cannot hold a live set; asks for at least 64 and compares Sloop with 2001-era Electribes. "it is not possible to do a live set with 4 save slots" · *open, no reply*
- [Clipper #68](https://github.com/isod89/clipper-fm1/issues/68) · 2026-11-30 · Clipper 1.3 · The same user wants a sequence per sound and calls 32 or 64 sequences the minimum for live sets. "4 seqeunces is WAY TOO LITTLE for a live set" · *open*
- [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2) · 2026-10-21 · LOOM-8 ~0.6 · Wanted 32 sequences so a live act could hold several four-part songs without stopping. "it would be possible to do live acts like tracks" · *declined (storage and RAM: 8 patterns of 64 steps per track; three projects)*
- [X0X #11](https://github.com/charlesvestal/fm1-x0x/issues/11) · 2026-10-12 · X0X 1.0 · X0X keeps a single song with no song save or load, so exporting the project off the device is the only way to keep more. "you only get one song instance and no way to save/load songs" · *changed in 1.0.9: a web backup page saves the project to a file; still one song on the device*
- [h1 #84](https://github.com/jakehandy/h1/issues/84) · 2026-12-01 · h1 0.4.0 · Asks for at least 16 slots to save and switch patterns or songs on the device, unsure whether this already exists. "save and switch between multiple independent patterns or songs directly on the device" · *open*
- [Elektronauts #516](https://www.elektronauts.com/t/m-vave-fm-1/252170/516) · 2026-10-23 · any firmware · A hardware add-on is pitched as a song library because the FM-1 keeps one song and switching firmware erases it, while live sets need songs loaded one after another. · *third-party workaround*
- [Skiff #104](https://github.com/illuminus5/skiff/issues/104) · 2026-11-04 · Skiff 2.2 · For a songwriting sketchbook the user wants 8–16+ projects, a pattern pool per project and single-project import/export. Later they say they keep 2–3 loop sketches per project using entry sounds and scenes. "4 projects and shared patterns is the main workflow limitation" · *declined (flash space)*
- [Sloop #16](https://github.com/isod89/sloop-fm1/issues/16) · 2026-10-05 · Sloop ~2.2 · The four "projects" turned out to be the song's sections A–D, so with no export each new song overwrites the last; the manual did not make this clear. "every song requires you to wipe them basically, unless I'm missing something" · *closed without comment*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3138447) · 2026-10-08 · Felucca · A user who settled on Felucca asks whether several projects can be kept side by side, which the device had not made clear. · *no reply found*
- [ChoralRoot #12](https://github.com/Quixotic7/ChoralRootFM1/issues/12) · 2026-10-13 · ChoralRoot 0.18–0.19 · Two users want a per-song "project" recalling patches, effects, performance settings and loops; for a live singer this is a song slot instead of re-dialling between songs. "Is the musician expected to dial everything in each time?" · *open (settings-only projects possible; loops probably don't fit)*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3144345) · 2026-10-24 · stock V16 · The assignment of sounds to multitimbral voices is stored only globally, so separate setups for separate songs must be rebuilt by hand. · *open*
- [fm1buddy #84](https://github.com/konsumer/fm1buddy/issues/84) · 2026-11-09 · Sloop (and a Sloop-format synth) · A user of a touchscreen companion box asks it to store and load exported Sloop songs on its SD card, a song library kept outside the FM-1. · *added by the box's maintainer*

#### 1.A.2 Running out of patterns, sections or variations before the song is finished
**Recurs:** Frequent · 10 users · 23 threads · Felucca, Sloop, LOOM-8, Melodee, FMini-1, Hortator, Skiff.
**Skiff:** Open in Skiff: per-note trig conditions, meant to stop near-duplicate patterns filling the lists, are planned for 2.8 ([Skiff #92](https://github.com/illuminus5/skiff/issues/92)). Today each track has 16 entries and the pool 64 patterns (README › Patterns, lists and the song).

- [Felucca D#214](https://github.com/hugelton/Felucca/discussions/214) · 2026-10-10 · Felucca 1.5.1 · Calls 64 steps the bare minimum for a variation and relays complaints that a song can use only four variations (slots A–D); proposes event-list storage. "I've seen people complaining for instance that song only offers 4 variations (ABCD)." · *declined (not enough memory; PRs welcome)*
- [Melodee D#77](https://github.com/keremimo/melodee/discussions/77) · 2026-10-22 · Melodee 1.5 · Calls song mode one of Melodee's strengths, but recreating real tracks with drum variations and bridges uses up the sections quickly. "I find that I run out of sections pretty quickly" · *planned for 1.6, limited by song storage*
- [Sloop #40](https://github.com/isod89/sloop-fm1/issues/40) · 2026-10-07 · Sloop ~2.3 · The four loops were used up fast; about eight chainable sections would make whole songs feasible. The reply was about tracks, not sections. "it would become drastically more fun (and feasible) to write entire songs on" · *declined for tracks; the clarification about sections got no reply*
- [Sloop #85](https://github.com/isod89/sloop-fm1/issues/85), [Sloop #84](https://github.com/isod89/sloop-fm1/issues/84#issuecomment-6072869289) · 2026-10-09 · Sloop ~2.5 · Asks for as many patterns as possible and for 128+ steps; a second user would rather have more patterns than longer ones. "I'd prefer more patterns instead of a single pattern with longer steps" · *closed without comment*
- [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2) · 2026-10-22 · LOOM-8 ~0.6 · Calls the eight-patterns-per-track limit the key blocker for linear, non-repeating songs, comparing it with 99 patterns on KO II and 16 on Groove OS. "This is the most limiting factor for non-repetitive music genres on most grooveboxes." · *declined (storage/RAM)*
- [FMini D#35](https://github.com/ruppert/fmini-1/discussions/35) · 2026-11-21 · FMini-1 2.6 · FMini-1 has one sequence per preset. Asks for several, with the next one starting at the end of the current one, without stopping. "Switch between patterns on the fly without stopping playback or changing presets." · *open, no reply*
- [FMini #1](https://github.com/ruppert/fmini-1/issues/1) · 2026-11-03 · FMini-1 2.x · Two users in the feedback thread ask for several stored sequences in a bank. "Being able to save several different sequences in a bank would also be great!" · *open*
- [Skiff #92](https://github.com/illuminus5/skiff/issues/92) · 2026-11-02 · Skiff 2.1.1 · Trig conditions are per step, so users alternate two nearly identical patterns down a track's list and use up its entries. "significantly reduce list slot consumption of patterns" · *open: per-note conditions planned for 2.8*
- Related requests: [Felucca D#215](https://github.com/hugelton/Felucca/discussions/215) the most steps, patterns and tracks "like other firmwares"; [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145258) several patterns per bank on Hortator — see requests.md.

#### 1.A.3 No song mode, or one where each part must be queued by hand
**Recurs:** Frequent · 10 users · 20 threads · Felucca, h1, ChoralRoot, DUB-1, Sloop, stock FM-1, InfeKt.
**Skiff:** Not raised in Skiff: a Skiff song is each track's list of 16 entries with REPS, played through with SONG ON or ONCE (README › Patterns, lists and the song).

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0 · Asked for a chain that only stores the play order of existing patterns, so whole songs can be arranged at little memory cost. "make it possible to arrange complete songs or longer sequences" · *fixed: "songs (pattern chains)" in about 1.0.2*
- [ChoralRoot #52](https://github.com/Quixotic7/ChoralRootFM1/issues/52) · 2026-11-12 · ChoralRoot 0.41 · A set of loops makes up a song, but every slot is queued by hand. Asks for a short ordered list with repeats that switches on the cycle boundary, plus an on-device status line showing the position. "Today each slot has to be queued by hand." · *open*
- [ChoralRoot #29](https://github.com/Quixotic7/ChoralRootFM1/issues/29) · 2026-10-24 · ChoralRoot 0.2x · On the hardware ChoralRoot models, loops cannot be chained, and loading the next one stops the one playing. "There's no way to use multiple loops in a seamless performance." · *no direct answer*
- [Elektronauts #19](https://www.elektronauts.com/t/m-vave-fm-1/252170/19) · 2026-06-21 · stock (pre-V13) · An early buyer concludes the stock firmware is too limited to build or finish a track on the device. "this is too limited for that, I guess" · *stock V15 later added chain playback, V16 an arrangement grid*
- [M-VAVE forum topic 43](https://forum.m-vave.com/topic/43) · 2026-10-27 · stock · Asks M-VAVE for a companion with pattern chaining, song mode and scene launch, because there is no cheap way to turn FM-1 sounds into finished tracks. "no affordable way to turn those sounds into complete tracks" · *the only reply points to a third-party box*
- [fm1-dub #10](https://github.com/sbegueria/fm1-dub/issues/10) · 2026-11-05 · DUB-1 1.4 · Wanted to sequence and play presets rather than have music generated. The maintainer pointed to holding the loop, and to "sets with cues" for an arrangement that plays the same way every time. "im not at all interested in the generative aspect" · *non-generative mode declined; 1.5.0 announced sets with cues*
- [Sloop #63](https://github.com/isod89/sloop-fm1/issues/63) · 2026-10-08 · Sloop ~2.4 · Building a whole song in the web editor, the user could organise patterns but found no page for section order and repeats, so they contributed one. "there was no browser arrangement page for organizing sections and repetitions" · *accepted: "All four points are real gaps"*
- [InfeKt #9](https://github.com/j0kerpack/InfeKt-FM1/issues/9) · 2026-11-26 · InfeKt 1.19.8 · A user of a virtual-analog polysynth firmware with a pattern sequencer finds no way to store songs with their patterns and recall them, and says four parts are the minimum for a song. "Pattern sequencer is nice, but I see no Song mode." · *open*
- Related requests: [h1 #65](https://github.com/jakehandy/h1/issues/65) pattern chaining; [h1 #57](https://github.com/jakehandy/h1/issues/57) several step/loop scenes switched with SEQ + octave (both answered by h1 0.4.0's song mode) — see requests.md.

#### 1.A.4 Sections switch every track at once, so short parts must be copied and every variation costs a whole snapshot
**Recurs:** Frequent · 9 users · 12 threads · Felucca, Sloop, h1.
**Skiff:** Not raised in Skiff: each Skiff track has its own list naming patterns from the shared pool, and each pattern keeps its own LENGTH, so a short loop is one pattern reused (README › Patterns, lists and the song).

- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4–1.0.5 · With one pattern per track per project, a full song means treating projects A–D as its variations; asks for several sequences per track inside one project. "for saving and making a full song, we only have four saved projects" · *no maintainer reply*
- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4–1.0.5 · A second user agrees that a single 64-step sequence per track is limiting for songs, and wonders about compression or external storage. "Having only one 64 sequence saved is a pain." · *no maintainer reply*
- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4–1.0.5 · A third user says projects end up used just to get more steps, and asks for several patterns per track picked with SEQ + a key, with chaining and repeats. "per-track chaining/multiple patterns per track would be huge" · *no maintainer reply*
- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-10 · Felucca 1.5.1 (user's branch) · One user built per-track pattern switching in a personal branch and had to drop user samples to fit RAM; another warns that users would then need a gauge of steps left. "how you’d let the user know when they're running out of steps" · *no maintainer reply*
- [Sloop #40](https://github.com/isod89/sloop-fm1/issues/40#issuecomment-6040835138) · 2026-10-07 · Sloop ~2.3 · A Sloop section is the pattern of every track at once, with no per-track patterns, chains or scenes, whereas a scene would point at per-track patterns. "section IS the pattern (with more params) for each tracks" · *no reply; Sloop 3 later added up to 8 patterns per track*
- [Sloop #142](https://github.com/isod89/sloop-fm1/issues/142) · 2026-10-15 · Sloop ~2.6 · Because every track changes at once, an 8-step drum loop must be copied into every section. Three users ask for free-length per-track patterns ordered per track. "A section is a whole-project snapshot, so every track changes at once." · *no reply; Sloop 3 moved to per-track patterns*
- [h1 #69](https://github.com/jakehandy/h1/issues/69) · 2026-11-24 · h1 0.3 · All layers shared one loop length, so recording a 16-bar melody meant playing a 2-bar drum part eight times; two other users asked for the same change. "a bit clunky when I want to record a 16-bar melody" · *fixed in 0.4.0: BARS per take*

#### 1.A.5 The song model (projects, sections, patterns, scenes, the pool) is hard to grasp
**Recurs:** Frequent · 6 users · 12 threads · Sloop, LOOM-8, Optimist, Skiff, ELECTRO SIX.
**Skiff:** Partly addressed: the maintainer explained that one pool serves all four projects, and 2.5 added NEW on any project slot, CLEAR SONG and CLEAR TRACKS ([Skiff #95](https://github.com/illuminus5/skiff/issues/95)). The pool is still shared, so an entry can name a pattern that another project also plays (README › Patterns, lists and the song).

- [Sloop #16](https://github.com/isod89/sloop-fm1/issues/16#issuecomment-6076405486) · 2026-10-09 · Sloop ~2.5 · Expected sections to nest in a song and songs in a project, but in Sloop a project is a section. Later works out from the flash map why more would not fit. "Agreed, the whole song/project creation seems confusing." · *no reply*
- [Elektronauts #1268](https://www.elektronauts.com/t/m-vave-fm-1/252170/1268) · 2026-11-29 · LOOM-8 · The developer explains in the thread that a track is an engine plus patterns and a scene is one pattern per track, so editing a shared pattern changes every scene. The user had not picked this up from the device. "I get not wanting to read a manual but… there is a manual." · *declined (UI unchanged)*
- [LOOM-8 #4](https://github.com/charlesvestal/fm1-loom/issues/4) · 2026-10-22 · LOOM-8 ~0.6 · A passing remark: setting up and switching scenes and patterns feels foreign to someone who doesn't know the OP-XY way of working. "I also need to get used to setting up and switching between scenes/patterns here"
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-10-31 · Optimist 0.2 · Wanting only track 1 to play pattern 1 then 2, the user found the scene workflow (LFO held plus many key combinations) far too complex; neither the manual nor an AI got them there. "is extremely complex and the manual wasn't much helpful" · *0.3 adopted some points; scenes kept*
- [Skiff #95](https://github.com/illuminus5/skiff/issues/95) · 2026-11-03 · Skiff 2.2 · Unsure whether the 64 patterns belong to a project or are shared, and surprised that old patterns were still there in a new project. "the previous patterns don't erase when you start a new project?" · *explained; 2.5 added NEW on any slot, CLEAR SONG, CLEAR TRACKS*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3156551) · 2026-11-20 · ELECTRO SIX 0.16 · Confused that patterns are stored under a kit (32 per kit), when on every other device he knows the pattern is the top-level object.

#### 1.A.6 Per-track lists don't read as a song: users ask for sections or scenes that pick each track's pattern
**Recurs:** Recurring · 5 users · 10 threads · Skiff, Optimist, LOOM-8, Sillage.
**Skiff:** Open in Skiff: a song timeline of sections was noted as a bigger change and is not planned ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). PERFORM's 16 scenes (each track's entry and mute) exist but are recalled by hand, and a user asking for scenes did not know about them ([Skiff #162](https://github.com/illuminus5/skiff/issues/162)).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · A separate sequence per track felt unintuitive to a new user. They would rather have one timeline that changes from verse to chorus at a point in time, picking each instrument's pattern per section. "I feel that having an overall song timeline would be easier" · *open: noted as a bigger change, not planned*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-10-31 · Optimist 0.2 · Proposes a tracker-like song page: a column per song step, a row per track holding a pattern number, and a repeat row. The user notes it resembles Skiff's song mode. "This is somehow similar to how Skiff song mode works." · *0.3 adopted the CLONE/EMPTY prompt; the grid was not built*
- [Skiff #162](https://github.com/illuminus5/skiff/issues/162) · 2026-11-22 · Skiff 2.7 · Asks for scenes as an easier way to build a song, as on LOOM-8, without knowing PERFORM already has 16. "Scenes are easier to construct a song. Like in Loom-8." · *already existed; pointed to Learn › PERFORM*
- [Felucca D#326](https://github.com/hugelton/Felucca/discussions/326) · 2026-11-11 · Sillage (Skiff fork) · The author of a Skiff-based fork names Skiff's scenes and keyboard pattern launching as what he likes, and aims his changes at getting from a sound to an idea to a song. · *no replies*
- [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2) · 2026-10-26 · LOOM-8 ~0.7 · After first misreading the model, the user argues that scenes only recombine the same eight patterns, so a long live song with many parts runs dry. He proposes scenes that hold their own per-track sequences. "i cannot play the same 8 Patterns with the same Sounds all over again" · *declined ("not what loom is")*

#### 1.A.7 Four tracks are too few to carry a full arrangement
**Recurs:** Occasional · 2 users · 3 threads · Felucca.
**Skiff:** Not raised in Skiff as an arrangement limit: Skiff has six tracks (README › Features); an eight-track request made for readability is noted and needs memory first ([Skiff #151](https://github.com/illuminus5/skiff/issues/151)).

- [Felucca D#207](https://github.com/hugelton/Felucca/discussions/207) · 2026-10-09 · Felucca 1.4–1.5 · Ranks eight sequencer tracks above every other feature, pointing to another FM-1 firmware that has them. "You can't really do full arrangements with 3 instrument + 1 drum tracks." · *no reply*
- [Felucca D#229](https://github.com/hugelton/Felucca/discussions/229) · 2026-10-11 · Felucca 1.5.1 · Works around the track limit by building sample slots that spread four instruments across octaves. "FOUR different sounds in ONE FM-1 Felucca track" · *no reply*

### 1.B Building and editing the arrangement

#### 1.B.1 Making the next part from the last one: copying, duplicating and varying take too many steps
**Recurs:** Frequent · 8 users · 14 threads · Skiff, Sloop, Felucca, Optimist, h1.
**Skiff:** Addressed: 2.0 added NEW, a new empty pattern on an entry ([Skiff #32](https://github.com/illuminus5/skiff/issues/32)), and COPY+, a copy placed in the next empty entry ([Skiff #33](https://github.com/illuminus5/skiff/issues/33)); SEQ TOOLS has DOUBLE and HALF, which take the steps with the length (README › Features). Copying a section without its nudges was not raised in Skiff.

- [Skiff #33](https://github.com/illuminus5/skiff/issues/33) · 2026-10-21 · Skiff 1.4 · COPY on SONG overwrote the selected entry, but when building a song the original should stay and the copy go after it. "I very rarely, if ever, need to replace an existing pattern with its copy." · *fixed in 2.0: COPY+, with the target named in the footer*
- [Skiff #32](https://github.com/illuminus5/skiff/issues/32) · 2026-10-21 · Skiff 1.4 · There was no way to put a fresh empty pattern on an entry from SONG; a second user agreed. "new value under Knob2: NEW - to add a new empty pattern." · *fixed in 2.0: NEW on KNOB 2*
- [Sloop #252](https://github.com/isod89/sloop-fm1/issues/252) · 2026-11-08 · Sloop 2.8.5 · Lengthening a 16-step drum part to build a variation leaves the new steps empty. Users want the steps copied in, or a duplicate that doubles the length. "This is absolutely something that's needed." · *open, no reply*
- [Sloop #260](https://github.com/isod89/sloop-fm1/issues/260) · 2026-11-14 · Sloop 2.8.5 · Copying a section to start the next one brought every note's nudge along, and each note had to be reset by hand. "I was copying scenes to help build the next section" · *open, no reply*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · Moving to an unused scene only reported "Empty scene". The user asks for scenes to be created on the spot, and for new patterns with a choice of clone or empty. · *fixed in 0.3*
- [Felucca D#209](https://github.com/hugelton/Felucca/discussions/209) · 2026-10-09 · Felucca 1.4–1.5 · Asked for conditional trigs and FILL so a pattern can evolve instead of switching to another one. "creating evolving patterns without manually switching patterns" · *fixed in 1.6: a:b, FILL and !FILL, counted per song section*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 (pre-0.4.0) · Notes there is no way to duplicate or save a loop. "No way to duplicate the loop ? No loop save ?" · *0.4.0 added song parts; duplicate not confirmed*
- Related requests: [Felucca D#85](https://github.com/hugelton/Felucca/discussions/85) whole-pattern tools (duplicate, copy to another pattern, halve/double; mostly in 1.6); [Felucca #54](https://github.com/hugelton/Felucca/issues/54) "mutate this pattern" variations; [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) cut points to play only part of a pattern inside a section — see requests.md.

#### 1.B.2 Making a track sit out or repeat: rests, drop-outs and repeat counts
**Recurs:** Frequent · 8 users · 11 threads · Skiff, Felucca, X0X, Optimist, Sloop 3, LOOM-8.
**Skiff:** Addressed: 1.2.1 plays an empty entry between patterns as a rest ([Skiff #12](https://github.com/illuminus5/skiff/issues/12)); 1.4 lets a REST go on any entry with its own REPS, so a track can start late or end early ([Skiff #28](https://github.com/illuminus5/skiff/issues/28)); every entry has REPS 1–16 (README › Patterns, lists and the song).

- [X0X #7](https://github.com/charlesvestal/fm1-x0x/issues/7) · 2026-10-09 · X0X pre-1.0 · Playing a bar four times meant entering it four times in the song menu, which cost time and screen space on long songs. "rather than having to enter x bars repeatedly" · *fixed in 1.0*
- [Skiff #12](https://github.com/illuminus5/skiff/issues/12) · 2026-10-16 · Skiff 1.2 · Blank entries between a track's patterns were skipped, so a track could not rest for part of the song. "add some mute phases of each of the tracks to the song" · *fixed in 1.2.1: an empty entry plays as a rest*
- [Skiff #28](https://github.com/illuminus5/skiff/issues/28) · 2026-10-20 · Skiff 1.3.3 · Rests only worked between two patterns, so starting late or ending early needed dummy empty patterns. "without the need of making empty patterns for that purpose" · *fixed in 1.4: REST on any entry with its own REPS*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Asked for song rows that set which channels play, with repeats, so tracks can come in one by one. "Add the option to play channels, so we can build up a song progressively." · *fixed in 1.4: sections set a slot or a rest per track*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · Wants an explicit empty pattern per track in a song step, so instruments can be added one at a time. "This makes building up a song with progressive addition of instruments easy"
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4–1.5 · Wants per-track rests extended into break and drop sections: keep the drums while dropping the bass, or silence everything for a bar. "makes drops, builds and breakdowns possible using the existing four-track architecture" · *no reply*
- [Sloop3 #50](https://github.com/isod89/sloop3-fm1/issues/50) · 2026-12-01 · Sloop 3.4.4 · A pattern in a song line could be muted only from the web UI, and the docs gave no hint; the workaround is an empty pattern. "My current workaounrd is to use an empty pattern" · *open; a community PR uses OCT- / OCT+*
- [LOOM-8 #1](https://github.com/charlesvestal/fm1-loom/issues/1) · 2026-10-21 · LOOM-8 ~0.6 · Wanted per-drum-voice mutes so that breaks and build-ups don't each use up a scene. "So it is possible to do buildups without wasting Scenes." · *changed: scenes can mute drum voices, and there are 32*

#### 1.B.3 Changing more than the notes between sections: sound, level, tempo and effects
**Recurs:** Frequent · 7 users · 10 threads · Skiff, Felucca, Sloop 3, LOOM-8, Optimist.
**Skiff:** Partly addressed: 2.0 lets an entry carry a sound that loads when the track reaches it ([Skiff #30](https://github.com/illuminus5/skiff/issues/30)); there is no per-entry level or fade, only the workaround of recording a LEVEL move into a copied pattern ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). Tempo per entry and song-level effect automation were not raised in Skiff.

- [Skiff #30](https://github.com/illuminus5/skiff/issues/30) · 2026-10-21 · Skiff 1.4 · Wanted engine or preset changes stored in the song, so instruments change between sections without being switched by hand during playback. "This way we could have instruments swap between verse and chorus for example." · *fixed in 2.0: an entry can carry a sound*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · To bring a track in quietly, the user first tried a REST, which broke chord follow, then copied the pattern and set every velocity to 1 by hand; asks for a fade. "I wasn't able to find a pattern-level volume override" · *workaround: record a LEVEL move into the copy*
- [Sloop3 #19](https://github.com/isod89/sloop3-fm1/issues/19) · 2026-11-18 · Sloop 3.4.0 · Sloop 2.8 kept a tempo per section, which allowed tempo changes within a song and four sketch slots; asks for the same in 3.x. "a doodle pad that can save 4 ideas, tempo and all" · *open, no reply*
- [LOOM-8 #41](https://github.com/charlesvestal/fm1-loom/issues/41) · 2026-11-23 · LOOM-8 0.18 · Building songs from scenes felt natural, but a filter sweep across an 8-bar intro meant copying many patterns and editing each one's effects. "using the scene as the basic unit of song building feels intuitive" · *fixed in 0.19: a MOD pattern per scene*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Would rather record effect moves along the song timeline than only inside patterns. "even more useful than automating inside the patterns" · *no reply*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · A cutoff change made during song playback was reset when the scene changed; the user expected scenes to hold notes and automation, not the sound. "I would expect scenes or pattern to store notes and recorded automation." · *declined: a scene stores the sound by design*
- [Felucca #51](https://github.com/hugelton/Felucca/issues/51) · 2026-10-05 · Felucca 0.9 · Auditioning presets while writing a song suddenly started a melody, because a preset also loaded a pattern. "it gets kind of jarring when youre in songwriting mode" · *changed in 1.0: presets no longer touch steps*

#### 1.B.4 Phrases longer than one pattern, and parts of different lengths
**Recurs:** Recurring · 3 users · 8 threads · Skiff, LOOM-8.
**Skiff:** Addressed: 2.0 CHAIN joins entries into one pattern, each part keeping its own LENGTH, DIV and SWING ([Skiff #44](https://github.com/illuminus5/skiff/issues/44)); 2.0.2 lets a note last up to 128 steps across chain parts ([Skiff #58](https://github.com/illuminus5/skiff/issues/58)); a single pattern stays at 64 steps ([Skiff #45](https://github.com/illuminus5/skiff/issues/45)); each track has its own LENGTH 1–64 (README › At a glance).

- [Skiff #44](https://github.com/illuminus5/skiff/issues/44) · 2026-10-24 · Skiff 1.4 · Asked to chain entries into one longer loop, with a visible border and the last entry's REPS repeating the block. "build pattern chains in the song sequencer for longer loops" · *fixed in 2.0: CHAIN*
- [Skiff #45](https://github.com/illuminus5/skiff/issues/45) · 2026-10-24 · Skiff 1.4 · Wanted 128- or 256-step patterns for long phrases, because chaining uses up song entries. "would save precious entries in song mode" · *changed in 2.0: answered with chains; patterns stay at 64 steps*
- [Skiff #58](https://github.com/illuminus5/skiff/issues/58) · 2026-10-25 · Skiff 2.0.1 · 2.0's note length stopped at 16 steps, so held notes in songs had to be retriggered. "Doesn't work well in songs with longer notes" · *fixed in 2.0.2*
- [LOOM-8 #25](https://github.com/charlesvestal/fm1-loom/issues/25) · 2026-11-11 · LOOM-8 0.15 · Could not find how to make 12-step patterns. Length is set per track, so a whole song in 12 needs it set on every track. "I would like to use a 12 notes one but can't find how to." · *explained, no change*
- [LOOM-8 #34](https://github.com/charlesvestal/fm1-loom/issues/34) · 2026-11-16 · LOOM-8 0.16 · Wanted each drum lane to have its own length; a jump trick moved all lanes at the same step. "all lanes are jumped at the same step regardless of drum track" · *declined (use another track)*

#### 1.B.5 Inserting, deleting and reorganising parts of an arrangement
**Recurs:** Recurring · 3 users · 4 threads · Felucca, Skiff.
**Skiff:** Partly addressed: 2.5 SHIFT + EDIT on SONG empties an entry at once, undoable with SAVE held (README › Patterns, lists and the song); inserting or deleting a measure and copying a whole track are open ([Skiff #79](https://github.com/illuminus5/skiff/issues/79)).

- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Deleting a section means going to SAVE page 5/5, because the SEQ-held CLEAR only clears the pattern; asks for a confirmed CLEAR SEC key in SONG. "no quick way to delete a SEC" · *no reply*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Could not find any way to insert a section between existing ones, and wonders whether only an obscure trick does it. "I don't see a way to INSERT a SEC in the existing arrangement" · *no reply*
- [Skiff #79](https://github.com/illuminus5/skiff/issues/79) · 2026-10-29 · Skiff 2.0.3 · Asked for one job menu (copy or clear a pattern or track, transpose, insert or delete a measure). The reply showed that most of these exist but are spread over different gestures and pages. "a job menu like the ones in classic Yamaha sequencers" · *partly existing; copy track and insert/delete measure open*
- Related requests: [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) a key that picks an empty slot when filling a section — see requests.md.

### 1.C Knowing where you are

#### 1.C.1 The song and save screens are hard to read
**Recurs:** Frequent · 8 users · 15 threads · Skiff, Sloop, Melodee, KARMA.
**Skiff:** Open in Skiff: a request for bigger text on SONG has no maintainer reply ([Skiff #117](https://github.com/illuminus5/skiff/issues/117)); screen-reader support is on the list as a release of its own ([Skiff #105](https://github.com/illuminus5/skiff/issues/105)). DESIGN.md rule 9 says colour is never the only cue (a track colour always comes with its number).

- [Skiff #117](https://github.com/illuminus5/skiff/issues/117) · 2026-11-10 · Skiff 2.5.1 · Asked for bigger text and a clearer layout on SONG. A fork author replied that his fork shows 8 entries at a time in a larger font instead of 16. "bigger font/presentation/readability on the SONG page" · *open, no reply*
- [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232#issuecomment-6543047280) · 2026-10-31 · Sloop ~2.8.4 · Sections A–D use the same colours as tracks 1–4, so a new user assumed they were linked; only later did she learn they are unrelated. "I thought they were associated" · *open*
- [Sloop #165](https://github.com/isod89/sloop-fm1/issues/165) · 2026-10-17 · Sloop 2.7 · The SONG screen ignored the user's theme for section colours. · *fixed: sections A–D now take the theme's track colours*
- [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232#issuecomment-6543047280) · 2026-10-31 · Sloop ~2.8.4 · On the hold-SAVE screen the first row reads like column titles, while the second says what the keys do. Three users ask for LOAD/SAVE labels and a cancel. "the UI of the hold SAVE screen could be reworked to be clearer" · *open*
- [Sloop #151](https://github.com/isod89/sloop-fm1/issues/151) · 2026-10-16 · Sloop 2.7 · The hint text on the save layer is cut off; the user suggests shorter wording so all hints fit. · *open, no reply*
- [Melodee #39](https://github.com/keremimo/melodee/issues/39) · 2026-10-13 · Melodee 1.3.1 · The SONG page puts its title on the left, while the other SEQ pages put it on the right. · *fixed for 1.4*
- [KARMA #2](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues/2) · 2026-11-13 · KARMA 3.1.1 · Blind testers found that the screen reader did not speak the song screen or the saved-songs list. "The ability to read the name within the song and songs menu is missing" · *fixed in 3.1.3*

#### 1.C.2 Unclear which pattern or section an edit goes into
**Recurs:** Frequent · 8 users · 8 threads · Skiff, Sloop, KARMA, Optimist.
**Skiff:** Partly addressed: 2.0.3 keeps an edit when the next entry names the pattern already playing ([Skiff #71](https://github.com/illuminus5/skiff/issues/71)). The 2.7 editor moves the track to a new entry and names the track, entry and pattern it edits ([Skiff #133](https://github.com/illuminus5/skiff/issues/133)). On the unit the edited entry shows only as a small header tag, which a user found hard to see ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · After a COPY it was unclear which pattern the SEQ pages were editing; the user later found the small header tag. "it was a bit confusing what I was currently editing." · *unchanged*
- [Skiff #133](https://github.com/illuminus5/skiff/issues/133) · 2026-11-13 · Skiff 2.6 (web editor) · In the editor's Song tab a click only selects an entry, so steps drawn after NEW on entry C were saved as a new pattern in entry A. A second user reported the same on YouTube. "Skiff creates an entry in A on its own" · *fixed in the 2.7 editor*
- [Skiff #71](https://github.com/illuminus5/skiff/issues/71) · 2026-10-27 · Skiff 2.0.2 · With the same pattern on two neighbouring entries, an edit was not heard when the song reached the second one, so what played did not match what had been edited. "The edits are not realized until the 2nd pattern is played once." · *fixed in 2.0.3*
- [KARMA #3](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues/3) · 2026-11-08 · KARMA 3.0.4 · Storing parts A–D made all four identical, because edits went into whichever part was playing; the maintainer agreed the model is confusing. "when saving one of them seems to override all four" · *fixed in 3.0.5*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · A sequence could be built "in memory" outside any pattern and had to be saved before a new one could be made, and edits did not update the pattern. The user wants to always be in a pattern. · *changed in 0.3: a CLONE/EMPTY prompt for new patterns*
- [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232#issuecomment-6566362859) · 2026-11-02 · Sloop ~2.8.4 · After power-on, or while stopped, Home shows section A although B, C or D is loaded, so A gets overwritten; one user lost a lot of work this way when starting out. "starting out, I lost so much work due to everything you pointed out" · *open*

#### 1.C.3 Parts are shown as letters and numbers that are hard to keep in your head
**Recurs:** Frequent · 7 users · 7 threads · Felucca, Skiff, h1.
**Skiff:** Partly addressed: 2.0 numbers a copy just after its original ([Skiff #34](https://github.com/illuminus5/skiff/issues/34)); pool tiles carry no track colour ([Skiff #164](https://github.com/illuminus5/skiff/issues/164), no reply). Entries are lettered A–P and patterns numbered 01–64, with no names for parts (README › Patterns, lists and the song).

- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4–1.5 · Sections show only project-slot letters. Asks for musical roles (INTRO, MAIN A/B, ENDING) so songs with several variations are easier to read. "Allow sections to have musical roles, not just project-slot names." · *no reply*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4–1.5 · Wants an optional compact list of song events (pattern, repeats, transition) alongside the timeline, for predictable editing. "Keep the current timeline, but optionally provide a compact list of song events" · *no reply*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Found the new song mode hard and wants a page listing the 16 parts, where one can be selected and its mutes edited; another user found the mode easy. "Song mode is welcome but not easy nor intuitive !" · *open*
- [Skiff #34](https://github.com/illuminus5/skiff/issues/34) · 2026-10-21 · Skiff 1.4 · A copy took the next number at the end of the pool (a copy of 05 might be 29), so the arrangement was hard to remember; two more users agreed. "way more natural to remember pattern 06 as a copy of pattern 05" · *changed in 2.0: the copy takes the first free number after its original*
- [Skiff #164](https://github.com/illuminus5/skiff/issues/164) · 2026-11-25 · Skiff 2.7 · Pool tiles on the unit and in the editor's Song tab are all grey, so while arranging you can't see which track a pattern belongs to. "making it impossible to tell visually which ones correspond to which tracks" · *open, no reply*
- Related requests: [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) a SONG page styled like the four-track HOME overview — see requests.md.

#### 1.C.4 Can't see how long parts are or where the song is
**Recurs:** Single · 1 user · 5 threads · Skiff.
**Skiff:** Partly addressed: 2.5 added BAR n OF m in the header while a song plays, the selected entry's bars on SONG (BARS 9-16), and a progress line notched at each entry ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). A REST still lasts as long as the pattern before it, and a song-time knob was noted as a bigger change (same thread).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · Following a tutorial that mixes 16- and 64-step patterns, a new user could not see an entry's length in steps or bars, so lining tracks up took mental arithmetic. "no direct way to see the length in steps (or bars)" · *fixed in 2.5: BARS on SONG's footer*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · A 1x REST lasts as long as the pattern before it (four bars after a 64-step pattern), not one bar, and nothing on screen says so. "It's especially ambiguous about the rest length." · *behaviour kept; 2.5's bar count includes it*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · HOME's position counter runs 1.1 to 4.4 and starts again. The user wanted a running bar count for the song and each block's starting bar. "It would be nice if there were a song-level continuous bar counter" · *fixed in 2.5: BAR n OF m*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · PRESETS and KNOB 1 both step through entries. With odd lengths such as 29 and 31 steps, lining up changes column by column is close to impossible, so one knob should move through song time instead. "PRESETS and KNOB1 knobs seem to do the same thing on the SONG page" · *open: noted as a bigger change*

### 1.D Playback and auditioning

#### 1.D.1 Can't hear a change without playing the song from the top
**Recurs:** Recurring · 4 users · 7 threads · Felucca, Sloop 3, Skiff.
**Skiff:** Partly addressed: 2.5 SHIFT + PLAY on SONG plays from the selected entry, with every track where its list is at that point ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). Looping a chosen stretch of the song was not raised in Skiff; SONG OFF loops each track's current entry (README › Patterns, lists and the song).

- [Felucca D#228](https://github.com/hugelton/Felucca/discussions/228) · 2026-10-10 · Felucca 1.5.1 · PLAY in song mode always starts from the beginning, which slows arranging. Asks for OCT+ to play from the start and PLAY to play from the selected section; repeated in D#261 for a change at bar 44. "having to play the arrangement from the beginning every time" · *no reply*
- [Sloop3 #27](https://github.com/isod89/sloop3-fm1/issues/27) · 2026-11-22 · Sloop 3.4.1 · Song playback always starts at line 1 and loops, so checking a change on line 11, and the transitions into it, means waiting through lines 1–9. "you have to wait for lines 1-9 to play before you can audition" · *open, no reply*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · The only restart was GLO + PLAY from the very beginning; there was no way to start partway through. "no way to start a song from a specific section" · *fixed in 2.5: SHIFT + PLAY*
- Related requests: [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) loop a section or a region of the song, with stored loop points and an on-screen loop bar — see requests.md.

#### 1.D.2 Restarting the song, or playing it once, is hard to find
**Recurs:** Recurring · 3 users · 4 threads · Skiff.
**Skiff:** Partly addressed: SONG ONCE (2.0) plays every list once from the top and stops ([Skiff #47](https://github.com/illuminus5/skiff/issues/47)). GLO + PLAY already restarted every track, but a heavy song user didn't know about it ([Skiff #88](https://github.com/illuminus5/skiff/issues/88)). START ALL inside the FX layer is noted for later ([Skiff #143](https://github.com/illuminus5/skiff/issues/143)).

- [Skiff #88](https://github.com/illuminus5/skiff/issues/88) · 2026-11-01 · Skiff 2.1.1 · With SONG ON, the user wanted one way to put every track back on its first entry instead of picking each; the existing GLO + PLAY was unknown to him. "without the need of selecting them individually" · *already existed*
- [Skiff #143](https://github.com/illuminus5/skiff/issues/143) · 2026-11-16 · Skiff 2.6 · After muting and looping parts in the FX layer, restarting every track means leaving FX for GLO; asks for START ALL next to the mute keys, with a +1 from another user. "today that means leaving FX for GLO" · *open: noted for a later version*
- [Skiff #47](https://github.com/illuminus5/skiff/issues/47) · 2026-10-24 · Skiff 1.4 · SONG only looped each track's list; wanted the song to play once from the top and stop when the last track ends. "let all the tracks stop at each's last entry" · *fixed in 2.0: SONG ONCE; a song loop point not addressed*

### 1.E Transitions and live switching

#### 1.E.1 Switching parts live, on the bar, without stopping
**Recurs:** Frequent · 7 users · 13 threads · Felucca, Melodee, Hortator, Sloop.
**Skiff:** Not raised in Skiff: PERFORM (hold ARP; SHIFT + ARP locks it) launches any track's entries and 16 scenes, staged for the track's loop end or the next bar, beat or step (README › Patterns, lists and the song; DESIGN.md › Controls).

- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4–1.0.5 · Wants to jump between sequences while playing, switching at the end of the phrase with no loading gap, ideally per track. "hopefully without loading between them and switching at the end of the phrase" · *no maintainer reply*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4–1.5 · Pressing a section during playback should queue it for the next bar or the end of the current section, triggered from the panel or MIDI. "more reliable live transitions without interrupting the groove" · *no reply*
- [Felucca D#150](https://github.com/hugelton/Felucca/discussions/150) · 2026-10-07 · Felucca 1.0.4–1.0.5 · Asks for a performance mode where white keys pick patterns and black keys mute single drums. "change patterns/mute individual drums live using the keys" · *no reply*
- [Felucca D#331](https://github.com/hugelton/Felucca/discussions/331) · 2026-11-17 · Felucca 1.8 · Wants live pattern switching synced to the bar. Another user's answer points to pre-programming it in SONG, which is not live. "switch patterns live synced to bars/beats would be brilliant" · *no maintainer reply*
- [Melodee D#124](https://github.com/keremimo/melodee/discussions/124) · 2026-11-07 · Melodee 1.6 · Each knob moves one track's pattern cursor, so changing the whole arrangement live goes track by track. Asks for column (scene) launch quantised to the loop end. "launching a column would be a more direct gesture" · *no reply*
- [Hortator #30](https://github.com/DeadActive/hortator/issues/30) · 2026-11-14 · Hortator ~0.26 · Asking for live variation, the user got as the closest answer: prepare pattern variations in advance and flip between them. · *open*
- [Sloop #35](https://github.com/isod89/sloop-fm1/issues/35) · 2026-10-06 · Sloop ~2.3 · Wanted a mixer screen to perform a whole arrangement alongside section selection, but missed the existing Mix layer because it shows only while a button is held. "it's hard to turn the knobs while holding the button" · *closed without comment*

#### 1.E.2 Pattern and section changes land wrong, and the screen doesn't say why
**Recurs:** Frequent · 8 users · 11 threads · Skiff, Sloop 3, X0X, h1, ELECTRO DRUM/SIX, stock FM-1.
**Skiff:** Addressed for the one Skiff report: since 1.4 every track moves on at its own pass end, and a track that cannot move shows PATTERNS FULL, STOP TO SAVE ([Skiff #29](https://github.com/illuminus5/skiff/issues/29)). A launch on LOOP, BAR or BEAT starts the new pattern from its first step (DESIGN.md › PERFORM layer and live switching).

- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3156912) · 2026-11-22 · ELECTRO DRUM/SIX · Asked by the developer, a user answers that on a chain or pattern change every track should restart at step 1 rather than carry on from its bar position. · *fixed: all voices restart on the one*
- [X0X #26](https://github.com/charlesvestal/fm1-x0x/issues/26) · 2026-10-19 · X0X 1.1 · On external clock, parts that switch pattern with the 909 part play one tick late and stay late until stop and start. · *fixed in 1.2.2*
- [Sloop3 #18](https://github.com/isod89/sloop3-fm1/issues/18#issuecomment-7024088626) · 2026-11-19 · Sloop 3.4.0 · Loading a pattern kept the current DIV, levels and tempo, and switching while playing knocked tracks with a different DIV off the downbeat. "Loading a pattern keeps some, if not all, params from current pattern." · *closed without comment*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3155838) · 2026-11-18 · ELECTRO DRUM 0.13 · OCT+ confirms a queued pattern change but gives no cue, and other firmwares use a different key as Enter. · *fixed in ELECTRO SIX 0.16: OCT+ blinks, position shown above the grid*
- [Sloop3 #24](https://github.com/isod89/sloop3-fm1/issues/24) · 2026-11-22 · Sloop 3.4.1 · Calls per-track patterns with their own sounds very powerful, but in song playback a track moving to a pattern on another engine drops its step 1. "incredibly powerful" · *open, no reply*
- [Skiff #29](https://github.com/illuminus5/skiff/issues/29) · 2026-10-20 · Skiff 1.3.1 · In SONG mode the drum track on channel 6 never moved to its next entry while every other track did, and the screen gave no reason. "ALL OTHER CHANNELS correctly responds to pattern changes and working." · *fixed in 1.4*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Layer mutes showed their message but changed nothing; the user later guessed that song mode was deciding what plays, which the screen never said. · *unknown*
- [KVR forum](https://www.kvraudio.com/forum/viewtopic.php?t=632127) · 2026-10-04 · stock firmware · A new user hears an unexplained one-step gap between chained patterns and asks which setting causes it. "there seems to be a gap/rest between my patterns"

#### 1.E.3 Song sections can't be switched from a MIDI controller, a pedal or another box
**Recurs:** Recurring · 4 users · 6 threads · Sloop, X0X, stock FM-1.
**Skiff:** Not raised in Skiff: MIDI REMOTE (2.2) lets CC 102–115 press the 14 buttons, and Program Change loads a track's preset (README › MIDI implementation). The docs do not describe switching song entries or scenes by Program Change.

- [Sloop #44](https://github.com/isod89/sloop-fm1/issues/44#issuecomment-6046047896) · 2026-10-07 · Sloop ~2.3 · While contributing a pad-controller mapping, the contributor proposes Program Change 0–3 to pick sections A–D the way SAVE + keys 1–4 do, as explicit commands rather than emulated presses. · *open in practice (PC/CC tests unstable)*
- [Sloop #235](https://github.com/isod89/sloop-fm1/issues/235) · 2026-11-01 · Sloop ~2.8.4 · A singing guitarist can start and stop by SysEx but cannot switch sections or mute tracks from foot pedals; asks for bar-quantised CC or PC. "hand's free operation via foot pedals is crucial" · *open, no reply*
- [X0X #56](https://github.com/charlesvestal/fm1-x0x/issues/56) · 2026-11-27 · X0X 1.3 · Wants X0X to follow a TR-8S's Program Change, so a set can run with no hand on the device. "With a map, X0X could follow a set with no hand on HOME." · *open: a simpler PC-to-pattern form accepted*
- [M-VAVE forum topic 39](https://forum.m-vave.com/topic/39) · 2026-10-26 · stock V16 · Asks whether edited sounds can be stored and recalled by Program Change from a master keyboard, so a set can be played without touching the FM-1 between songs. "without operating the FM-1 between songs" · *unknown*

#### 1.E.4 No fills or saved states for transitions between sections
**Recurs:** Single · 1 user · 6 threads · Felucca.
**Skiff:** Not raised in Skiff: the GLO layer has FILL, and PERFORM has 16 scenes and four throws that glide back (README › Features).

- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4–1.5 · Wants one-shot fill sections (FILL A to B) that play once and move on, so a verse-to-chorus change doesn't depend on a well-timed manual switch. "creates natural verse-to-chorus transitions without manually changing patterns at the right moment" · *no reply; conditional FILL steps came separately in 1.6*
- [Felucca D#73](https://github.com/hugelton/Felucca/discussions/73) · 2026-10-05 · Felucca 1.0 · Asks for macros and for macro states saved as scenes, for transitions and builds in a live set. "possibly save different macro states as scenes" · *partly: 1.4 MOMENTARY; saved scenes still open*
- [Felucca #55](https://github.com/hugelton/Felucca/issues/55) · 2026-10-05 · Felucca 1.0 · The same request filed in the issue tracker. · *on the list for a later version; closed*

### 1.F Recording a song and getting it out

#### 1.F.1 No easy way to get a finished song into a DAW as stems or MIDI
**Recurs:** Frequent · 10 users · 17 threads · Felucca, Sloop, Sloop 3, LOOM-8, Skiff.
**Skiff:** Open in Skiff: a MIDI file export from the editor is noted ([Skiff #63](https://github.com/illuminus5/skiff/issues/63)); since 2.2 every track's notes go out on its own MIDI channel (README › At a glance); USB audio out was declined ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)).

- [Felucca D#331](https://github.com/hugelton/Felucca/discussions/331) · 2026-11-17 · Felucca 1.8 · Wants easy stem export over a 4-channel USB interface. The community workaround is to solo each track and record one pass per track. "export stems easily by 4ch usb interface" · *no maintainer reply*
- [LOOM-8 #42](https://github.com/charlesvestal/fm1-loom/issues/42) · 2026-11-24 · LOOM-8 0.18 · Asked for stem export. The web export page now renders a song or a scene to a zip of the master plus eight track WAVs. · *fixed (a trailing second of silence by design)*
- [Sloop #222](https://github.com/isod89/sloop-fm1/issues/222), [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121), [Sloop #125](https://github.com/isod89/sloop-fm1/issues/125), [Sloop3 #37](https://github.com/isod89/sloop3-fm1/issues/37) · 2026-10-12 · Sloop 2.6–3.4 · Four users want each track on its own USB audio channel to record stems. Today's workaround is per-track MIDI out, or one soloed pass per track. · *on the maintainer's idea list*
- [Sloop #237](https://github.com/isod89/sloop-fm1/issues/237) · 2026-11-02 · Sloop ~2.8.4 · Wants one-click rendering of every track of every section as named loops; recording through USB audio into a DAW works but takes long. "which is fine, but also time consuming" · *open, no reply*
- [fm1-emu D#147](https://github.com/joakimeriksson/fm1-emu/discussions/147) · 2026-11-05 · Sloop 2.8 (in the emulator plugin) · Writes songs on the FM-1 while travelling and wants them in REAPER per track at home; moving the song across and routing tracks out separately were not obvious. "create songs, then bring it back home and record into the REAPER DAW" · *explained: export/import works; one stereo out, no MIDI out*
- [Virtual-FM-1 #1](https://github.com/jbschooley/Virtual-FM-1/issues/1) · 2026-10-11 · Felucca-based (simulator) · A developer is building an export from Felucca-family projects to Ableton as per-track MIDI; parsing each firmware's project format is the hard part. · *maintainer: fork and PR*
- [Skiff #63](https://github.com/illuminus5/skiff/issues/63) · 2026-10-26 · Skiff 2.0.1 · Uses Skiff as a sketchbook and wants the web editor to export a song as MIDI so it can be finished elsewhere. "I use Skiff as a sketchbook for rough ideas." · *open: MIDI export noted*

#### 1.F.2 Moving one song between devices or files without a full restore
**Recurs:** Recurring · 3 users · 11 threads · Felucca, Skiff, LOOM-8.
**Skiff:** Open in Skiff: there is no song or project export yet, and the editor's full backup is the only route ([Skiff #48](https://github.com/illuminus5/skiff/issues/48)).

- [Felucca D#70](https://github.com/hugelton/Felucca/discussions/70) · 2026-10-06 · Felucca 1.0.2 · Wants to bring back one song from a file instead of re-importing a backup that overwrites everything else; pinged again four days later. "bring back a song instead of having to reimport (and overwrite) everything else" · *fixed in 1.6: per-slot export/import in the web editor*
- [Felucca #34](https://github.com/hugelton/Felucca/issues/34#issuecomment-6000150167) · 2026-10-05 · Felucca 1.0 · The same user in the tracker: the backup was all-or-nothing (music, projects, presets, settings, samples). "reimport one song without reimporting (and overwriting) everything else" · *fixed in 1.6, web editor only*
- [Skiff #48](https://github.com/illuminus5/skiff/issues/48) · 2026-10-24 · Skiff 1.4/2.0 · Wants to export a song from an FM-1 and keep working on it on an SMK-37; only a whole-unit backup exists. "sketch an idea when out and about, and work on it on the SMK" · *open: kept as a request*
- [LOOM-8 #32](https://github.com/charlesvestal/fm1-loom/issues/32) · 2026-11-14 · LOOM-8 ~0.16 · Wants a phone app to load and save songs offline, because the web tools need a connection; the user then built one. "So one can load and save songs" · *closed after a third-party app*

#### 1.F.3 A live performance can't be turned into the song
**Recurs:** Recurring · 3 users · 6 threads · Melodee, Optimist, Sloop.
**Skiff:** Not raised in Skiff: TAKE keeps the last loop played on a track after the fact, and knob moves played live are recorded as automation (README › Features).

- [Melodee D#124](https://github.com/keremimo/melodee/discussions/124) · 2026-11-07 · Melodee 1.6 · Melodee already builds song sections from a jam log. The user asks that launched scenes be logged too, so a live performance becomes an arrangement with no extra steps. "Take jam would turn a live performance into an arrangement with no extra work" · *open*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · REC during song playback should record into whichever pattern is playing; chaining two patterns would then give an editable longer phrase. "that's a way to go beyond the 4 bars limit" · *not addressed in the reply*
- [Sloop #267](https://github.com/isod89/sloop-fm1/issues/267) · 2026-11-19 · Sloop 2.8.5 · Notes go out over MIDI, but section switches, mutes, punch-ins and CCs do not, so the arrangement as performed is lost in the DAW. "I'm missing the "live set" data that I played with" · *open, no reply*

### 1.G Saving, loading and losing songs

#### 1.G.1 A wrong press or a section switch replaces unsaved work, with no undo
**Recurs:** Frequent · 9 users · 10 threads · Sloop, Optimist.
**Skiff:** Not raised in Skiff: there is no pattern save to forget, because what a track has is kept as its pattern at every switch, and SAVE held undoes up to 6 steps (README › Patterns, lists and the song; README › Features). DESIGN.md rule 7 puts destructive actions behind a dialog with CANCEL as the default.

- [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232) · 2026-10-30 · Sloop 2.8.1–2.8.5 · Holding SAVE to save, a new user hit key 1 instead of key 5; section A loaded at once and the loop was gone. Two others did the same, and they disagree on a confirmation because live switching must stay instant. "It instantly loaded pattern A and that's it. Work lost." · *open, no reply*
- [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121#issuecomment-6188562400) · 2026-10-15 · Sloop 2.6 · The save and load keys sit so close that the user sometimes loads another bank instead of saving; asks for them to be moved apart and for multi-level undo. "Saving and loading being so close together , makes me sometimes mistake them" · *not answered*
- [Sloop #135](https://github.com/isod89/sloop-fm1/issues/135) · 2026-10-14 · Sloop 2.6 · Loading a pattern wipes the working one and UNDO cannot bring it back; two other users hit this often. "Right now loading a pattern erases the working one, and UNDO does not work." · *open: maintainer rebuilding save/load*
- [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232#issuecomment-6573463119) · 2026-11-02 · Sloop ~2.8.4 · Chaining to another section without saving first discards the edit, and keeping save and load straight across eight identical keys with no undo is draining. "it's getting mentally acrobatic to save and load the right tracks" · *open*
- [YouTube](https://www.youtube.com/watch?v=AYSbjTfbBkw) · 2026-10-13 · Sloop 2.6 · In a live-stream review a beat is built and then lost through one wrong press in the pattern menu. "lose it by pressing the wrong button in the pattern menu"
- [Optimist #234](https://github.com/w0ts/optimist/issues/234) · 2026-11-11 · Optimist 0.3 · Switching clips while playing made the drum pattern appear empty, which made live clip switching unusable. "This issue makes live clip switching with the Drum Machine practically unusable." · *fixed; edits not saved before a switch are still lost*

#### 1.G.2 Not knowing what is saved, or whether it survives power-off and updates
**Recurs:** Frequent · 6 users · 14 threads · Sloop, Felucca, Skiff, Groove OS, Jiant, various.
**Skiff:** Partly addressed: DESIGN.md rule 8 ("Never lose a jam", citing Sloop #20) brings the session back at power-on, and patterns are written at a quiet autosave (README › Patterns, lists and the song). A 2.6 report of saved projects coming back empty was closed without comment ([Skiff #148](https://github.com/illuminus5/skiff/issues/148)).

- [Sloop #20](https://github.com/isod89/sloop-fm1/issues/20) · 2026-10-06 · Sloop ~2.3 · A pattern saved without also saving the song was gone after a power cycle, and the user couldn't tell whether that was by design. "when you save a pattern without saving the song, the pattern is lost" · *closed without comment*
- [Felucca #319](https://github.com/hugelton/Felucca/issues/319) · 2026-11-02 · Felucca 1.8.0 · A loop saved to a section with SAVE + key looked saved but was gone at power-off; only a save on the separate SONG screen showed it was in RAM. "The section appears saved, but a save on the SONG screen reports SAVED (RAM)." · *fixed in 1.8.2 (flash chip support); the feedback side not discussed*
- [Skiff #148](https://github.com/illuminus5/skiff/issues/148) · 2026-11-16 · Skiff 2.6 · Saved projects came back empty after a restart or after loading another project, and NEW sometimes didn't ask for a name. "the name option is greyed out" · *closed without comment*
- [Synth Anatomy](https://synthanatomy.com/2026/10/groove-os-turns-the-m-vave-fm-1-into-an-8-track-groovebox.html) · 2026-10-10 · Groove OS · A commenter says the paid firmware with patterns and chains keeps nothing saved. "doesn't save anything"
- [Elektronauts #942](https://www.elektronauts.com/t/m-vave-fm-1/252170/942) · 2026-11-10 · Jiant · Recommends full-flash backups because an update can drop something your songs depend on: Jiant removed two song slots. "Jiant removed song slots 7 and 8"
- [Elektronauts #417](https://www.elektronauts.com/t/m-vave-fm-1/252170/417) · 2026-10-16 · various · Trying another firmware means first saving your work through each firmware's browser editor, or a flash backup, because switching loses it.
- [Felucca #344](https://github.com/hugelton/Felucca/issues/344) · 2026-12-02 · Felucca 1.8.3 · Phrases (how patterns are recalled) reload incomplete: chords cut to one note, automation lost, 32-step drums cut to 16; whole projects reload fine. "only the first 16 steps are actually loaded" · *open*

#### 1.G.3 Clearing a song, a slot or a failed take to start over
**Recurs:** Frequent · 6 users · 10 threads · Felucca, Skiff, Sloop, Hortator.
**Skiff:** Partly addressed: SAVE › PROJECT gained DELETE and NEW in 1.2.1 ([Skiff #6](https://github.com/illuminus5/skiff/issues/6)), SAVE › PATTERNS gained CLEAR, EMPTY and UNUSED in 2.0 ([Skiff #46](https://github.com/illuminus5/skiff/issues/46)), and 2.5 added CLEAR SONG and CLEAR TRACKS ([Skiff #95](https://github.com/illuminus5/skiff/issues/95)). There is still no group select or clear-all ([Skiff #46](https://github.com/illuminus5/skiff/issues/46)), and a request about clearing that asks for too many confirmations is noted ([Skiff #144](https://github.com/illuminus5/skiff/issues/144)).

- [Felucca #266](https://github.com/hugelton/Felucca/issues/266) · 2026-10-15 · Felucca 1.6.1 · No single action reset steps, sounds, song and automation for a fresh start; two other users agreed. "There is no way of clearing everything in one step" · *fixed in 1.8.0: CLEAR ALL*
- [Skiff #6](https://github.com/illuminus5/skiff/issues/6) · 2026-10-16 · Skiff 1.2 · SAVE's project page offered no way to erase a slot or start blank. "there is no way to completely erase a project slot" · *fixed in 1.2.1: DELETE and NEW*
- [Sloop #79](https://github.com/isod89/sloop-fm1/issues/79) · 2026-10-08 · Sloop 2.4.1 · Clearing only emptied the working loop: the saved slot still read USED and SONG still showed its old bars, which risked an accidental reload. "without the possibility of re-loading an older pattern accidentally" · *ERASE promised; workaround: save an empty project over it*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145505) · 2026-10-26 · Skiff 2.0.1 · Working through the Skiff online course, he can delete failed attempts only in the online editor and cannot work out how to do it on the device. · *no answer in thread*
- [Skiff #46](https://github.com/illuminus5/skiff/issues/46) · 2026-10-24 · Skiff 1.4 · Proposed context-aware pool actions, including group select and a confirmed clear-all. "CLR ALL - sometimes you just need to wipe it all." · *partly fixed in 2.0*
- [Hortator #21](https://github.com/DeadActive/hortator/issues/21) · 2026-11-03 · Hortator ~0.26 · Asks to clear one track or the whole sequence, and to shift either in time after recording without a click. · *open*

#### 1.G.4 A stray knob turn or key press creates scenes or switches project
**Recurs:** Recurring · 3 users · 7 threads · LOOM-8, FM1 Open.
**Skiff:** Not raised in Skiff for scenes or projects: on the unit a scene is stored with SAVE held + a key, and a plain key only recalls it (README › Patterns, lists and the song). DESIGN.md lists "a knob turn used as enter or confirm" among things to avoid. A related Skiff report, PRESETS changing a sound too easily while working on a song, is noted ([Skiff #152](https://github.com/illuminus5/skiff/issues/152)).

- [LOOM-8 #28](https://github.com/charlesvestal/fm1-loom/issues/28) · 2026-11-14 · LOOM-8 ~0.17 · One knob both switched and created scenes, so brushing it made several unwanted scenes. "It's rather easy to accidentally turn the Presets knob on the home screen" · *fixed in 0.18: turning only selects existing scenes*
- [Elektronauts #1266](https://www.elektronauts.com/t/m-vave-fm-1/252170/1266) · 2026-11-29 · LOOM-8 · Trying to audition a kick kept adding slots or scenes, leaving a pile of them and no idea what to do next; asks for a safeguard in a fresh project. "the whole scene/slot insertion makes the learning phase sort of a headache" · *declined: undo is the safeguard*
- [M-VAVE forum topic 19](https://forum.m-vave.com/topic/19) · 2026-10-24 · FM1 Open V14 · On HOME the PRESETS knob switches the whole project, which throws away unsaved song work after a stray turn. "when you accidentally turn that knob, you loose all you changes"

### 1.H Finding song features at all

#### 1.H.1 The song screen is hard to reach, or reached by inconsistent routes
**Recurs:** Frequent · 7 users · 8 threads · Sloop, Felucca, stock FM-1.
**Skiff:** Addressed: in Skiff, SONG is the last SEQ page and SEQ held is SEQ TOOLS on every page (DESIGN.md › SEQ › SONG, U2). DESIGN.md rule 6 ("LEDs tell the truth": the lit button is the current page) cites Sloop #33, and "a button whose meaning changes from screen to screen" is listed under things to avoid.

- [Sloop #33](https://github.com/isod89/sloop-fm1/issues/33) · 2026-10-06 · Sloop ~2.3 · Once SONG had been visited, tapping SEQ opened the full-screen SONG page and lit the SAVE LED, which looked like a hardware fault. "gives the impression of a hardware matrix or calibration glitch" · *closed without comment*
- [Sloop #33](https://github.com/isod89/sloop-fm1/issues/33#issuecomment-6022621717) · 2026-10-06 · Sloop ~2.3 · SAVE opens SONG from Home, the storage pages from anywhere else, and saves the arrangement when on SONG, while SEQ also reaches SONG; asks for one route. "suddenly lands on the full-screen `SONG` arranger instead of presets" · *no reply*
- [Sloop #107](https://github.com/isod89/sloop-fm1/issues/107) · 2026-10-11 · Sloop ~2.6 · The SEQ page counter shows three pages, but only two can be reached. "there is no step 3/3" · *open, no reply*
- [Sloop #149](https://github.com/isod89/sloop-fm1/issues/149) · 2026-10-16 · Sloop 2.7 · The third SEQ page duplicates the save menu reached from Home. "the third one is just a duplicate of the save menu" · *open, no reply*
- [Felucca D#153](https://github.com/hugelton/Felucca/discussions/153) · 2026-10-08 · Felucca 1.1.5 · The maintainer himself got lost in SEQ's seven pages, SONG among them, and SEQ held did different things on different pages. "The SEQ button now has seven pages, and even I get lost in them." · *changed in 1.4: SONG moved to GLO*
- [Felucca D#129](https://github.com/hugelton/Felucca/discussions/129) · 2026-10-08 · Felucca 1.1.5 · Trying a SEQ tool, the user held SEQ on HOME, which opened SONG instead, so nothing was generated. "On the HOME page, SEQ held opens SONG instead" · *1.4 made SEQ held open TOOLS everywhere*
- [Felucca D#153](https://github.com/hugelton/Felucca/discussions/153) · 2026-10-08 · Felucca 1.1.5 · Liked the proposed page regrouping, but finds moving through the patterns of a song awkward. "I find it a bit awkward to navigate through patterns in a song"
- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) · 2026-10-31 · stock V16 · The release notes describe an 8x8 arrangement view, but in SEQ he sees only one voice's 64 steps and cannot find how to open it. "No rows, no columns. Only 64 steps for one voice." · *no answer in thread*

#### 1.H.2 Manuals don't keep up, and users won't read one per firmware
**Recurs:** Recurring · 3 users · 7 threads · stock FM-1, LOOM-8, various.
**Skiff:** Not raised in Skiff: Skiff has Learn Skiff, the manual in chapters, each with a video showing every press (README, top). Other cases where a song feature existed but was not found are in 1.A.6 (PERFORM scenes), 1.B.2 (Sloop 3 song-line mute), 1.B.4 (LOOM-8 track length), 1.D.2 (GLO + PLAY), 1.E.1 (Sloop's Mix layer) and 1.G.3 (deleting takes on Skiff).

- [M-VAVE forum topic 124](https://forum.m-vave.com/topic/124) · 2026-11-25 · stock V16 · Only an outdated manual exists, and the release notes are a vague overview without the changed menus and key combinations. "It doesn't spell out the changes to menus/key combos." · *open; a community guide exists*
- [Elektronauts #1266](https://www.elektronauts.com/t/m-vave-fm-1/252170/1266) · 2026-11-29 · LOOM-8 · With so many FM-1 firmwares, reading each manual is unrealistic, so a firmware has to be learnable on the device. "There are too many firmwares for the FM-1 to be reading manuals" · *declined (developer points to the manual)*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3149698) · 2026-11-03 · groovebox firmwares · Keeps only synth firmwares because the groovebox ones are too fiddly on the device, and notes that many of the 150+ firmwares drop out for being unintuitive.

### 1.Z What this says about song building

- **Capacity is the wall users hit once song mode works.** Requests for more songs, sections or patterns come from almost every firmware, and maintainers decline them for flash or RAM ([Felucca D#214](https://github.com/hugelton/Felucca/discussions/214), [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2), [Sloop #175](https://github.com/isod89/sloop-fm1/issues/175), [Skiff #104](https://github.com/illuminus5/skiff/issues/104)). Users then spend list entries or slots on near-duplicates and workarounds ([Skiff #92](https://github.com/illuminus5/skiff/issues/92), [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140)).
- **Users do not agree on what the unit of a song is.** Users of whole-device sections ask for per-track patterns ([Sloop #142](https://github.com/isod89/sloop-fm1/issues/142), [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140)), while a user of Skiff's per-track lists asks for a section timeline ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). Several users call a scene or section that picks each track's pattern the intuitive unit ([LOOM-8 #41](https://github.com/charlesvestal/fm1-loom/issues/41), [Skiff #162](https://github.com/illuminus5/skiff/issues/162), [Optimist #142](https://github.com/w0ts/optimist/issues/142)), and Felucca's 1.4 sections came from such a request ([Felucca D#173](https://github.com/hugelton/Felucca/discussions/173)).
- **Work is lost where saving, loading and switching meet.** Side-by-side load and save keys, loads that act at once, and switches that drop unsaved edits produce the most distressed reports ([Sloop #232](https://github.com/isod89/sloop-fm1/issues/232), [Sloop #135](https://github.com/isod89/sloop-fm1/issues/135), [Optimist #234](https://github.com/w0ts/optimist/issues/234), [KARMA #3](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues/3)). No Skiff thread reports losing a part through a wrong load or a switch; Skiff's loss report concerns projects after a restart ([Skiff #148](https://github.com/illuminus5/skiff/issues/148)).
- **The edit-and-listen loop slows arranging.** Playback restarts from the top ([Felucca D#228](https://github.com/hugelton/Felucca/discussions/228), [Sloop3 #27](https://github.com/isod89/sloop3-fm1/issues/27)), parts can't be inserted or quickly deleted ([Felucca D#261](https://github.com/hugelton/Felucca/discussions/261), [Skiff #79](https://github.com/illuminus5/skiff/issues/79)), and the next part is made by copying and then cleaning up ([Sloop #252](https://github.com/isod89/sloop-fm1/issues/252), [Sloop #260](https://github.com/isod89/sloop-fm1/issues/260), [Skiff #33](https://github.com/illuminus5/skiff/issues/33)).
- **Users lose track of position and of what they are editing.** They can't see a part's length or the song's bar ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)), which pattern or section they are editing ([Skiff #133](https://github.com/illuminus5/skiff/issues/133), [Sloop #232](https://github.com/isod89/sloop-fm1/issues/232#issuecomment-6566362859), [KARMA #3](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues/3)), or which track a pattern belongs to ([Skiff #164](https://github.com/illuminus5/skiff/issues/164)). Parts appear only as letters and numbers ([Felucca D#200](https://github.com/hugelton/Felucca/discussions/200), [Skiff #34](https://github.com/illuminus5/skiff/issues/34)).
- **Song features often exist but are not found.** Examples are GLO + PLAY ([Skiff #88](https://github.com/illuminus5/skiff/issues/88)), PERFORM scenes ([Skiff #162](https://github.com/illuminus5/skiff/issues/162)), Sloop 3's song-line mute ([Sloop3 #50](https://github.com/isod89/sloop3-fm1/issues/50)), the V16 arrangement view ([M-VAVE forum topic 23](https://forum.m-vave.com/topic/23)) and a SONG page buried in SEQ ([Sloop #33](https://github.com/isod89/sloop-fm1/issues/33), [Felucca D#153](https://github.com/hugelton/Felucca/discussions/153)). Users say they will not read a manual for every firmware ([Elektronauts #1266](https://www.elektronauts.com/t/m-vave-fm-1/252170/1266)).
- **For many users, song and performance are one workflow.** They want to switch sections live on the bar ([Felucca D#200](https://github.com/hugelton/Felucca/discussions/200), [Melodee D#124](https://github.com/keremimo/melodee/discussions/124)), control them from pedals or another box ([Sloop #235](https://github.com/isod89/sloop-fm1/issues/235), [X0X #56](https://github.com/charlesvestal/fm1-x0x/issues/56)), and keep what they performed as the arrangement ([Melodee D#124](https://github.com/keremimo/melodee/discussions/124), [Sloop #267](https://github.com/isod89/sloop-fm1/issues/267)).
- **Skiff's own song requests came in two waves.** The first was editing requests from one heavy user (REST, NEW, COPY+, copy numbering, CHAIN, SONG ONCE), all shipped by 2.0 ([Skiff #28](https://github.com/illuminus5/skiff/issues/28), [Skiff #47](https://github.com/illuminus5/skiff/issues/47)). The second came from newer users and was about legibility and the per-track model; 2.5 answered length, bar count and start-from-entry, while the timeline and a bigger SONG font remain open ([Skiff #97](https://github.com/illuminus5/skiff/issues/97), [Skiff #117](https://github.com/illuminus5/skiff/issues/117)).

## 2. Saving, projects and lost work

**Synthesis.** Losing work, or not being sure it is safe, comes up on nearly every FM-1 firmware. The most widespread case is saves that fail outright: newer FM-1s carry a flash chip that several firmwares (and stock V16) could not write, so work stayed in RAM until power-off. Next come restarts that bring back the wrong state (sound settings or user presets replaced by factory ones, a stale session, deleted loops returning) and work stranded when trying another firmware or going back a version. Smaller groups cannot tell what is saved and where, want a whole idea (parts, sounds, FX) kept as one, hear background saves as glitches, or lose work to a browse, a crash or a too-easy wipe; loops lost in song and section save/load layers are covered under song building. Skiff has answered the largest items (the newer flash chip since 2.2, RESTORE LAST with a faster autosave since 2.0 under DESIGN.md rule 8, DELETE and NEW for projects, a 6-level undo and confirmation dialogs), while sampler mix settings lost on restart (#163), a DRUM-X browse changing another track's kit (#172) and crash recovery (#65) are open, and the autosave still writes only while the transport is stopped.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 2.1 | Saves fail outright | Frequent · 9 users · 9 threads | Melodee, Optimist, AMB-1, stock V16, LOOM-8 | Addressed |
| 2.2 | Sound settings and user sounds lost on restart | Frequent · 7 users · 7 threads | Skiff, Sloop, FMini-1 | Open in Skiff |
| 2.3 | Switching or updating firmware strands work | Frequent · 7 users · 11 threads | X0X, Hortator, LOOM-8, Felucca, Sloop 3, Skiff | Partly addressed |
| 2.4 | Music after power-off is missing or stale | Frequent · 7 users · 10 threads | Felucca, ChoralRoot, Skiff, h1, InfeKt | Partly addressed |
| 2.5 | A whole idea can't be kept as one | Recurring · 5 users · 4 threads | stock V16, Clipper | Not raised in Skiff |
| 2.6 | Background saving disturbs playback | Recurring · 4 users · 3 threads | LOOM-8, h1 | Not raised in Skiff |
| 2.7 | No clean start: delete, blank project, wipe | Recurring · 3 users · 4 threads | Skiff, FM1 Open, Felucca | Addressed |
| 2.8 | Unclear what is saved and whether it survives | Recurring · 3 users · 6 threads | Felucca, stock, FoMni-1 | Not raised in Skiff |
| 2.9 | Browsing a sound overwrites unsaved work | Recurring · 3 users · 4 threads | FM1 Open, LOOM-8, Skiff, InfeKt | Open in Skiff |
| 2.10 | Wipes too easy, undo not trusted | Occasional · 2 users · 3 threads | h1, Melodee | Addressed |
| 2.11 | A crash wipes or hides unsaved work | Occasional · 2 users · 2 threads | Skiff, Jiant | Open in Skiff |

### 2.1 Saves fail outright, often without saying why
**Recurs:** Frequent · 9 users · 9 threads · Melodee, Optimist, AMB-1, stock V16, LOOM-8.
**Skiff:** Addressed: 2.2 knows the newer UC25HQ80 flash chip; before 2.2 Skiff kept everything in RAM on such units (README › Install, "Saves gone after switching off"; [Skiff #96](https://github.com/illuminus5/skiff/issues/96)).

- [Melodee #110](https://github.com/keremimo/melodee/issues/110), [Optimist #261](https://github.com/w0ts/optimist/issues/261), [Optimist #283](https://github.com/w0ts/optimist/issues/283), [AMB-1 #10](https://github.com/charlesvestal/fm1-amb/issues/10) · 2026-11-02 · Melodee 1.4.5–1.5.1, Optimist v2/0.3, AMB-1 1.3 · On units with the newer flash chip, project and sound saves failed and settings were gone after a power cycle, so all work lived only in RAM; four users found out only when they tried to save. "Got my dream synth groovebox. Just can't save it yet." · *fixed in Melodee 1.6.0, Optimist 0.4 (and a v0.2.1 backport), AMB-1 1.3.1*
- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) (reply 152) · 2026-11-27 · stock V16 · After updating four units to V16, none would save presets or sequencer patterns or accept SysEx banks, and going back to V15 garbled the presets; two more users in the topic (and [topic 123](https://forum.m-vave.com/topic/123) and a [V16 test video](https://www.youtube.com/watch?v=Pd4Bm6JvtkU)) report save-failed messages. · *open*
- [LOOM-8 #38](https://github.com/charlesvestal/fm1-loom/issues/38) · 2026-11-22 · LOOM-8 0.17.1 · Every save failed with the same NOT SAVED FLASH ERROR message and no reason; the user noted songs had only ever lasted until the next firmware change. · *changed in 0.18: the message gives an error number; the user's saves then worked*
- [Melodee #132](https://github.com/keremimo/melodee/issues/132) · 2026-11-12 · Melodee nightly (1.6.x) · Saving the way another firmware does it (SAVE + OCT+ to save in place) gave SAVE ERROR; the user also found four project windows, one per instrument, confusing. "It also seems strange that there are 4 projects window, one for every instrument." · *fixed in a newer nightly*

### 2.2 Sound settings and user-sound choices don't survive a restart
**Recurs:** Frequent · 7 users · 7 threads · Skiff, Sloop, FMini-1.
**Skiff:** Open in Skiff ([Skiff #163](https://github.com/illuminus5/skiff/issues/163), no reply). DESIGN.md › Controls says EDIT › SAMPLES' per-sample LEVEL, REVERB and DELAY are kept with the sample slot once the page is left with the music stopped (MIX SAVED).

- [Skiff #163](https://github.com/illuminus5/skiff/issues/163) · 2026-11-25 · Skiff 2.7 · Per-sample LEVEL, REVERB and DELAY set on a sampler instrument were gone after a restart, even after the user instrument was saved. "None of the parameters are saved after restarting the FM1." · *open, no reply*
- [Sloop #255](https://github.com/isod89/sloop-fm1/issues/255) · 2026-11-09 · Sloop 2.8.5 · After a power cycle, tracks recorded with user presets came back showing factory presets; a second user adds that levels and wave type sometimes don't survive a reboot. "it reboots with factory presets selected" · *open, no reply*
- [Sloop #233](https://github.com/isod89/sloop-fm1/issues/233) · 2026-10-31 · Sloop 2.7.1–2.8.4 · After a restart a user preset plays correctly but shows the name of the factory preset it was built from; one click of PRESETS away and back loads that factory sound and the user preset is gone from the track. · *open, no reply*
- [FMini #30](https://github.com/ruppert/fmini-1/issues/30), [FMini #33](https://github.com/ruppert/fmini-1/issues/33), [FMini D#32](https://github.com/ruppert/fmini-1/discussions/32) · 2026-11-10 · FMini-1 2.5.0–2.5.12 · Mono/poly is stored per preset: one user set POLY and was dropped back to mono on the next preset, and others saved mono patches that came back poly. "the app seems to switch to "mono" mode immediately" · *fixed in 2.6.2 (the mode is saved); per preset by design*

### 2.3 Switching or updating firmware strands your work, and backups don't carry across
**Recurs:** Frequent · 7 users · 11 threads · X0X, Hortator, LOOM-8, Felucca, Sloop 3, Skiff.
**Skiff:** Partly addressed: an install writes only the firmware's part of the flash, so music survives updates ([Skiff #96](https://github.com/illuminus5/skiff/issues/96)); the 2.0 installer takes a complete backup first and converts older projects, and slots it can't read show OLD FORMAT (README › Install). Remains: 1.x shows projects saved by 2.0 as empty (README › Install), and the editor refusing a backup ([Skiff #77](https://github.com/illuminus5/skiff/issues/77)) was closed without comment.

- [X0X #11](https://github.com/charlesvestal/fm1-x0x/issues/11) · 2026-10-10 · X0X 1.0.x · Trying another firmware and coming back meant starting from scratch: X0X updates keep the project, but other firmwares write over the same memory. · *fixed in 1.0.9: a web backup page saves and restores the project as a file*
- [Hortator #17](https://github.com/DeadActive/hortator/issues/17) · 2026-11-02 · Hortator ~0.26 · Asked whether projects can be exported to a computer and imported back, for example over USB; LOOM-8 #32 asks the same. · *closed without a reply*
- [Felucca D#298](https://github.com/hugelton/Felucca/discussions/298) · 2026-10-23 · Felucca 1.6.1+ · Asked whether presets survive a switch to another firmware and back; another user answered with the web editor's complete backup, restored after reinstalling the same version.
- [Felucca D#229](https://github.com/hugelton/Felucca/discussions/229) · 2026-10-11 · Felucca 1.5.1 · After an elaborate sample-packing workflow, the user did not know whether the web-editor backup includes the user samples. · *no reply*
- [Felucca D#209](https://github.com/hugelton/Felucca/discussions/209) · 2026-10-13 · Felucca 1.6 (1.4 in D#162) · The maintainer warns that projects using newer features look like an empty slot on older firmware until saved over, and that 1.4 projects don't open on 1.1.5. "the slot shows as empty there until you save over it" · *changed: the editor warns when restoring such a backup onto older firmware*
- [Skiff #77](https://github.com/illuminus5/skiff/issues/77) · 2026-10-29 · Skiff 2.0.3 · The web editor would not restore a backup made earlier, calling it incomplete. "Error: Not a complete Felucca backup" · *closed the same day, no comment*
- [Sloop3 #20](https://github.com/isod89/sloop3-fm1/issues/20) · 2026-11-19 · Sloop 3.4.0 · Sloop 2.8 backups can't be brought into Sloop 3, and the user needs tracks from them. "I need some tracks from my old backups" · *open*
- [fm1buddy #116](https://github.com/konsumer/fm1buddy/issues/116) · 2026-11-27 · any firmware · A user backs up the FM-1's state before each firmware switch and asks to name and organise those saved states. · *declined: out of scope, manage files on a computer*

### 2.4 The music that comes back after power-off is missing or stale
**Recurs:** Frequent · 7 users · 10 threads · Felucca, ChoralRoot, Skiff, h1, InfeKt.
**Skiff:** Partly addressed: DESIGN.md rule 8 ("Never lose a jam", citing Felucca D#130 and Sloop #20) brings the session back at power-on with RESTORE LAST on by default; 2.0 writes the autosave 2 s after the last change, at most every 20 s, and within a second of a save or project load ([Skiff #51](https://github.com/illuminus5/skiff/issues/51)). Remains: it writes only while stopped with nothing sounding, so pulling the power before then loses the last edits (DESIGN.md › Patterns, "Kept by itself"); [Skiff #148](https://github.com/illuminus5/skiff/issues/148) (saved projects empty after a restart in 2.6) was closed the same day without comment.

- [Skiff #51](https://github.com/illuminus5/skiff/issues/51) · 2026-10-24 · Skiff 1.4 · With RESTORE LAST on, power-on brought back a state from some time before and recent pattern edits were gone; switching the setting off and on reloaded the same old state. "An older state from a while ago is restored, losing recent changes." · *fixed in 2.0: faster autosave; still only while stopped (stop, wait two seconds, then switch off)*
- [Felucca D#130](https://github.com/hugelton/Felucca/discussions/130) · 2026-10-07 · Felucca 1.0.5 · Wanted to switch on and carry on where he stopped without saving and loading by hand, as Sloop allows. "continue exactly where I left off, without having to manually save/load anything" · *fixed in 1.1.5: an autosave apart from the project slots, written when stopped and idle; the header shows RESTORED*
- [ChoralRoot #7](https://github.com/Quixotic7/ChoralRootFM1/issues/7) · 2026-10-13 · ChoralRoot 0.18 · Switching off lost everything, loops included; saving was manual (hold SAVE) because a write takes about 20 ms and could cause dropouts. "Right now if you switch off the fm1 you lose everything, even sequences." · *changed: hold SAVE stores everything; closed as solved*
- [ChoralRoot #80](https://github.com/Quixotic7/ChoralRootFM1/issues/80) · 2026-11-30 · ChoralRoot 0.46 (fork) · A fork writes the state a few seconds after playback stops (never while a loop plays or USB audio records), sets a restore point on SAVE held and reverts on OPT + SAVE held. "Autosave and a restore point." · *open: offered upstream as an option*
- [h1 #39](https://github.com/jakehandy/h1/issues/39) · 2026-11-20 · h1 0.2.2, then 0.3.1 · A layered live loop was gone after power-off; on 0.3.1 loops survived but step sequences sometimes didn't, with no visible pattern, and the layer count restarted at 1. "Definitely the recorded loop disappeared after powering down." · *fixed in 0.4.0: steps and layers had only been saved when nothing played*
- [h1 #71](https://github.com/jakehandy/h1/issues/71) · 2026-11-25 · h1 0.3.2 · A sequence deleted two updates earlier came back intact, even after other firmwares had been installed, while the layer view was empty; a second user saw saved layers play but vanish from the layer menu. "I just had a very very old sequence come back randomly." · *fixed in 0.4.0: old loop storage emptied; CLEAR ALL clears the layer view*
- [InfeKt #6](https://github.com/j0kerpack/InfeKt-FM1/issues/6) · 2026-11-24 · InfeKt 1.19.8 · After power-on the previous session had to be loaded by hand from SEQ › LAUNCHER › SAVE, and a loaded set forgot its MULTI setting. · *changed in 1.19.12: the last used sequence and its setting come back*

### 2.5 A whole idea (parts, sounds and effects) can't be kept as one
**Recurs:** Recurring · 5 users · 4 threads · stock V16, Clipper.
**Skiff:** Not raised in Skiff. A Skiff project keeps the sounds, the mix, each track's list, the song, the scenes and the FM6 patches (DESIGN.md › Patterns, lists and the song).

- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) (reply 104) · 2026-10-26 · stock V16 · Using V16 multitimbrally, he asks for stored Performances, each a set of voices and FX; three more users in the topic and a [sequencer.de post](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3144345) want a performance memory with key splits, since only the current voice setup exists. "Each Performance is combination of voices and FX." · *open*
- [Clipper #49](https://github.com/isod89/clipper-fm1/issues/49) · 2026-11-02 · Clipper 1.3 · Wants to keep a complete idea on the go, a sequence with its patch, or at least to save sequences at all, and isn't sure the feature exists. "Or am I blind and I just couldn't find it?" · *open*

### 2.6 Background saving makes the lights flicker or the audio drop
**Recurs:** Recurring · 4 users · 3 threads · LOOM-8, h1.
**Skiff:** Not raised in Skiff. Skiff writes its autosave only when the transport has been stopped for 2 s with nothing sounding (DESIGN.md › Patterns, "Kept by itself").

- [LOOM-8 #14](https://github.com/charlesvestal/fm1-loom/issues/14) · 2026-11-21 · LOOM-8 ~0.17 · Lights blinked as if the unit were cutting out; another user traced it to the autosave and advised turning AUTOSAVE off and saving by hand, and the maintainer explained each flash erase pauses the light refresh. "the Autosave feature causes a quick flicker." · *open; workaround AUTOSAVE off, shorter erases in progress*
- [h1 #64](https://github.com/jakehandy/h1/issues/64) · 2026-11-22 · h1 0.3.0 · A bad crackle when play starts and, in [h1 #58](https://github.com/jakehandy/h1/issues/58), short dropouts with LED flicker were both traced to flash erases stalling the audio. · *fixed in 0.3.1: erases a little at a time, only while nothing sounds*

### 2.7 There's no clean start: saves outlive reflashing, and deleting or starting blank is missing
**Recurs:** Recurring · 3 users · 4 threads · Skiff, FM1 Open, Felucca.
**Skiff:** Addressed: 1.2.1 added DELETE (it asks first) and NEW on an empty slot in SAVE › PROJECT ([Skiff #6](https://github.com/illuminus5/skiff/issues/6)); 2.5 added NEW on any slot, CLEAR SONG and CLEAR TRACKS (README › Features); saves outliving an install is on purpose ([Skiff #96](https://github.com/illuminus5/skiff/issues/96)).

- [Skiff #96](https://github.com/illuminus5/skiff/issues/96#issuecomment-6609892533) · 2026-11-03 · Skiff 2.1.1 · After flashing between firmwares the old saves were still there, and the only way the user found to start clean was deleting the saved files by hand. "the only solution was to manually erase the saved files" · *explained: installs keep the music on purpose; delete projects in SAVE › PROJECT or the editor*
- [fm1_open #13](https://github.com/m-vave/fm1_open/issues/13) · 2026-10-25 · FM1 Open V14 · Among smaller annoyances: no quick way to start an empty project. "There is no easy way to start new blank project" · *open*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · SAVE › PROJECT had no delete; asked for one with a confirmation as the lists fill up. · *fixed in 1.6: PROJECT ERASE on K2, confirmed*

### 2.8 It isn't clear what is saved, where, or whether it survives power-off
**Recurs:** Recurring · 3 users · 6 threads · Felucca, stock, FoMni-1.
**Skiff:** Not raised in Skiff. Skiff's patterns have no save of their own: a track's notes are kept as its pattern and written at the quiet autosave, and RESTORE LAST is on by default (README › Features, "Nothing to save"; DESIGN.md rule 8).

- [Felucca #320](https://github.com/hugelton/Felucca/issues/320#issuecomment-6634407465) · 2026-11-04 · Felucca 1.8.2-beta · A first-time owner saved a short sequence, power-cycled and thought it had failed; the manual showed it had survived through both the autosave and an explicit save, but two save paths plus an autosave did not explain themselves ([Felucca #16](https://github.com/hugelton/Felucca/issues/16) is similar). "the problem may be my understanding of what and where to save things"
- [Synth Anatomy](https://synthanatomy.com/2026/07/m-vave-fm-1-review-low-budget-pocket-fm-ynthesizer-with-iconic-sounds.html) · 2026-09-15 · stock V14/V15 · A commenter asks whether the 16 sequence slots survive switching off, since neither use nor docs make it clear; an [M-VAVE forum thread](https://forum.m-vave.com/topic/39) asks the same about edits.
- [FoMni #8](https://github.com/charlesvestal/fm1-fomni/issues/8) · 2026-11-14 · FoMni-1 · Auto-save meant any experiment overwrote the chords the user wanted to keep, though the unit also has a SAVE button. "It doesn't make sense to me to have auto-save when there's a save button" · *changed: saves only on SAVE; a dot shows unsaved changes; power-on returns to the last save*
- [FoMni #7](https://github.com/charlesvestal/fm1-fomni/issues/7) · 2026-11-13 · FoMni-1 · With one stored state and no list of saved sessions, the same user stopped changing settings for fear of losing what they had. "inhibited me from changing things" · *open*

### 2.9 Browsing a sound overwrites unsaved work
**Recurs:** Recurring · 3 users · 4 threads · FM1 Open, LOOM-8, Skiff, InfeKt.
**Skiff:** Open in Skiff ([Skiff #172](https://github.com/illuminus5/skiff/issues/172), no reply). In Skiff a project has one DRUM-X kit shared by every DRUM-X track, a kit preset loads the whole kit, and SAVE held brings the previous one back (README › Engines › DRUM-X). Accidental PRESETS turns over an edited sound on Skiff (#62, #152) are reported with the controls.

- [fm1_open #13](https://github.com/m-vave/fm1_open/issues/13) · 2026-10-25 · FM1 Open V14 · Called this the one major problem: turning PRESETS on the home page loads that preset at once, and the user lost a pattern this way while testing; on [LOOM-8 #28](https://github.com/charlesvestal/fm1-loom/issues/28) the same knob created scenes by accident. "This is really bad as it can lead to loss of unsaved work" · *open, no reply*
- [Skiff #172](https://github.com/illuminus5/skiff/issues/172) · 2026-11-29 · Skiff 2.7.2 · Stepping through DRUM-X presets on a second drum track replaced the first track's own kit with the preset just picked, for good. "I'd expect the second DRUM-X track to leave my "Own Kit" track alone" · *open, no reply*
- [InfeKt #9](https://github.com/j0kerpack/InfeKt-FM1/issues/9) · 2026-12-01 · InfeKt 1.19.43 · After tweaking, PRESETS answered "preset HOME ONLY"; the maintainer explains the block existed because an earlier version lost every tweak as soon as PRESETS turned. · *changed: the block is being removed now that browsing no longer drops tweaks*

### 2.10 Wiping everything is too easy, and undo can't be trusted
**Recurs:** Occasional · 2 users · 3 threads · h1, Melodee.
**Skiff:** Addressed: DESIGN.md rule 7 (citing Felucca D#91) puts destructive actions behind a dialog with CANCEL as the default or a hold the screen names, with undo where possible and CAN'T BE UNDONE where not; SAVE held undoes 6 levels across the tracks, with redo (README › Features).

- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · Holding the button a moment too long wiped everything; asked for a confirmation. "Clear ALL can happen by mistake holding too long, a confirmation would be nice" · *fixed in 0.3.1: hold REC, then tap it again to confirm*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · The same user asks for a safer way to reset sounds, such as pressing SAVE again to confirm. · *open*
- [Melodee #113](https://github.com/keremimo/melodee/issues/113) · 2026-11-03 · Melodee 1.6.1 · After undoing a captured hi-hat take, hats on steps shared with kicks kept playing but no longer showed in the step view; the user finds the single level of undo unreliable in general. "the undo feature is a bit unreliable and buggy in general" · *fixed in a nightly: undo removes all captured notes, with redo*

### 2.11 A crash wipes unsaved work, or seems to
**Recurs:** Occasional · 2 users · 2 threads · Skiff, Jiant.
**Skiff:** Open in Skiff ([Skiff #65](https://github.com/illuminus5/skiff/issues/65)): by design the session isn't restored after a crash and the screen says SESSION NOT RESTORED; the saved session stays until something changes, so touching nothing, waiting 30 s and power-cycling brings it back. The maintainer asked for crash details.

- [Skiff #65](https://github.com/illuminus5/skiff/issues/65) · 2026-10-26 · Skiff 2.0.1 · After two crashes in a row the unit restarted into a blank default project, so the work looked lost and the way back wasn't obvious. "reboots with everything reset to a default blank project afterwards" · *open*
- [Elektronauts #463](https://www.elektronauts.com/t/m-vave-fm-1/252170/463) · 2026-10-20 · Jiant · A crash wiped everything not yet saved; he took it as a reminder to save often. "Jiant crashed on mine losing all unsaved data"

## 3. Navigation and finding things

**Synthesis.** The most common navigation problem, across nearly every firmware, is not finding a setting that exists: it moved between versions, sits behind an unexpected button or hold, or the manual and the maintainer's answer still point to the old place (Melodee, Sloop 3, Clipper, Felucca, stock V16, Skiff). The second is depth: reaching a parameter takes many presses, forum users name "menu diving" as a reason to drop a firmware, and FM6 operator editing is the worst case on stock and early Felucca. Users also disagree about what a second press of a page button should do (next page, exit, or back to the first page), and they lose settings that are split across pages or layers, listed out of order, or numbered inconsistently. Pop-ups that close too soon or nag are a minor theme. Skiff has answered the structure part (SELECT pages through a family, every family reopens where you left it, n/m page numbers, a SHIFT map of the page's controls), while menu diving on HOME (Skiff #157), FM6 operator keys (#62) and two-page drum lanes (#87) are still open.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 3.1 | Can't find a setting or feature that exists | Frequent · 15 users · 22 threads | Felucca, Melodee, Sloop 3, Clipper, Skiff, stock, FM1 Open, Optimist, ChoralRoot, InfeKt | Partly addressed |
| 3.2 | Too many presses to reach a parameter; menu diving | Frequent · 11 users · 17 threads | Felucca, Melodee, LOOM-8, Jiant, Clipper, others, stock | Partly addressed |
| 3.3 | A page button doesn't land where users expect | Frequent · 6 users · 8 threads | Felucca, LOOM-8, ChoralRoot, h1, Sloop | Not raised in Skiff |
| 3.4 | Related settings scattered; page order and numbering illogical | Frequent · 6 users · 8 threads | Sloop, Sloop 3, h1, Felucca | Partly addressed |
| 3.5 | FM6 operator editing takes many pages | Recurring · 5 users · 9 threads | stock, Felucca | Partly addressed |
| 3.6 | Pop-ups vanish too soon or interrupt | Recurring · 3 users · 3 threads | stock, Felucca, Jiant | Not raised in Skiff |

### 3.1 Users can't find a setting or feature that already exists
**Recurs:** Frequent · 15 users · 22 threads · Felucca, Melodee, Sloop 3, Clipper, Skiff, stock, FM1 Open, Optimist, ChoralRoot, InfeKt.
**Skiff:** Partly addressed: the 2.7 README says where user drum kits live ([Skiff #124](https://github.com/illuminus5/skiff/issues/124)); holding HOME shows SHIFT's map of what every control does on the current page (DESIGN.md rules 2 and 4). Skiff users still miss existing features, e.g. the layer lock ([Skiff #42](https://github.com/illuminus5/skiff/issues/42)) and hold-SAVE undo ([Skiff #62](https://github.com/illuminus5/skiff/issues/62)).

- [Skiff #124](https://github.com/illuminus5/skiff/issues/124) · 2026-11-11 · Skiff 2.5.1 · After uploading a user drum kit, the user scrolled the drum sounds for it and took its absence for a bug; it lives on a DRUM track's first EDIT page. "Might make sense for this to be made clearer in the documentation." · *closed by the user; the 2.7 README says where user kits are*
- [Felucca D#18](https://github.com/hugelton/Felucca/discussions/18) · 2026-11-10 · Felucca 1.8.x · Following the maintainer's earlier answer (GLO > GLOBAL > CLK), the user could not find the clock setting; the 1.4 page reshuffle had moved it to HOME > CLOCK. "i dont see this setting when i push or hold [GLO]" · *found by the user*
- [Melodee #60](https://github.com/keremimo/melodee/issues/60) · 2026-10-16 · Melodee 1.4–1.5 · After 1.4 the four-track view no longer appeared at boot and tracks had to be added first, so users could not change sounds or find their tracks (also #61, #83, D#84); the manual no longer matched the UI. "no longer do what’s described in the manual" · *fixed in a nightly: the stage view is the default again*
- [Sloop3 #1](https://github.com/isod89/sloop3-fm1/issues/1) / [#5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.6–3.3.7 · Theme and key-light settings seemed to be gone; they had moved under a hold of HOME, and browsing settings through a hold felt wrong. "I feel weird navigating settings menu with a HOLD" · *3.4.0 brought the old menus back*
- [Clipper #28](https://github.com/isod89/clipper-fm1/issues/28) / [#60](https://github.com/isod89/clipper-fm1/issues/60) · 2026-10-28 · Clipper 1.2–1.3 · Two users could not find the LFO sync settings and MIDI learn, both said to be carried over from Sloop. "I can't find the Lfo sync settings like in Sloop." · *open*
- [M-VAVE forum, topic 23](https://forum.m-vave.com/topic/23) · 2026-11-30 · stock V16 · Spent a long time looking for the Preset Copy dialog named in the release notes; it sits in the second GLO menu, in Edit mode, page 2. "Maybe this will be helpful for others who are also a bit clueless" · *found by the user*
- [M-VAVE forum, topic 121](https://forum.m-vave.com/topic/121) · 2026-11-24 · FM1 Open V16 · Knows a setting exists to keep the button lights on, but cannot find it.
- [Optimist #134](https://github.com/w0ts/optimist/issues/134) · 2026-10-30 · Optimist 0.2 · Could not find per-note velocity in the piano roll (a card shown while holding a step), and asked for live keyboard velocity like Felucca's remappable SELECT. "On Felucca, one can remap the Select knob to alter Velocity in real time." · *fixed: hold OCT+ and turn SELECT*
- [ChoralRoot #4](https://github.com/Quixotic7/ChoralRootFM1/issues/4) · 2026-10-12 · ChoralRoot 0.18–0.2x · Behaviours three users asked for already existed behind settings they had not found: momentary chord extensions, and velocity/aftertouch under HOME > GLO > SELECT (also #20, #24). · *answered by pointing to existing settings*
- [InfeKt #8](https://github.com/j0kerpack/InfeKt-FM1/issues/8) · 2026-11-26 · InfeKt 1.19.8 · A long UX report asks for delay modes and envelope controls that, the maintainer replies, already exist but are hard to find in a beta UI with terse names. "it is just not easy to find yet" · *changed in 1.19.43: less menu diving, simpler access to sub-menus*

### 3.2 Reaching a parameter takes too many presses (menu diving)
**Recurs:** Frequent · 11 users · 17 threads · Felucca, Melodee, LOOM-8, Jiant, Clipper, others, stock.
**Skiff:** Partly addressed: SELECT steps through a family's pages and every family reopens the page it was left on (DESIGN.md rule 3; README › Controls). Open: [Skiff #157](https://github.com/illuminus5/skiff/issues/157) asks for SELECT on HOME to reach the track's sound pages and sends with one turn, to cut menu diving (noted for a later version).

- [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Cycling a mode's pages means pressing the same button again and again, the sequencer being the worst case; also wanted SELECT to scrub through steps from any menu. "having to hit the button over and over (looking at you sequencer)" · *fixed in 1.6: SELECT = PAGE*
- [Melodee D#23](https://github.com/keremimo/melodee/discussions/23) · 2026-10-10 · Melodee 1.0 · LFO and ENV need too much scrolling through submenus; suggested two rows of settings with a selector, and the waveform on HOME. "reduce the amount of scrolling through submenus"
- [LOOM-8 #48](https://github.com/charlesvestal/fm1-loom/issues/48) · 2026-11-28 · LOOM-8 0.19 · Drum voice levels are buried in the kit's EDIT pages, so bringing drums in live means switching to the drum track's EDIT view; proposed a kit sub-mixer under GLO. "it's a bit cumbersome to switch to the drum tracks EDIT view" · *declined: no flash or free knobs; levels stay on the kit's page and CCs*
- [Elektronauts #466](https://www.elektronauts.com/t/m-vave-fm-1/252170/466) · 2026-10-20 · Jiant · Sound design is deep and interesting but it is menu diving; wants it simplified (another post asks how jamming feels, given the many menus in demos). "it should be simplified, more focused"
- [Elektronauts #1060](https://www.elektronauts.com/t/m-vave-fm-1/252170/1060) · 2026-11-16 · Jiant · Replaced Jiant with a simpler firmware because of dropped voices and a cramped, overloaded UI; a reply calls it just on the usable side. "feeling very cramped and overloaded UI"
- [Elektronauts #610](https://www.elektronauts.com/t/m-vave-fm-1/252170/610) · 2026-10-28 · Clipper · After trying many firmwares, went back to Baud Girl because Clipper had too much menu diving. "There was too much menu diving"
- [Elektronauts #960](https://www.elektronauts.com/t/m-vave-fm-1/252170/960) · 2026-11-10 · various · Praises one firmware for being to the point; later switched from Melodee to a one-engine firmware because its UI is cleaner. "unlike a lot of the others which have too much menu diving"
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3144189) · 2026-10-23 · own firmware project · A firmware developer finds most synth adaptations over-engineered for the tiny controls and dropped his own synth firmware because it needed too much menu diving; a drum machine proved workable.
- [Hacker News](https://news.ycombinator.com/item?id=49994065) · c. 2026-10 · stock and custom firmwares in general · In a thread on reverse-engineering the FM-1, a commenter praises the panel's feel but singles out deep menus as the worst problem. "Menu-diving is the scourge of music technology"

### 3.3 A page button doesn't land where users expect (next page, exit, first page, or nowhere)
**Recurs:** Frequent · 6 users · 8 threads · Felucca, LOOM-8, ChoralRoot, h1, Sloop.
**Skiff:** Not raised in Skiff. Skiff today: a tap opens the button's family on the page you left, a second tap or SELECT goes to the next page, HOME goes home, and EDIT opens its pages from every page (README › Controls; DESIGN.md › Controls).

- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Each time he comes back to pick a new engine, SAVE opens on its USER page instead of PRESETS. "it opens straight to page 2/4 USER" · *changed in 1.5: engines two taps away*
- [LOOM-8 #44](https://github.com/charlesvestal/fm1-loom/issues/44) · 2026-11-25 · LOOM-8 0.18 · Wanted a repeated press of FX, ENV, LFO or EDIT to step through pages instead of turning SELECT, as most firmwares do; another user preferred the current return to the first page. "filter is 2 clicks of env away rather than click and turn" · *declined: buttons are also held for shortcuts; a press always lands on the first page*
- [LOOM-8 #50](https://github.com/charlesvestal/fm1-loom/issues/50) · 2026-12-01 · LOOM-8 0.20 · Pressing ENV, turning SELECT to the filter page and going back to the knobs is awkward one-handed while playing; asked for repeated presses to move through pages. "It's just a bit fiddly playing with one hand" · *open*
- [ChoralRoot #5](https://github.com/Quixotic7/ChoralRootFM1/issues/5) · 2026-10-13 · ChoralRoot 0.18 · A second EDIT press exits to HOME; since HOME already exits, it should step to the next EDIT page. "Please change it so Edit steps through the different Edit pages." · *open, "might consider"*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 · Leaving a menu to edit the sound means pressing that menu's button again, which he found awkward. "When you want to leave a menu you have to press it again"
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · Pressing EDIT outside HOME only lit the button and did nothing. · *fixed in 0.3.1: EDIT works from any settings page*
- [Sloop #150](https://github.com/isod89/sloop-fm1/issues/150) · 2026-10-16 · Sloop 2.7 · Switching to the drum preset while on SEQ shows a "DRUM TRACK" placeholder; the user must leave and re-enter SEQ to get the drum grid. "You have to exit out and change to SEQ again for it to work." · *open, no reply*

### 3.4 Related settings are scattered, and page order and numbering don't follow a logic
**Recurs:** Frequent · 6 users · 8 threads · Sloop, Sloop 3, h1, Felucca.
**Skiff:** Partly addressed: every page shows its position as n/m (DESIGN.md rule 2; page numbers added to FM6 and DRUM-X pages in 1.2.1, [Skiff #7](https://github.com/illuminus5/skiff/issues/7)), and GLO's MIXER, DELAY, REVERB, CHORUS and GLOBAL are one family (DESIGN.md rule 3). Where related settings sit was not raised in Skiff.

- [Sloop #176](https://github.com/isod89/sloop-fm1/issues/176) · 2026-10-18 · Sloop 2.7.1 · The delay seemed broken on every preset. It needed a send on FX page 1 and a mix on FX page 6, while the maintainer's explanation pointed to GLO. "btw no GLO was involved" · *closed as a setup issue*
- [Sloop #295](https://github.com/isod89/sloop-fm1/issues/295) · 2026-12-01 · Sloop 2.8.5 · The FX settings pages don't follow the order of the first page's sliders, and chorus rate and depth share the reverb page, so the user concluded chorus settings were missing. "This made me think the chorus settings were missing." · *open*
- [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.7 · Quantize % and step quantize live on different menu layers, and the grid doesn't match the chosen division. "The quantize% and step quantize really should be on the same page" · *closed without comment*
- [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.7 · EDIT mixes bank browsing into sound design for the current patch, and its page counter skips. "Pages on EDIT make no sense (goes from 2/5 to 3/6)." · *closed without comment*
- [h1 #80](https://github.com/jakehandy/h1/issues/80) · 2026-11-27 · h1 0.4.0 · Pages added in recent updates have no dot in the page indicator, and MIDI and SETUP sit in an odd order (another user suggested right after GLOBAL, reached by pressing GLO again). · *open*
- [Felucca D#223](https://github.com/hugelton/Felucca/discussions/223) · 2026-10-10 · Felucca 1.5.1 · Picking a parameter from a long flat list (automation, LFO and ENV destinations) is hard; asked for a grouped full-screen list with full names. "would be easier to find what youre looking for" · *open, no reply*

### 3.5 FM6 operator editing takes many pages, and the page isn't kept across operators
**Recurs:** Recurring · 5 users · 9 threads · stock, Felucca.
**Skiff:** Partly addressed: on FM6's OPERATOR and ALL OPS sheets PRESETS picks the operator and SELECT moves the knobs through the sheet, then on to the next page (DESIGN.md rule 3 and › EDIT › OPERATOR). Open: black keys OP1–OP6 to pick operators, as on stock ([Skiff #62](https://github.com/illuminus5/skiff/issues/62), noted).

- [Felucca D#79](https://github.com/hugelton/Felucca/discussions/79) · 2026-10-10 · Felucca 1.5.1 · Reaching an FM6 parameter needs up to 8 presses (about 5 on SAVE pages); wants SELECT to switch the selected operator's parameter banks. "accessing a parameter can require up to 8 button presses" · *open in thread*
- [Felucca D#76](https://github.com/hugelton/Felucca/discussions/76) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Wants per-operator editing as on stock; another user suggested key combos to jump to an operator and its frequency, envelope or mod page. "without having to click cycle through all the screens" · *fixed in 1.4: operator pages under EDIT, K1 picks the operator and keeps it across pages*
- [Elektronauts #142](https://www.elektronauts.com/t/m-vave-fm-1/252170/142) · 2026-08-18 · stock V15 · Hoped the V13 note about remembering page and operator would end a big frustration; on V15 the menus still don't stay on the same edit page across operators. "it doesn't stay on the same edit page across different operators" · *still open on V15*
- [Elektronauts #271](https://www.elektronauts.com/t/m-vave-fm-1/252170/271) · 2026-10-11 · stock · Programming is annoying: each operator has a six-page parameter list, and the operator envelopes are hard to keep in your head. "Every operator has one 6 pages deep list of synth parameters"

### 3.6 Pop-ups vanish before you act, or interrupt when not wanted
**Recurs:** Recurring · 3 users · 3 threads · stock, Felucca, Jiant.
**Skiff:** Not raised in Skiff. Skiff today: tapping ARP opens the ARP pages and holding it opens the PERFORM layer (DESIGN.md › Controls).

- [M-VAVE forum, topic 23](https://forum.m-vave.com/topic/23) · 2026-10-30 · stock V16 · The menu opened by the preset dial closes after about 3 s of inactivity, just as he reaches for SELECT; wants a longer or settable timeout. "with the current 3 seconds, it's always a bit stressful" · *open; the V16 notes list the auto-close as a feature*
- [Felucca D#297](https://github.com/hugelton/Felucca/discussions/297) · 2026-10-23 · Felucca 1.6.1+ · The ARP button toggles the arpeggiator, so changing its hold or mode means turning it off first, and the ARP window hides itself; wants hold on a single press. · *open, no reply*
- [Elektronauts #1066](https://www.elektronauts.com/t/m-vave-fm-1/252170/1066) · 2026-11-16 · Jiant · Using four of the six tracks brings up a recurring notice that tracks 5 and 6 are inactive. "nag screen telling 5&6 are inactive, very annoying"

## 4. Control meanings and mappings

**Synthesis.** The most-discussed control is SELECT: Felucca and Sloop users found the easiest encoder to reach spent on tempo, which they rarely change, and asked for it to turn pages; the same encoder caused accidental tempo changes, part of a wider pattern where a stray turn changes tempo, step length or, in Skiff, replaces an edited sound through PRESETS. Users of many firmwares say the same job sits on different knobs from screen to screen, that assignments ignore the printed labels, and that it is hard to tell which knob moves which on-screen value; several bugs had knobs edit something not on the screen at all (a layer leaking to the page underneath, a stale list, a wrong target), or a knob's reach (one drum or the whole kit, one instrument or the whole mix) was unclear. On forums the hardware itself (tiny, detented, cramped encoders that hide the screen) is a frequent complaint, and it drives requests to run the panel from an external controller. Skiff's rules answer much of this (one job per encoder, SELECT for pages with tempo behind GLO, knobs change only what is shown, a one-row K1–K4 legend, KNOB ACCEL, MIDI REMOTE), but a PRESETS lock (#152, #62), the same navigation knobs on every screen (#152) and a job for SELECT on HOME (#157) are open.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 4.1 | SELECT spent on tempo, or idle | Frequent · 11 users · 16 threads | Felucca, Sloop, Sloop 3, Skiff | Partly addressed |
| 4.2 | Physical controls small, fiddly and cramped | Frequent · 11 users · 12 threads | hardware (stock and every firmware) | Not raised in Skiff |
| 4.3 | The same job sits on different controls from screen to screen | Frequent · 9 users · 17 threads | Felucca, Melodee, Hortator, ChoralRoot, FM1 Open, Elixir, Skiff | Partly addressed |
| 4.4 | A knob changes something that isn't on the screen | Frequent · 9 users · 8 threads | Felucca, Melodee, X0X, h1, Optimist, fm1-dock | Addressed |
| 4.5 | The panel can't be driven from a bigger controller | Frequent · 8 users · 11 threads | Skiff, Sloop, Sloop 3, fm1-dock, fm1-emu, SMK-37 ports | Addressed |
| 4.6 | A stray turn changes tempo, sound or step length | Frequent · 8 users · 9 threads | Felucca, Hortator, Sloop, Skiff | Partly addressed |
| 4.7 | Unclear what a knob reaches (one drum or the kit, one instrument or the mix) | Frequent · 8 users · 7 threads | Sloop, Sloop 3, h1, X0X | Not raised in Skiff |
| 4.8 | Assignments ignore the printed labels | Frequent · 7 users · 12 threads | various, Jiant, Shrub, Bigorna, AMB-1 family, h1, stock | Partly addressed |
| 4.9 | Knobs skip, lag or need too many turns | Frequent · 7 users · 12 threads | Felucca, Sloop, Melodee, ChoralRoot | Partly addressed |
| 4.10 | Values run in an unexpected direction, order or wrap | Frequent · 6 users · 9 threads | Felucca, X0X, Sloop 3 | Not raised in Skiff |
| 4.11 | Can't tell which control moves which on-screen item | Frequent · 6 users · 8 threads | Felucca, stock, Elixir, FM1 Open, Skiff, InfeKt | Addressed |
| 4.12 | More parameters than four knobs | Recurring · 4 users · 7 threads | Optimist, FMini, Sloop, Skiff | Open in Skiff |

### 4.1 SELECT, the easiest encoder to reach, is spent on tempo or does nothing
**Recurs:** Frequent · 11 users · 16 threads · Felucca, Sloop, Sloop 3, Skiff.
**Skiff:** Partly addressed: SELECT turns a family's pages (and the MENU's tabs), stopping at the first and last, and tempo moves only with GLO held, BPM LOCK on by default (DESIGN.md rule 3, citing Felucca #58, D#84, D#128; README › Controls). Open: on HOME SELECT still has no job ([Skiff #157](https://github.com/illuminus5/skiff/issues/157), noted).

- [Skiff #157](https://github.com/illuminus5/skiff/issues/157) · 2026-11-18 · Skiff 2.7 · With BPM locked, SELECT has no job on HOME; suggested it scroll the selected track's sound pages and sends, saving presses while performing. "the "select" knob has no use on the home screen" · *noted for a later version*
- [Felucca D#79](https://github.com/hugelton/Felucca/discussions/79) · 2026-10-05 · Felucca 1.0.1 · SEQ already had six pages; wanted SELECT to step pages as on stock, with BPM left in GLOBAL, and later proposed sub-pages inside SEQ. · *shipped as an option in 1.6*
- [Felucca #44](https://github.com/hugelton/Felucca/issues/44) · 2026-10-05 · Felucca 1.0.1 · Asked for SELECT to travel through pages again, since BPM is also in GLO > GLOBAL, and for a double-click on a layer button to toggle its view instead of holding. "sequencer has gotten quite lengthy now with 6 pages" · *partly: FX latch in 1.0.2, double-tap lock by 1.0.3, SELECT option considered*
- [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Tempo is rarely changed, so SELECT should become a general navigation and editing control (menus, steps, presets, songs); others listed BPM / MENU / TRANS / STEP modes or wanted it assignable. "maybe SELECT could become a more general navigation/editing control" · *fixed in 1.6: MENU > CONTROL > SELECT = BPM / PAGE / MODW / VEL*
- [Felucca D#92](https://github.com/hugelton/Felucca/discussions/92) · 2026-10-06 · Felucca 1.0.2–1.0.3 · PRESETS did nothing on SEQ pages; asked to move the step cursor with it from the left hand instead of K1. "Presets dont do anything in seq" · *fixed in 1.0.4*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Rarely uses CHANCE but values RATCH; suggested ratchet on SELECT and tempo behind a GLO hold, since tempo rarely changes in a project. "Chance has been a pretty neglected function (for me, at least)." · *changed in 1.4: BPM on HOME > CLOCK, BPM LOCK*
- [Felucca D#188](https://github.com/hugelton/Felucca/discussions/188) · 2026-10-09 · Felucca 1.4–1.5 · SELECT only changed BPM, which is rarely needed; paging with it would beat clicking buttons. One user built it; another objected to bloat. "this would be a faster way than clicking the buttons multiple times" · *fixed in 1.6: SELECT = PAGE, tempo via GLO + SELECT*
- [Felucca D#259](https://github.com/hugelton/Felucca/discussions/259) · 2026-10-14 · Felucca 1.6 · With SELECT set to PAGE for parameter pages, the option MENU still pages with ALGORITHM. "make pages scrolling consistent with the parameter pages scrolling via SELECT knob" · *open, no reply*
- [Felucca D#263](https://github.com/hugelton/Felucca/discussions/263) · 2026-10-14 · Felucca 1.6 · Asked for SELECT to switch pages and BPM to move into a menu; the option already existed and had been missed. "I hadn't noticed the instructions for doing that." · *already in 1.6*
- [Sloop #80](https://github.com/isod89/sloop-fm1/issues/80) · 2026-10-08 · Sloop 2.4.1 · SELECT sometimes sets tempo while OCT up/down turn pages elsewhere; wants SELECT always on pages and tempo moved into SEL. "it's confusing that sometimes I have to use the Oct up and down" · *closed without comment*
- [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.7 · SELECT navigates in every menu, yet in the hold-SEL and hold-ARP layers it doesn't move the tempo, which confused him. "You can't still move the tempo in HOLD SEL and HOLD ARP"
- Related requests: [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) SELECT to pick the modulation slot, freeing K1 (*open*) — see requests.md

### 4.2 The physical controls are small, fiddly and cramped, and the hand hides the screen
**Recurs:** Frequent · 11 users · 12 threads · hardware (stock and every firmware).
**Skiff:** Not raised in Skiff (hardware). Skiff's MIDI REMOTE lets an external controller press the panel's buttons and turn its encoders (README › Menu).

- [Elektronauts #643](https://www.elektronauts.com/t/m-vave-fm-1/252170/643) · 2026-10-28 · hardware · The encoders are very small and the detents get in the way when automating; later, bigger caps magnified the wobble and the four left encoders sit too close to turn without touching (others: thin pegs won't satisfy, knobs feel cheap). "they're very small and I don't appreciate the detent when automating parameters"
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145087) · 2026-10-25 · hardware · Besides the tiny screen content, his hand always hides the display when using the left encoders; controls all on the right would handle better.
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145059) · 2026-10-25 · own firmware · Operation with the small knobs is fiddly and awful; the developer now plays his firmware on an iPad emulator, where buttons can carry their real functions as labels.
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3144940) · 2026-10-25 · general · Ergonomics and feel are very poor, if acceptable for size and price, and much of the firmware isn't ergonomic either.
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3152052) · 2026-11-09 · stock · Menu operation is fairly intuitive but extremely fiddly at this size (another post: you need pointy fingers).
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3158872) · 2026-11-28 · hardware · Impressed by the box, but the fiddly operation turns him off; wants to fit better knobs.
- [Synthtopia](https://www.synthtopia.com/content/2026/11/23/free-firmware-turns-m-vave-fm-1-into-an-elektron-monomachine-inspired-groovebox/) · 2026-11-24 · hardware · A commenter dismisses the knobs and keys as poor.
- [Elektronauts #10](https://www.elektronauts.com/t/m-vave-fm-1/252170/10) · 2026-06-19 · stock (pre-release) · An early reaction: the unit looks small and fiddly to operate.

### 4.3 The same job sits on different controls from screen to screen
**Recurs:** Frequent · 9 users · 17 threads · Felucca, Melodee, Hortator, ChoralRoot, FM1 Open, Elixir, Skiff.
**Skiff:** Partly addressed: DESIGN.md rule 3 gives each encoder one job everywhere (ALGORITHM the track; PRESETS the sound, the step cursor or the list pick; SELECT the page) and lists a button whose meaning changes from screen to screen under things to avoid; OCT− and OCT+ still act as cancel and confirm on action pages and in dialogs (DESIGN.md › Controls). Open: [Skiff #152](https://github.com/illuminus5/skiff/issues/152) asks for the same two knobs for up/down and left/right on every screen (noted).

- [Skiff #152](https://github.com/illuminus5/skiff/issues/152) · 2026-11-17 · Skiff 2.7 · Depending on the screen, moving around is done with SELECT, PRESETS, ALGORITHM or KNOB 1; asks for the same two knobs everywhere (a related thread notes PRESETS and KNOB 1 do the same on SONG). "up / down & left / right should always be the same two knobs" · *noted*
- [Felucca D#128](https://github.com/hugelton/Felucca/discussions/128) · 2026-10-07 · Felucca 1.0.5 · PRESETS and K1 both moved the step cursor on SEQ pages; proposed one SEQ editor where SELECT picks a parameter bank and K1–K4 edit it. "There is also some duplicated navigation in the current SEQ UI" · *folded into the 1.4 page reduction*
- [Hortator #9](https://github.com/DeadActive/hortator/issues/9) · 2026-10-25 · Hortator ~0.24 · On the Euclidean pages LEN sits on knobs 2–4 but FIL on knobs 1–3, so he keeps turning the wrong one. "I keep adjusting the wrong parameters as they swap knobs." · *open*
- [ChoralRoot #26](https://github.com/Quixotic7/ChoralRootFM1/issues/26) · 2026-10-18 · ChoralRoot 0.2x · Strum modes put rate, direction and range on K1–K3, Slop on K2–K4, with similar mismatches between the arp modes. "Things would be faster to learn if knob assignments were more consistent." · *fixed in 0.37*
- [M-VAVE forum, topic 19](https://forum.m-vave.com/topic/19) · 2026-10-20 · FM1 Open V14 · Level is K1 on Tracks, K3 on FX and K4 on Edit; step is K3 on HOME but K2 on SEQ BASIC. "That is very confusing."
- [Melodee #24](https://github.com/keremimo/melodee/issues/24) · 2026-10-10 · Melodee 1.0 · ENV page 1 maps each knob to a parameter, but later ENV, LFO and ARP pages switch to a scroll-the-cursor list despite having four or fewer parameters. · *fixed in 1.1*
- [Melodee #39](https://github.com/keremimo/melodee/issues/39) · 2026-10-13 · Melodee 1.0–1.3.1 · Some option values cycle silently in place while others open a large picker that hides the neighbouring parameters. · *slated for 1.4*
- [Melodee #24](https://github.com/keremimo/melodee/issues/24) · 2026-10-10 · Melodee 1.0–1.5 · In the sequencer OCT− and OCT+ act as Back and Menu, so changing octave means leaving to HOME; users suggested short vs long press or GLO + OCT (also D#84). "This makes it impossible to change octaves directly while playing/sequencing." · *declined: would break two-handed navigation; to be offered as an option*
- [Melodee D#30](https://github.com/keremimo/melodee/discussions/30) · 2026-10-11 · Melodee 1.1–1.2 · After UI changes it took about five minutes to find how to change a track's sound, knobs seemed to change direction, K2 suddenly scrolled in saving, and SELECT no longer selected. "the basic functions need to retain ease of use" · *maintainer asked how it feels now*
- [Elektronauts #897](https://www.elektronauts.com/t/m-vave-fm-1/252170/897) · 2026-11-08 · Elixir · The Elixir developer listed what he was fixing: inconsistently named knobs, knob order and menus, with repeated presses of one button opening different sub-menus or modes. "inconsistently named knobs, knob order, menus, etc." · *menus reworked in the next release*

### 4.4 A knob changes something that isn't on the screen
**Recurs:** Frequent · 9 users · 8 threads · Felucca, Melodee, X0X, h1, Optimist, fm1-dock.
**Skiff:** Addressed: DESIGN.md rule 5, knobs change only what is on the screen, and a turn made while a layer opens or closes is ignored (citing Felucca #39, #102).

- [Felucca #39](https://github.com/hugelton/Felucca/issues/39) · 2026-10-05 · Felucca 1.0 · Knob turns in the FX hold layer also landed on the ARP page underneath, even switching the arpeggiator on. · *fixed in 1.0.2; the root cause was found in #102*
- [Felucca #102](https://github.com/hugelton/Felucca/issues/102) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Holding FX and turning KNOB 1 also changed KNOB 1 on HOME; two more users confirmed the leak in every layer, in the double-click lock, and for ALGORITHM. "the knobs are affecting the main page and the submenus at the same time" · *fixed in 1.0.3.1, with tests for every layer and knob*
- [Melodee #10](https://github.com/keremimo/melodee/issues/10) · 2026-10-06 · Melodee 1.1–1.2 · While FX was held for punch-in, knobs also changed the preset's HOME parameters (knob 4 inverted); holding FX while turning and punching is hard, so two users asked for an FX latch as in Felucca (also #7). "kinda hard to hold and adjust knobs + punching the stuff" · *fixed: a double press keeps FX open, leak fixed*
- [X0X #54](https://github.com/charlesvestal/fm1-x0x/issues/54) · 2026-11-14 · X0X 1.2.2 · With the SEL list open, picking another drum voice with a black key changed the header, but the rows still showed and edited the old voice. "a track to be edited by mistake without any visible sign" · *fixed on main*
- [h1 #38](https://github.com/jakehandy/h1/issues/38) · 2026-11-20 · h1 0.2.2 · Adjusting the selected instrument's level also changed other instruments' layers, and MASTER's catch behaviour briefly jumped global levels. · *fixed in 0.3.0*
- [Optimist #87](https://github.com/w0ts/optimist/issues/87) · 2026-10-27 · Optimist 0.2 (custom build) · With track 4 made a synth, its HOME level control still pointed at the absent drum track. · *fixed*
- [fm1-dock #156](https://github.com/joakimeriksson/fm1-dock/issues/156) · 2026-12-01 · fm1-dock 1.0.x · In the FM6 module on a real unit, K1–K4 edit wrong parameters or nothing, while the emulator works. "Knobs K1-K4 either change wrong parameters or don't work at all" · *open*

### 4.5 The panel can't be driven from a bigger controller
**Recurs:** Frequent · 8 users · 11 threads · Skiff, Sloop, Sloop 3, fm1-dock, fm1-emu, SMK-37 ports.
**Skiff:** Addressed: 2.2 added MENU › MIDI › REMOTE, where CC 102–115 press the 14 buttons including holds and layers, and 2.5 added CCs that turn KNOB 1–4, ALGORITHM, PRESETS and SELECT ([Skiff #90](https://github.com/illuminus5/skiff/issues/90); README › Menu). The SMK-37 mapping points were not raised in Skiff.

- [Skiff #90](https://github.com/illuminus5/skiff/issues/90) · 2026-11-02 · Skiff 2.1.1 · With the FM-1 across the room in a hardware rig, no controller could arm REC or navigate the unit, so REC had to be hit on a bar line with both hands on the keys; a follow-up asked for the knobs too. "nothing can press REC — or any panel button — from a controller" · *fixed in 2.2 (buttons) and 2.5 (knobs)*
- [Sloop #118](https://github.com/isod89/sloop-fm1/issues/118) / [#223](https://github.com/isod89/sloop-fm1/issues/223) · 2026-10-11 · Sloop 2.6–2.8.1 · Wants all 14 buttons and 7 encoders on CCs to navigate the unit from a Launchkey, since MIDI learn covers only some parameters. "instead of using the little cramped knobs on the device itself" · *remote buttons added in 2.7; knobs still open*
- [Sloop3 #35](https://github.com/isod89/sloop3-fm1/issues/35) · 2026-11-25 · Sloop 3.4.x · External knobs should act as the seven encoders and follow whatever each does on the current page, extending the FM-1's limited panel. "a synthesizer with an expandable, context-aware external control surface" · *open*
- [fm1-dock #149](https://github.com/joakimeriksson/fm1-dock/issues/149) · 2026-11-12 · fm1-dock 0.9–1.0 on SMK-37 · The SMK-37's extra keys send notes that don't match the FM-1 region, and OCT+ and OCT− transpose them in some modules but not others (also #77). "OCT+ and OCT- affect the extra keys differently on each firmware" · *open, partly improved*
- [Elektronauts #575](https://www.elektronauts.com/t/m-vave-fm-1/252170/575) · 2026-10-27 · SMK-37 ports · Ports keep the four-parameter FM-1 screen, so the keyboard's extra knobs and faders don't match it, and each port puts volume somewhere else. "now the knobs and faders don't match with what's on screen"
- Related requests: [fm1-emu #148](https://github.com/joakimeriksson/fm1-emu/issues/148) map a bigger keyboard controller's keys, pads and knobs to the FM-1 panel, held layer buttons included, for the same workflow as the hardware (*mapping in a PR*) — see requests.md

### 4.6 A stray turn changes tempo, the sound or step length
**Recurs:** Frequent · 8 users · 9 threads · Felucca, Hortator, Sloop, Skiff.
**Skiff:** Partly addressed: tempo moves only while GLO is held (DESIGN.md rule 3, citing Felucca #58), and a sound load can be undone by holding SAVE (DESIGN.md › UNDO in detail). Open: a lock or confirm step for PRESETS ([Skiff #152](https://github.com/illuminus5/skiff/issues/152), noted; [Skiff #62](https://github.com/illuminus5/skiff/issues/62), open).

- [Skiff #62](https://github.com/illuminus5/skiff/issues/62) · 2026-10-26 · Skiff 2.0.1 · On FM6's operator pages PRESETS picks the operator, but elsewhere the same knob changes the preset and throws away the edited sound, so users try not to touch it; asked for black keys OP1–OP6 as on stock. "can accidentally change the preset and discard the currently edited sound" · *open; tip: hold SAVE to undo an accidental preset change, which the user didn't know*
- [Skiff #152](https://github.com/illuminus5/skiff/issues/152) · 2026-11-17 · Skiff 2.7 · While working on a song, PRESETS changes the track's sound far too easily; wants a lock, or a second press first. Another user agreed strongly: unsaved changes to the sound are lost. "when I work on a song, changing instruments is too easy." · *noted*
- [Felucca #58](https://github.com/hugelton/Felucca/issues/58) · 2026-10-05 · Felucca 1.0.x · SELECT changed BPM on normal pages, so tempo got changed by accident while doing other things; suggested requiring a modifier. "It’s quite easy to accidentally turn the SELECT knob and change the tempo" · *fixed in 1.0.2: BPM LOCK, tempo via GLO + SELECT*
- [Hortator #21](https://github.com/DeadActive/hortator/issues/21) · 2026-11-03 · Hortator ~0.26 · SELECT on HOME sets the tempo and gets turned by accident a lot; asked for an option to disable it (another user said the same in #28). "it happens a lot by accident" · *open*
- [Sloop #80](https://github.com/isod89/sloop-fm1/issues/80) · 2026-10-08 · Sloop 2.4.1 · Track step length is too prominent on HOME and easy to change; HOME could hold performance controls instead. "Track step length feels too easy to change"
- [Sloop #213](https://github.com/isod89/sloop-fm1/issues/213) · 2026-10-26 · Sloop ~2.8.1 · A fast turn of PRESETS switches the arpeggiator on. · *open, no reply*

### 4.7 It's unclear what a knob reaches: one drum or the whole kit, one instrument or the whole mix
**Recurs:** Frequent · 8 users · 7 threads · Sloop, Sloop 3, h1, X0X.
**Skiff:** Not raised in Skiff. Skiff today: each drum lane has its own LEVEL beside TUNE and DECAY on EDIT › LANES, and LEVEL and PAN on LANE MIX (README › Engines); MENU › AUDIO › USB LEVEL sets USB audio to follow MASTER or stay at full level (README › Menu).

- [Sloop #169](https://github.com/isod89/sloop-fm1/issues/169) · 2026-10-17 · Sloop 2.7 · On the drum SOUND page KNOB 1 picks a drum and tune and decay act on it alone, but the level knob moves the whole kit; a second user also needs per-drum level to balance a kit. "It's confusing next to the per-drum tune and decay on the same page." · *open, no reply*
- [Sloop3 #25](https://github.com/isod89/sloop3-fm1/issues/25) · 2026-11-22 · Sloop 3.4.1 · Same in Sloop 3 (two users); the per-sound page is three SEQ presses from HOME. · *open*
- [h1 #61](https://github.com/jakehandy/h1/issues/61) · 2026-11-21 · h1 0.3.0 · FX look per instrument, yet edits change every recorded lane, most visibly when switching instruments; users proposed per-instrument sends with delay time and tone marked global. "I think the current implementation of FX is a bit confusing." · *changed in 0.4.0: an FX ALL option; per-layer sends open*
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · In layers mode, loading a preset replaced the FX on every layer; asked for an option or per-layer sends. · *fixed in 0.4.0*
- [X0X #12](https://github.com/charlesvestal/fm1-x0x/issues/12) · 2026-10-11 · X0X 1.0.x · Turning MASTER down to mute the speaker also muted USB audio, so recording meant two speakers playing at once. · *fixed in 1.0.6: USB AUDIO = FULL*

### 4.8 Button and encoder assignments ignore the printed labels
**Recurs:** Frequent · 7 users · 12 threads · various, Jiant, Shrub, Bigorna, AMB-1 family, h1, stock.
**Skiff:** Partly addressed: the screen calls the SEL button SEL, as printed, since 1.2.1 ([Skiff #8](https://github.com/illuminus5/skiff/issues/8)); ALGORITHM selects the track on every page and PRESETS the sound (DESIGN.md rule 3). The wider complaint was not raised in Skiff.

- [Elektronauts #649](https://www.elektronauts.com/t/m-vave-fm-1/252170/649) · 2026-10-29 · custom firmwares · Hasn't found an OS that is ergonomic, doesn't cram parameters onto one screen and respects the printed button labels, so the FM-1 stays in a drawer. "doesn't ignore the button labels"
- [Elektronauts #651](https://www.elektronauts.com/t/m-vave-fm-1/252170/651) · 2026-10-29 · general · Agrees; would love dedicated Shift, Duplicate and Clear functions, and got used to Jiant only with time. "Some of the button choices don't make that much sense"
- [Elektronauts #1326](https://www.elektronauts.com/t/m-vave-fm-1/252170/1326) · 2026-12-03 · Shrub vs others · Shrub can get complicated, but its few shortcuts use the FM-1's labels logically, unlike some other firmwares. "Some CFW devs don't respect the button names at all."
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3160898) · 2026-12-03 · many firmwares vs stock V16 · Most firmwares are immature with odd encoder and button assignments; a few are coherent, and stock V16 works with everything matching the printed labels.
- [Elektronauts #473](https://www.elektronauts.com/t/m-vave-fm-1/252170/473) · 2026-10-21 · custom firmwares · Hopes developers unify button and knob roles across firmwares where it makes sense and use the tiny screen better; later notes most already follow a Felucca-style layout. "many look gorgeous and slick but are unreadable"
- [Elektronauts #525](https://www.elektronauts.com/t/m-vave-fm-1/252170/525) · 2026-10-23 · Bigorna · Easy to read, but the button and knob assignments are so odd that you must read the manual first (another forum user agrees). "you have to read the manual first"
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3143264) · 2026-10-21 · AMB-1 family · Impressive for a moment, but a confusing UI with too few ways to intervene and no clear UX.
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · In passing, flagged as subjective: the roles of PRESETS and ALGORITHM seem swapped.
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 · The left encoders' functions seem inverted from what their labels suggest. "PRESETS and ALGORITHM functions seems inverted to me."

### 4.9 Knobs skip, lag, or need too many turns to reach a value
**Recurs:** Frequent · 7 users · 12 threads · Felucca, Sloop, Melodee, ChoralRoot.
**Skiff:** Partly addressed: MENU › CONTROL › KNOB ACCEL moves 2–4 steps a click on a fast turn of a wide value, up to 8, and every click of a fast turn counts either way (README › Menu); envelope times can be set as note values with ENV SYNC (README › Features). KNOB ACCEL is only OFF or ON, not the speed choices asked in Felucca #126.

- [Felucca #23](https://github.com/hugelton/Felucca/issues/23) · 2026-10-04 · Felucca 0.9 · Knobs sometimes didn't respond, or responded too much, when changing parameters; another user confirmed (a third reported inaccurate response in #40). · *fixed in 1.0: encoder reading reworked*
- [Felucca #52](https://github.com/hugelton/Felucca/issues/52) · 2026-10-05 · Felucca 1.0 · There was no knob acceleration, so sweeping wide ranges was slow. "the values don’t changed faster when the turning of the knob is sped up" · *1.0.2: MENU > KNOB ACCEL, off by default*
- [Felucca #126](https://github.com/hugelton/Felucca/issues/126) · 2026-10-07 · Felucca 1.0.3 · A very fast twist with acceleration on changed the value only slightly instead of by about 40; another user confirmed. "changed the value just a little bit." · *fixed in 1.1.5: every click counts, up to 8 steps a click*
- [Felucca #126](https://github.com/hugelton/Felucca/issues/126#issuecomment-6054035666) · 2026-10-08 · Felucca 1.1.5.02 · Even after the fix, acceleration felt too slow for wide synth parameters such as cutoff and ADSR; suggested two or three speed options. "the acceraleration is still not enough for some parameters" · *no reply; issue already closed*
- [Sloop #14](https://github.com/isod89/sloop-fm1/issues/14) · 2026-10-05 · Sloop ~2.2 · On most menus the encoders sometimes ignore the first detents. "you have to scroll twice or more sometimes" · *maintainer: will be fixed very soon*
- [Melodee #33](https://github.com/keremimo/melodee/issues/33) · 2026-10-11 · Melodee 1.2 · On the screen reached by pressing EDIT twice, the knobs needed a lot of turning, and HOME didn't leave the page. "you hace to really scroll the knobs to make them work" · *fixed*
- [ChoralRoot #11](https://github.com/Quixotic7/ChoralRootFM1/issues/11) · 2026-10-13 · ChoralRoot 0.19–0.22 · Normal knob steps are too coarse and switching to fine mode is extra work; asked for acceleration. A second user wanted time values on musical subdivisions and misread the LFO "sync" label. "Right now VA sound editing is clunky." · *fixed: acceleration in the 0.22 betas*
- [Felucca D#175](https://github.com/hugelton/Felucca/discussions/175) · 2026-10-08 · Felucca 1.1.5 · Envelope, delay and reverb times in milliseconds need lots of turning to hit a timing; wants tempo-based note values with dotted and triplet. · *fixed for envelopes in 1.5; delay already in note values; reverb not synced*
- [Sloop #75](https://github.com/isod89/sloop-fm1/issues/75) · 2026-10-08 · Sloop ~2.4 · Same request for Sloop: envelope, delay and reverb times stepping through subdivisions of the tempo instead of many knob turns. · *closed without comment*

### 4.10 Turning a knob runs through values in an unexpected direction, order or wrap
**Recurs:** Frequent · 6 users · 9 threads · Felucca, X0X, Sloop 3.
**Skiff:** Not raised in Skiff. Skiff today: SELECT stops at the first and last page of a family instead of wrapping (DESIGN.md rule 3).

- [Felucca #40](https://github.com/hugelton/Felucca/issues/40) · 2026-10-05 · Felucca 1.0.x · On one effect the knob seemed to work in reverse: DEPTH started at 100 % and went down when turned right. · *fixed in 1.0.2*
- [Felucca #48](https://github.com/hugelton/Felucca/issues/48) · 2026-10-05 · Felucca 1.0.x · Division lists went 1/4 to 1/32, then the triplets, then the longer values, which was confusing to scroll. "itd be more clearer if they went from longest to fastest" · *fixed in 1.0.2: longest to shortest everywhere*
- [Felucca #124](https://github.com/hugelton/Felucca/issues/124) · 2026-10-07 · Felucca 1.0.3.1 · In the EDIT layer the sample "No." knob did nothing turned right and cycled No1, No4, No3 turned left. · *fixed in 1.0.5.2*
- [Felucca #262](https://github.com/hugelton/Felucca/issues/262) · 2026-10-14 · Felucca 1.6 · In FM6's FIXED operator mode the frequency list cycles 1, 10, 100, 1000 Hz and starts again, where four values were expected. · *declined: DX7 voice format, kept for bank compatibility*
- [X0X #43](https://github.com/charlesvestal/fm1-x0x/issues/43) · 2026-11-03 · X0X 1.1–1.2 · Changing a 303 pattern from 4 to 8 steps was impossible: the value jumped from 7 to 9, showing 8 only for a moment. "it kind of skips 8 changing from 7 to 9" · *patched in the user's own fork; no reply*
- [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.6–3.4.0 · The ALGORITHM track selector now wraps from the last track to the first, so reaching track 4 live means counting clicks instead of turning to the end and back; some SEL menus wrap too (also #1, #18). "you got to carefully makes 3 clicks on this tiny tiny knob" · *closed without comment*

### 4.11 Users can't tell which control moves which on-screen item
**Recurs:** Frequent · 6 users · 8 threads · Felucca, stock, Elixir, FM1 Open, Skiff, InfeKt.
**Skiff:** Addressed: the K1–K4 legend is one row of four in knob order, never a 2×2 grid (DESIGN.md rule 1); every screen labels every live control (rule 2, citing D#80); the GLO layer's keys follow the screen's order since 1.2.1 ([Skiff #11](https://github.com/illuminus5/skiff/issues/11)).

- [Skiff #11](https://github.com/illuminus5/skiff/issues/11) · 2026-10-16 · Skiff 1.2 · In the GLO layer the solo keys for tracks 5 and 6 sat between ALL, FILL and TAP, out of line with the screen. "not in line with the on screen layout" · *fixed in 1.2.1*
- [Felucca D#80](https://github.com/hugelton/Felucca/discussions/80) · 2026-10-06 · Felucca 1.0.2 · Beyond text size, the real problem is knowing what each encoder does on each screen; some engines have four pages, so muscle memory takes long. "the problem is knowing what the rotary encoders do for each screen" · *fixed in 1.0.3: LARGE cards marked K1–K4 with the page name and number*
- [Elektronauts #31](https://www.elektronauts.com/t/m-vave-fm-1/252170/31) · 2026-06-26 · stock · The four encoders sit in a row while their parameters are drawn as a 2×2 grid, and programming six operators this way is tedious. "a 1x4 line of encoders controlling a 2x2 grid of parameters"
- [Elektronauts #911](https://www.elektronauts.com/t/m-vave-fm-1/252170/911) · 2026-11-09 · Elixir · The volume screen shows all tracks while the knobs move a subset, so it's unclear which knob moves which bar. · *fixed: four bars a page, one per knob*
- [M-VAVE forum, topic 4](https://forum.m-vave.com/topic/4) · 2026-10-24 · FM1 Open V14 · On the GLO mixer the white keys mute and solo tracks, but track levels are awkward to set; proposed black keys to switch K1–K4 between level banks and pan.
- [InfeKt #3](https://github.com/j0kerpack/InfeKt-FM1/issues/3) · 2026-11-22 · InfeKt 1.19.8 · In PLAY mode PRESETS was shown as a parameter but still opened the preset browser, and the browser's on-screen guide listed its actions in the opposite order to the physical buttons, so the user hit Reset Patch by accident. · *partly: the browser on PRESETS is a default that can be reassigned in EDIT, which the user had not noticed*

### 4.12 There are more parameters than four knobs, so they split across pages or share a knob
**Recurs:** Recurring · 4 users · 7 threads · Optimist, FMini, Sloop, Skiff.
**Skiff:** Open in Skiff: picking a drum lane from the keys, so a lane's settings fit one page, is noted with nothing promised ([Skiff #87](https://github.com/illuminus5/skiff/issues/87)). Today KNOB 1 is the lane on EDIT › LANES (LEVEL, TUNE, DECAY) and on LANE MIX (LEVEL, PAN), where a struck key also picks the lane (README › Engines).

- [Skiff #87](https://github.com/illuminus5/skiff/issues/87) · 2026-11-01 · Skiff 2.1.1 · If the active drum lane were picked with the keys, the lane knob could go and LEVEL, TUNE, DECAY and PAN would fit on one page. "So it would fit into one page instead of two." · *noted; nothing promised*
- [Optimist #129](https://github.com/w0ts/optimist/issues/129) · 2026-10-30 · Optimist 0.2 · The LFO has six parameters (rate, wave, phase, fade, trigger, polarity) but there are four knobs; asked how to expose all six. "LFO deal with 6 parameters but we only have 4 knobs" · *fixed: phase and fade on a second page*
- [Felucca D#287](https://github.com/hugelton/Felucca/discussions/287) · 2026-10-22 · FMini 1.8.0 (Felucca family) · Contour on the filter page and Amount on the filter-envelope page are the same linked value; would rather have that slot as a release knob. · *open, no reply*
- [Sloop #137](https://github.com/isod89/sloop-fm1/issues/137) · 2026-10-14 · Sloop 2.6 · Strum is one signed range, which makes switching direction awkward; asks for separate time and direction, a key to flip direction while playing, and strum locks. · *open, no reply*

## 5. Modifiers and holds

**Synthesis.** Holding a button for a layer is the FM-1 firmwares' main modifier model, and its physical cost is the most repeated complaint: holding FX, GLO or another layer button while turning knobs and playing keys ties up a hand, which hurts most in performance and for a user with a muscular condition (Felucca, Sloop, Elixir, Skiff #143). The answers users got, double-tap latches and HOME locks, brought their own problems: double taps fired while paging fast, the lock went unnoticed, and locking or releasing a layer mid-gesture left effects stuck or values reset. On Sloop and Clipper the tap/hold threshold read taps as holds, flashing layer screens. Elsewhere holds collide with taps on the same key (a step hold toggling accent, a held key muting, a held lit step clearing), multi-finger combos feel like "finger tetris", users split between wanting one consistent Shift and avoiding combos, and a quick reset-to-default gesture is wanted without a free combo to put it on. Skiff answers most of this in DESIGN.md rule 4 (one layer model, SHIFT on HOME with a map, lock with SHIFT + button, a settable HOLD time, taps that never flash a layer) and fixed its own lock edge cases in 2.0.2–2.0.3; FX staying open after a plain hold (#143) and a held lit step clearing (#56) remain open.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 5.1 | Holding a layer button ties up a hand | Frequent · 8 users · 17 threads | Felucca, Sloop, Elixir, Skiff | Partly addressed |
| 5.2 | The layer lock misfires or goes unnoticed | Frequent · 7 users · 7 threads | Felucca, Skiff | Addressed |
| 5.3 | A tap is read as a hold (or the hold doesn't register) | Frequent · 7 users · 5 threads | Sloop, Clipper, Felucca | Addressed |
| 5.4 | A hold collides with another action on the same control | Frequent · 7 users · 9 threads | Hortator, h1, LOOM-8, Skiff, InfeKt | Partly addressed |
| 5.5 | No single consistent Shift; combos hard to remember | Recurring · 4 users · 9 threads | Felucca, Jiant, Elixir, ELECTRO DRUM / SIX | Addressed |
| 5.6 | Multi-finger combos are hard to play live | Recurring · 4 users · 5 threads | Sloop, LOOM-8 | Not raised in Skiff |
| 5.7 | Locking or releasing a layer mid-gesture leaves things stuck or reset | Recurring · 3 users · 4 threads | Skiff, Sloop 3, Felucca | Addressed |
| 5.8 | No quick gesture to reset a value | Recurring · 3 users · 3 threads | Felucca, Sloop, X0X | Not raised in Skiff |

### 5.1 Holding a layer button ties up a hand while knobs and keys are needed
**Recurs:** Frequent · 8 users · 17 threads · Felucca, Sloop, Elixir, Skiff.
**Skiff:** Partly addressed: SHIFT + a layer's button, or the button held and then HOME (1.2.1, [Skiff #13](https://github.com/illuminus5/skiff/issues/13)), keeps the layer open, and a locked FX layer latches its effects (README › Controls; DESIGN.md rule 4, citing Felucca #40, #59, D#83 and Sloop #1). Open: [Skiff #143](https://github.com/illuminus5/skiff/issues/143) asks for FX to stay open after a plain hold and close with HOME (noted for a later version).

- [Skiff #143](https://github.com/illuminus5/skiff/issues/143) · 2026-11-16 · Skiff 2.6 · The FX layer is where performing happens and needs the most free fingers, yet one finger holds FX the whole time; asked for FX to stay open after a hold and close with HOME, perhaps as a setting (another user agreed). The thread doesn't mention the existing HOME lock. "today one finger is busy holding FX the whole time" · *noted for a later version*
- [Felucca #40](https://github.com/hugelton/Felucca/issues/40) · 2026-10-05 · Felucca 1.0.x · Using the FX-hold macros meant holding FX, then a key, then turning a knob, very hard for a user with slow muscular dystrophy; values reset on release, how to keep them was unclear, and some macros rarely worked. "makes certain effects a lesson in gymnastics" · *fixed in 1.0.2: MENU > FX LATCH; the user confirmed it helped*
- [Felucca D#83](https://github.com/hugelton/Felucca/discussions/83) · 2026-10-06 · Felucca 1.0.2 · The FX, SCL, ENV and LFO layers had to be held; proposed a double press to lock a layer for long editing sessions. "a layer could be latched/locked instead" · *fixed in 1.0.3: double-tap lock with a lock icon*
- [Sloop #1](https://github.com/isod89/sloop-fm1/issues/1) · 2026-10-05 · Sloop ~2.2 · Overlays such as FX are hard to use while holding their button and turning knobs or playing keys; proposed tapping HOME while holding to lock, any button to leave. "difficult to hold down the key and then also try and use the knobs" · *accepted for the next update*
- [YouTube](https://www.youtube.com/watch?v=wkTwWGTxmf4) · 2026-10-04 · Sloop 2.2 · A tour shows the new gesture, hold a layer button and tap HOME to lock it, crediting viewers who said locking had needed both hands. "both hands free (it came from your comments)" · *changed in 2.2*
- [Sloop #286](https://github.com/isod89/sloop-fm1/issues/286) · 2026-11-27 · Sloop 2.8.5 · With Sloop driven by an external sequencer, quick track level changes need GLO held while turning a knob, and he found no way to keep the mixer on screen. "I need to two-hand it by pressing the GLO button simultaneously" · *open*
- [Elektronauts #858](https://www.elektronauts.com/t/m-vave-fm-1/252170/858) · 2026-11-06 · Elixir · Latching is a global setting; wants punch-in FX momentary by default but latchable on the fly with OCT−, as other firmwares do. "how to momentarily latch punch-in FX?"

### 5.2 The layer lock misfires during fast paging, or users don't know it exists
**Recurs:** Frequent · 7 users · 7 threads · Felucca, Skiff.
**Skiff:** Addressed: Skiff replaced the double tap with SHIFT + the button because fast page flipping set it off (DESIGN.md rule 4); holding the button and then pressing HOME also locks since 1.2.1 ([Skiff #13](https://github.com/illuminus5/skiff/issues/13)); SHIFT's map lists the lock combo (DESIGN.md rule 4).

- [Skiff #13](https://github.com/illuminus5/skiff/issues/13) · 2026-10-16 · Skiff 1.2 · Locking a layer only worked as HOME, then the layer button; holding the layer first and then pressing HOME felt more natural. "Seems more intuitive that way." · *fixed in 1.2.1: hold the button, then HOME, also locks (not REC)*
- [Skiff #42](https://github.com/illuminus5/skiff/issues/42) · 2026-10-23 · Skiff 1.4 · Asked for Felucca's double tap to hold a layer; another user answered it should be optional so it doesn't clash with tapping repeatedly to change pages, and pointed to HOME + button, which the reporter hadn't known. "didn't know there was already a way to hold the layer" · *closed by the reporter; no maintainer reply*
- [Felucca D#78](https://github.com/hugelton/Felucca/discussions/78) · 2026-10-09 · Felucca 1.4–1.5 · Pressing a page button repeatedly to move through pages often triggers the double-tap latch and opens hold menus. "i often end up opening the hold menus cuz of the double tap" · *open in thread*
- [Felucca D#253](https://github.com/hugelton/Felucca/discussions/253) · 2026-10-14 · Felucca 1.6 · Tapping through pages trips the double-tap latch and forces slow, deliberate taps; another user had the same issue; asked for an option to turn it off. "Feels like UI punishes me to knowing my way around" · *solved by the user with SELECT = PAGE*
- [Felucca #158](https://github.com/hugelton/Felucca/issues/158) · 2026-10-08 · Felucca 1.1.5 · Expected a double tap on HOME to show its secondary screen as on the other buttons, and reported it in case it was unintended. · *declined: HOME's menu opens on hold only*

### 5.3 A tap is read as a hold, or a hold doesn't register
**Recurs:** Frequent · 7 users · 5 threads · Sloop, Clipper, Felucca.
**Skiff:** Addressed: MENU › CONTROL › HOLD sets how long a button is held before its hold acts (README › Menu); a tap never flashes a layer screen, and HOME's MENU opens on release (DESIGN.md rule 4, citing Sloop #46).

- [Sloop #46](https://github.com/isod89/sloop-fm1/issues/46) · 2026-10-07 · Sloop ~2.3 · On the soft silicone buttons a tap is often taken as a hold, so the layer flashes up before the page opens; two more users agreed, one adding that SAVE presses always count as holds. "it's often misrecognized by SLOOP as HOLD" · *maintainer: will fix soon; #209 still reports it on 2.8.x*
- [Sloop #94](https://github.com/isod89/sloop-fm1/issues/94) · 2026-10-10 · Sloop ~2.5 · The FX, SEL, EDIT and GLO hold layers appear too quickly; asked for a hold-time setting. "FX, SEL, EDIT, GLO hold layer show to quickly." · *closed without comment*
- [Sloop #209](https://github.com/isod89/sloop-fm1/issues/209) · 2026-10-25 · Sloop ~2.8.1 · Almost every tap on a menu button briefly shows the hold popup before the right screen, and no setting changes the delay. "This feels glitchy, in a bad way." · *open, no reply*
- [Clipper #24](https://github.com/isod89/clipper-fm1/issues/24) · 2026-10-27 · Clipper 1.2 · Pressing GLO kept returning to HOME and never opened the GLOBAL pages; the maintainer explained that GLO is also a layer button and a firm press often outlasted the tap limit. "a tap had to be shorter than 0.45 s" · *fixed in 1.3: a press released within a second without touching anything else opens the pages*
- [Felucca #123](https://github.com/hugelton/Felucca/issues/123) · 2026-10-07 · Felucca 1.0.3.1 · Holding HOME, even for 2 s, opened no menu; the maintainer noted HOME is ignored while a layer button is held and needs about 0.7 s. "I held home for 2s and nothing happened." · *no follow-up*

### 5.4 A hold collides with another action on the same control
**Recurs:** Frequent · 7 users · 9 threads · Hortator, h1, LOOM-8, Skiff, InfeKt.
**Skiff:** Partly addressed: 2.0.2 stopped SEQ's pages taking over a held step's knobs; a held lit drum step still clears ([Skiff #56](https://github.com/illuminus5/skiff/issues/56), kept open).

- [Skiff #56](https://github.com/illuminus5/skiff/issues/56#issuecomment-6402907921) · 2026-10-25 · Skiff 2.0.1 · Pressing a lit drum step to hold and edit it clears it however long it is held, unlike a page button's hold; after SEQ page 3 a held step's knobs were stuck on GATE until EDIT was opened. "It's still kind of unintuitive" · *partly fixed in 2.0.2; held lit step clearing kept open*
- [Hortator #2](https://github.com/DeadActive/hortator/issues/2) · 2026-10-15 · Hortator ~0.22 · Holding a step to set chance or ratchet also toggled its accent; after accent moved to OCT+, holding a step deactivated it (#8). "holding a step to change the chance/ratchet parameters also changes the accent" · *fixed in 0.23.3*
- [Hortator #3](https://github.com/DeadActive/hortator/issues/3) · 2026-10-15 · Hortator ~0.22 · Once pressed, REC recorded every parameter change and a second press started the sequencer instead; only a power cycle stopped recording. "I have found no way to turn it off again" · *changed: REC arms differently on and off the tracks page*
- [h1 #55](https://github.com/jakehandy/h1/issues/55) · 2026-11-24 · h1 0.3.1 · In the layer view, setting a layer's volume means holding PLAY and a white key while turning SELECT, and holding the key too long mutes or solos it; level and icon outline also look alike. "it is easy to hold white key too long and mute it" · *other parts fixed in 0.4.0; the volume combo unknown*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Setting a layer's volume risks soloing it; switching LOOP to SEQ with knob 1 stops playback, and holding SEQ instead of PLAY by mistake does the wrong thing when muting. "Setting layer volume isn't easy without the risk to solo it !" · *open*
- [LOOM-8 #8](https://github.com/charlesvestal/fm1-loom/issues/8) · 2026-10-26 · LOOM-8 0.7 · A held step's SEL list ignored SELECT, and letting go of the step swapped it for the pattern's SEL list instead of closing it. · *fixed in 0.18*
- [InfeKt #4](https://github.com/j0kerpack/InfeKt-FM1/issues/4) · 2026-11-23 · InfeKt 1.19.8 · Holding PLAY to toggle PLAY mode started the sequencer for a moment before the mode changed. "if PLAY button is being held, sequencer should not start." · *fixed in 1.19.12*; a second user reported the same in [InfeKt #9](https://github.com/j0kerpack/InfeKt-FM1/issues/9) as bad for live playing.

### 5.5 There is no single, consistent Shift, and combos are hard to remember
**Recurs:** Recurring · 4 users · 9 threads · Felucca, Jiant, Elixir, ELECTRO DRUM / SIX.
**Skiff:** Addressed: HOME held is SHIFT, and its map shows what every control does on the page and lists the SHIFT combos (DESIGN.md rule 4, citing Felucca #59).

- [Felucca D#71](https://github.com/hugelton/Felucca/discussions/71) · 2026-10-05 · Felucca 1.0.x · Proposed HOME held + a button to open that button's secondary layer, as one consistent route to second functions. "instead of accidentally switching screens or pages" · *open; the maintainer keeps a SHIFT idea on hold*
- [Felucca #59](https://github.com/hugelton/Felucca/issues/59) · 2026-10-05 · Felucca 1.0.x · The same proposal as an issue: HOME + another button to open or lock its secondary layer. · *looked at for 1.1; HOME held already opened the menu; closed the same day*
- [Elektronauts #984](https://www.elektronauts.com/t/m-vave-fm-1/252170/984) · 2026-11-11 · Jiant, suggested for Elixir · Recommends Jiant's way around menu diving: hold a button, its options appear on screen and are picked with the keys (e.g. hold SEQ plus the leftmost key clears the pattern); another user praises Felucca's hold-SEQ options.
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3156813) · 2026-11-22 · ELECTRO DRUM / SIX · A firmware developer finds key combinations extremely hard, especially when coming back after weeks away, so he avoids them in favour of a self-explanatory screen.

### 5.6 Multi-finger combos are hard to play live
**Recurs:** Recurring · 4 users · 5 threads · Sloop, LOOM-8.
**Skiff:** Not raised in Skiff. Skiff today: a step's parameter lock is the step held plus a knob turn (README › Controls), and the black keys in GLO, FX and PERFORM mute tracks with a tap (DESIGN.md › Controls, One mute).

- [Sloop #80](https://github.com/isod89/sloop-fm1/issues/80) · 2026-10-08 · Sloop 2.4.1 · Setting a parameter lock means pressing two buttons while turning a knob; would rather long-press SEQ into a lock mode and leave with another button. "pressing two buttons while turning a knob, which feels unnecessarily difficult" · *closed without comment*
- [LOOM-8 #4](https://github.com/charlesvestal/fm1-loom/issues/4) · 2026-10-22 · LOOM-8 ~0.6 · Holding SEQ (and REC) to play notes into the sequencer is awkward; asked for a toggle, and another user wanted note entry tied to the selected step. "it's just a bit of ... finger tetris." · *changed: hold a step and press SEQ for a keyboard view*
- [Sloop #126](https://github.com/isod89/sloop-fm1/issues/126) · 2026-10-13 · Sloop 2.6 · Per-pad drum mutes (EDIT + black key) are awkward in performance; suggested putting them on the hold of EDIT and moving erase second. "make it difficult to use in perfomance setting" · *open, no reply*

### 5.7 Locking or releasing a layer mid-gesture leaves effects stuck, values reset or buttons misread
**Recurs:** Recurring · 3 users · 4 threads · Skiff, Sloop 3, Felucca.
**Skiff:** Addressed: since 2.0.2 a key still held when FX locks becomes a latched effect that its next press or closing the layer ends ([Skiff #57](https://github.com/illuminus5/skiff/issues/57)); since 2.0.3 KNOB 1–4 keep their values while an effect key stays down ([Skiff #69](https://github.com/illuminus5/skiff/issues/69)).

- [Skiff #57](https://github.com/illuminus5/skiff/issues/57) · 2026-10-25 · Skiff 2.0.1 · Locking the FX layer with HOME while holding an effect key left that effect stuck on everywhere; neither the key nor leaving the layer turned it off. "the way it is now feels like unexpected behavior" · *fixed in 2.0.2*
- [Skiff #69](https://github.com/illuminus5/skiff/issues/69) · 2026-10-27 · Skiff 2.0.2 · Letting go of FX while still holding a momentary effect key put the FX knob values back to their defaults, though the effect stayed on. "The knob FX values get reset to their default values" · *fixed in 2.0.3*
- [Felucca #183](https://github.com/hugelton/Felucca/issues/183) · 2026-10-08 · Felucca 1.1.5.1 · In the locked GLO layer, PLAY didn't stop the sequence: the lock read it as GLO + PLAY (restart). "Press Stop - Seq keeps playing" · *fixed in 1.4: restart only while GLO is physically held*
- [Sloop3 #18](https://github.com/isod89/sloop3-fm1/issues/18) · 2026-11-18 · Sloop 3.4.0 · Releasing FX now ends a punch-in effect even while its key is held; 2.x kept it until the key was released. "releasing FX stops the effect, it used to keep it until key is released" · *closed without comment*

### 5.8 There is no quick gesture to reset a value to its default
**Recurs:** Recurring · 3 users · 3 threads · Felucca, Sloop, X0X.
**Skiff:** Not raised in Skiff.

- [Felucca D#205](https://github.com/hugelton/Felucca/discussions/205) · 2026-10-09 · Felucca 1.4–1.5 · Asked for a modifier to reset a knob quickly to zero (later: min or max by direction), such as holding OCT− while turning. · *declined: built then removed, as OCT− would have to shift the octave on release; the user is still looking for a free combo*
- [Sloop #77](https://github.com/isod89/sloop-fm1/issues/77) · 2026-10-08 · Sloop ~2.4 · While performing with the filter, wants a shortcut to snap a value back to 0 or its default, as on the Novation Circuit; later asked how to tell which ideas made it into a release. "it would be helpful to have a shortcut to quickly reset the value." · *maintainer: in the next version, 2.8*
- [X0X #19](https://github.com/charlesvestal/fm1-x0x/issues/19) · 2026-10-13 · X0X 1.0.7 · Asked for a way to snap a parameter back to its default, e.g. hold ENV and turn the knob. · *fixed in 1.0.8: hold ENV and turn any knob*

## 6. Sequencer editing

**Synthesis.** Sequencer complaints come from every firmware family, and the most common one is about long notes: setting a note's length meant stacking TIE steps (Felucca, FMini-1, Skiff 1.4), and live recording cut or shortened held notes (Sloop, X0X, FM1 Open, Felucca). Close behind are recording aids (a count-in and click that are missing, late, at the wrong tempo or too loud) and fixing what was recorded: moving or rotating notes, deleting one note while the loop plays, and clearing a pattern quickly without wiping it by accident. Per-step values cause repeated trouble: locks and automation sit in lists that are hard to search or can't capture every control, and on drum steps a velocity, ratchet or condition hits every sound on the step (Skiff, Sloop, Felucca, LOOM-8). Discoverability runs through many clusters, since step entry, the free-timing option and the clear gesture often existed but were not found. Skiff has answered per-note length and overlapping notes (2.0), free capture (FREE TAKE, 2.5), FEEL, count-in and copy/paste; still open in Skiff are per-hit drum values (#99, #175), one-press clears (#144, #153), editing steps from the keys while playing (#39, #55, #161) and confusion about step entry (#66, #167).

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 6.1 | Note length needs TIE steps | Frequent · 11 users · 12 threads | Felucca, Melodee, FMini-1, Skiff | Addressed |
| 6.2 | Count-in and click problems | Frequent · 10 users · 13 threads | Felucca, Melodee, Sloop, Sloop 3 | Partly addressed |
| 6.3 | Some moves can't be recorded or locked | Frequent · 7 users · 12 threads | Felucca, Hortator, FMini-1, Sloop, Skiff | Partly addressed |
| 6.4 | Fixing timing after recording | Frequent · 7 users · 11 threads | Felucca, X0X, Sloop, Sloop 3 | Partly addressed |
| 6.5 | Variation is slow to make by hand | Frequent · 7 users · 11 threads | Felucca, LOOM-8, Hortator, Sloop | Not raised in Skiff |
| 6.6 | Drum step values hit every sound | Frequent · 7 users · 10 threads | Felucca, LOOM-8, Sloop, Skiff | Open in Skiff |
| 6.7 | Silent or misleading edit feedback | Frequent · 7 users · 7 threads | Melodee, ChoralRoot, Sloop, Sloop 3 | Not raised in Skiff |
| 6.8 | Locks and automation hard to manage | Frequent · 6 users · 9 threads | Felucca, Felucca-derived, Melodee, Skiff | Partly addressed |
| 6.9 | Deleting one note or step | Frequent · 6 users · 9 threads | stock, Felucca, X0X, Sloop 3, Skiff | Partly addressed |
| 6.10 | Clearing is slow or accidental | Frequent · 6 users · 8 threads | Felucca, Melodee, Skiff | Open in Skiff |
| 6.11 | Step entry hard to find | Frequent · 6 users · 8 threads | Felucca, Melodee, FMini-1, Skiff | Open in Skiff |
| 6.12 | Held notes lost when recording | Recurring · 5 users · 9 threads | Felucca, X0X, FM1 Open, Sloop, Skiff | Addressed |
| 6.13 | Recording snaps to the grid | Recurring · 5 users · 8 threads | Felucca, Sloop, h1 | Partly addressed |
| 6.14 | Parts that can't be sequenced | Recurring · 5 users · 8 threads | Felucca, X0X, FM1 Open, Elixir, Skiff | Partly addressed |
| 6.15 | Chord step entry and the cursor | Recurring · 4 users · 6 threads | stock, Felucca, Sloop | Partly addressed |
| 6.16 | Long patterns hard to follow | Recurring · 4 users · 6 threads | Felucca, Sloop | Partly addressed |
| 6.17 | Sequencer too basic | Recurring · 4 users · 4 threads | stock, h1 | Not raised in Skiff |
| 6.18 | Hidden recording behaviour | Recurring · 3 users · 6 threads | Felucca, h1 | Not raised in Skiff |
| 6.19 | Copy/paste and bulk edits | Recurring · 3 users · 5 threads | stock, Melodee, Skiff | Partly addressed |
| 6.20 | Other views vs. a small screen | Recurring · 3 users · 4 threads | X0X, Melodee, Skiff | Open in Skiff |
| 6.21 | Editing steps while playing | Occasional · 2 users · 5 threads | Skiff, hardware wish | Open in Skiff |
| 6.22 | Capturing an idea needs setup | Occasional · 2 users · 4 threads | Melodee, Sloop, Skiff | Addressed |

### 6.1 Setting a note's length means stacking TIE steps or hunting for the control
**Recurs:** Frequent · 11 users · 12 threads · Felucca, Melodee, FMini-1, Skiff.
**Skiff:** Addressed: 2.0 gives every note its own LENGTH on SEQ › NOTES ([Skiff #40](https://github.com/illuminus5/skiff/issues/40)) and lets you hold the key(s) and turn PRESETS during step entry to set it ([Skiff #31](https://github.com/illuminus5/skiff/issues/31)); 2.0.2 allows lengths up to 128 steps ([Skiff #58](https://github.com/illuminus5/skiff/issues/58), status table). A step can be up to 4 bars long (README › At a glance).

- [Skiff #40](https://github.com/illuminus5/skiff/issues/40) · 2026-10-23 · Skiff 1.4 · The user could not find a working note length on the SEQ pages, above all for recorded notes longer than a step; length was the step's GATE plus TIE steps, which the maintainer agreed was clumsy. "i don't find proper working note length for a recorded note" · *fixed in 2.0: each note keeps its own length; NOTES' LENGTH sets it*
- [Skiff #31](https://github.com/illuminus5/skiff/issues/31) · 2026-10-21 · Skiff 1.4 · Long notes in the piano roll had to be built one tie at a time; the user proposed holding the key and turning PRESETS to draw the length. "quick entry of long notes in the piano roll" · *fixed in 2.0: with REC on, hold the key(s) and turn PRESETS*
- [Felucca D#178](https://github.com/hugelton/Felucca/discussions/178) · 2026-10-08 · Felucca 1.1.5 · Wants to stretch an existing note across a bar in the piano roll instead of adding TIEs by hand. "without having to manually add TIE steps" · *fixed in 1.5: SEQ › STEP K3 LEN writes and removes TIEs*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Wants to lengthen a note by holding it and turning a knob, and a 0–127 velocity per note and per drum sound; today only live recording or TIEs step by step do it. "it's only possible when playing live with REC, or by going step by step" · *fixed in 1.5: K3 LEN; velocity via AUTOMATION, one per drum step*
- [Melodee #82](https://github.com/keremimo/melodee/issues/82) · 2026-10-25 · Melodee 1.5 · Most step edits worked while playing, but note length needed the transport stopped, which breaks live sequencing. "To stop the playback ruins a live performance." · *fixed in 1.6.0-rc.6: KNOB 3 on NOTES while playing*
- [FMini D#16](https://github.com/ruppert/fmini-1/discussions/16) · 2026-11-02 to 2026-11-20 · FMini-1 1.8–2.6 · Three users: one could not work out how to enter rests, one asks for rests, glide and ties, one for ties made by holding a note in record and turning SELECT (also [FMini #1](https://github.com/ruppert/fmini-1/issues/1)). "some other way of making longer notes in the sequencer" · *rests fixed in 2.1; ties open*
- [Felucca #21](https://github.com/hugelton/Felucca/issues/21) · 2026-10-04 · Felucca 0.9 · The slowest step division was 1/4, too fast for drones; asked for slower values. · *fixed in 1.0: 1/2, 1/1, 2 and 4 bars*
- Related requests: a per-step gate of 25–200 % ([Felucca D#3](https://github.com/hugelton/Felucca/discussions/3)) — see requests.md.

### 6.2 The count-in and click are missing, end too late, run at the wrong tempo or the wrong level
**Recurs:** Frequent · 10 users · 13 threads · Felucca, Melodee, Sloop, Sloop 3.
**Skiff:** Partly addressed: CLICK (OFF, REC, ON), CLICK LEVEL and a 1- or 2-bar COUNT-IN are in MENU › AUDIO and the REC layer (SHIFT + REC), and a note played in the count-in's last half beat lands on step 1 (README › Menu, › Controls). The click counts four-beat bars only (DESIGN.md › PERFORM layer, BAR); time signatures and the count-in's tempo were not raised in Skiff.

- [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121) · 2026-10-12 · Sloop 2.6 · Coming from Ableton, the user plays slightly ahead, so the first note lands just before the count-in ends and is never recorded. "the first note I play is never registered, cause I'm always ahead" · *maintainer looking at accepting slightly early notes*
- [Sloop #262](https://github.com/isod89/sloop-fm1/issues/262) / [Sloop3 #41](https://github.com/isod89/sloop3-fm1/issues/41) · 2026-11-16 / 2026-11-27 · Sloop 3 beta / 3.4.x · Two users hear a one-bar count-in at about 100 BPM before a 120 BPM take; a later thread traces it to the stopped clock dropping its fraction. · *open; community patch in [Sloop3 #47](https://github.com/isod89/sloop3-fm1/issues/47)*
- [Sloop #191](https://github.com/isod89/sloop-fm1/issues/191) · 2026-10-21 · Sloop 2.8 · The click has no other time signatures such as 3/4 or 5/4. "I need more metronome time sig options." · *open*
- [Melodee #94](https://github.com/keremimo/melodee/issues/94) / [Melodee #119](https://github.com/keremimo/melodee/issues/119) · 2026-10-27 / 2026-11-05 · Melodee 1.5–1.6.1 · At its maximum the click was hard to hear on the speaker; after the range was raised, the 5 % minimum was too loud on headphones. "Even at its lowest possible level (5%) its still too loud." · *#94 fixed in 1.6.0-rc.6 (0–100 %, independent of MASTER); #119 open*
- [Felucca D#131](https://github.com/hugelton/Felucca/discussions/131) · 2026-10-07 · Felucca 1.0.5 · The maintainer's own wish: a click while recording and a 1–2 bar count-in with an on-screen countdown. "much easier with a click to play along to" · *fixed in 1.1.5: CLICK, CLICK LEVEL, COUNT-IN; holding REC opens a quick layer*
- Related requests: a count-in and metronome in Felucca ([Felucca D#136](https://github.com/hugelton/Felucca/discussions/136); [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3), with a beat LED on PLAY) and Sloop ([Sloop #22](https://github.com/isod89/sloop-fm1/issues/22), [Sloop #25](https://github.com/isod89/sloop-fm1/issues/25)) — see requests.md.

### 6.3 Not every move can be recorded or locked into the sequence
**Recurs:** Frequent · 7 users · 12 threads · Felucca, Hortator, FMini-1, Sloop, Skiff.
**Skiff:** Partly addressed: knob moves are recorded live and a held step takes parameter locks, 64 records shared by the tracks (README › Features). A synced LFO's rate can't be locked or automated ([Skiff #115](https://github.com/illuminus5/skiff/issues/115), no reply), and LEN, DIV and SWING can't be automated (DESIGN.md › A step's own note length).

- [Skiff #115](https://github.com/illuminus5/skiff/issues/115) · 2026-11-10 · Skiff 2.5.1 · With LFO SYNC on, automation and locks offer only the rate in Hz, not the synced division. "you can't edit the LFO rate inside the automation/param lock parameters" · *open, no reply*
- [Felucca D#306](https://github.com/hugelton/Felucca/discussions/306) · 2026-10-30 · Felucca 1.6.1+ · Wants knob turns on any screen, such as the LFO mode while holding a chord, saved into the sequence. "hold one chord, twist the LFO mode, and save that as a sequence" · *open, no reply*
- [FMini D#10](https://github.com/ruppert/fmini-1/discussions/10) · 2026-10-31 · FMini-1 1.8 · The same user asks for knob changes on any page to be captured into the sequence. · *declined: not possible*
- [Sloop #47](https://github.com/isod89/sloop-fm1/issues/47) / [Sloop #104](https://github.com/isod89/sloop-fm1/issues/104) · 2026-10-07 / 2026-10-11 · Sloop ~2.3 / 2.6 · Two users want filter, effect and EDIT-page changes recorded into the sequence. · *#47 closed without comment; #104 open*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Wants the FX layer's buttons and the mixer's mutes recordable like knob automation. · *open (noted, not in 1.4 or 1.5)*
- Related requests: per-step parameter locks and live knob recording in Felucca ([Felucca D#3](https://github.com/hugelton/Felucca/discussions/3), [Felucca D#75](https://github.com/hugelton/Felucca/discussions/75), [Felucca #53](https://github.com/hugelton/Felucca/issues/53); locks shipped in 1.1.5) and Hortator ([Hortator #4](https://github.com/DeadActive/hortator/issues/4); shipped in 0.24.0) — see requests.md.

### 6.4 Fixing the timing of recorded notes: no easy way to move, insert, delete or rotate
**Recurs:** Frequent · 7 users · 11 threads · Felucca, X0X, Sloop, Sloop 3.
**Skiff:** Partly addressed: SEQ TOOLS' SHIFT < / > moves a pattern (README › Features), NOTES' START moves whole steps or picked notes (DESIGN.md › SEQ › NOTES and FEEL), NUDGE shifts a step up to half a step, and FREE TAKE's KNOB 3 picks which note is the 1 (README › Features). Inserting or deleting a measure is still open ([Skiff #79](https://github.com/illuminus5/skiff/issues/79), status table).

- [Sloop #231](https://github.com/isod89/sloop-fm1/issues/231) · 2026-10-30 · Sloop ~2.8.4 · Plays the right notes at the wrong time and wants to push the sequence right from the current step, or delete a step and pull the rest left. "i'm ok at playing the right notes, but not necessarily at the right time" · *open*
- [Sloop #264](https://github.com/isod89/sloop-fm1/issues/264) · 2026-11-17 · Sloop 2.8.5 · Moving a note breaks its ties and adds a note-off and note-on instead of moving the whole note; wants to adjust start and end. "I find move, tends to break the ties and adds a note off/on." · *open*
- [Sloop3 #29](https://github.com/isod89/sloop3-fm1/issues/29) · 2026-11-23 · Sloop 3.4.0 · After jamming until a groove locks, the musical downbeat often sits mid-pattern and fixing it means moving or re-recording notes; asks for SET 1 or ROTATE by step or bar, on one track or all. · *open*
- [X0X #42](https://github.com/charlesvestal/fm1-x0x/issues/42) · 2026-11-03 · X0X 1.1/1.2 · Wanted to shift a 303 pattern left or right against the drums, as on a RE-303. · *done in a user's fork; maintainer open to a PR*
- [Felucca #47](https://github.com/hugelton/Felucca/issues/47) · 2026-10-05 · Felucca 1.0.x · Asked for ratchets and a way to move steps around. "ability to ratchet the notes as well as move them around in the sequencer" · *closed; on the list for 1.1 (ratchets came in 1.0.5, nudge in 1.4)*
- Related requests: ratchets and moving notes, later less needed thanks to lit keys ([Felucca D#77](https://github.com/hugelton/Felucca/discussions/77)); per-note and group nudge and a web-editor piano roll ([Sloop #59](https://github.com/isod89/sloop-fm1/issues/59), [Sloop #67](https://github.com/isod89/sloop-fm1/issues/67)) — see requests.md.

### 6.5 Making variations by hand is slow (generators, randomness, chance)
**Recurs:** Frequent · 7 users · 11 threads · Felucca, LOOM-8, Hortator, Sloop.
**Skiff:** Not raised in Skiff: SEQ TOOLS (hold SEQ) has RANDOM, COOK and EUCLID, which write ordinary steps, and FEEL sets per-step CHANCE and 12 trig conditions (README › Features).

- [Felucca D#129](https://github.com/hugelton/Felucca/discussions/129) · 2026-10-07 · Felucca 1.0.5 · Finds entering notes hard and points to another firmware's sequence generator. "write notes is hard for me" · *fixed in 1.1.5: SEQ TOOLS RANDOM and COOK, undoable*
- [Hortator #30](https://github.com/DeadActive/hortator/issues/30) · 2026-11-13 · Hortator ~0.26 · Asked for step probability, learned it already existed per step, then asked for a quick track-level probability to add randomness live without editing steps. "I totally missed that feature!" · *open*
- [Sloop #30](https://github.com/isod89/sloop-fm1/issues/30) / [Sloop #225](https://github.com/isod89/sloop-fm1/issues/225) · 2026-10-06 / 2026-10-28 · Sloop ~2.3 / 2.8.1 · Two users want per-step trigger chance on the piano roll and drums so loops vary; one calls it the missing piece for playing live. "it lacks probablity that would make each pattern alive instantly" · *open*
- [LOOM-8 #11](https://github.com/charlesvestal/fm1-loom/issues/11) · 2026-10-29 · LOOM-8 ~0.9 · Wanted Euclid, Grids or Turing generators whose steps can be seen and edited; a proof of concept ran out of flash. · *declined (no space); per-sound chance added in 0.10*
- Related requests: controlled "mutate" variations within ranges ([Felucca D#74](https://github.com/hugelton/Felucca/discussions/74)); Euclidean, Markov and conditional generators that leave normal steps ([Felucca D#186](https://github.com/hugelton/Felucca/discussions/186); Euclid and conditions shipped in 1.6); a random pattern per track as a start for locks ([Hortator #15](https://github.com/DeadActive/hortator/issues/15)) — see requests.md.

### 6.6 Per-step values on a drum step hit every sound on that step
**Recurs:** Frequent · 7 users · 10 threads · Felucca, LOOM-8, Sloop, Skiff.
**Skiff:** Open in Skiff: per-hit velocity needs a new pattern format and is noted for a later version ([Skiff #99](https://github.com/illuminus5/skiff/issues/99)); [Skiff #175](https://github.com/illuminus5/skiff/issues/175) has no maintainer reply; per-note conditions are planned for 2.8 ([Skiff #92](https://github.com/illuminus5/skiff/issues/92), status table). Today a drum step's chance, ratchet and condition cover every hit on it (README › Features).

- [Skiff #99](https://github.com/illuminus5/skiff/issues/99) · 2026-11-04 · Skiff 2.2 · The grid cursor selects one lane-and-step cell, but VELOCITY, ratchet and the other FEEL values change every hit on that step; a second user agreed, and the reporter proposed a LANE ALL stop to make whole-step edits explicit. "unexpectedly also updated the volume of the other drum lanes" · *open: one velocity per step; noted for later*
- [Skiff #175](https://github.com/illuminus5/skiff/issues/175) · 2026-11-30 · Skiff 2.7.2 · A retrigger or condition on a drum step hits every sound on it; wants them per note. "affects all sounds happening on the step" · *open; another user pointed to #92, planned for 2.8*
- [Sloop #101](https://github.com/isod89/sloop-fm1/issues/101) · 2026-10-10 · Sloop 2.5 · Setting the hi-hats to FILL silently made the kick and snare on the same steps fill-only too; the maintainer called it an easy trap. "I think I've fell into that exact trap !" · *works as designed; explained*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · DETAIL values apply to the whole step, so lowering one drum's velocity lowers every hit there; holding a note with REC on also shows HOME info instead of the DETAIL cards. "lowers everything in it, not just the instrument I need" · *open, no reply*
- [LOOM-8 #43](https://github.com/charlesvestal/fm1-loom/issues/43) · 2026-11-24 · LOOM-8 0.18.2 · Pitching the snare on a step also pitched the clap on it; the user expected them to be independent. · *closed without a reply*
- [Felucca D#138](https://github.com/hugelton/Felucca/discussions/138) · 2026-10-07 · Felucca 1.0.5 · Drum hits have only normal and accent; wants soft and ghost levels too. "Currently there are only two levels: Normal and accent." · *no reply; per-step velocity came in 1.5*

### 6.7 Edits make no sound, or the screen and the sequence disagree
**Recurs:** Frequent · 7 users · 7 threads · Melodee, ChoralRoot, Sloop, Sloop 3.
**Skiff:** Not raised in Skiff: MENU › CONTROL › STEP PREVIEW (1.3) sounds the step the cursor lands on, on NOTES or the drum grid, when stopped (README › Menu).

- [Melodee D#84](https://github.com/keremimo/melodee/discussions/84) · 2026-10-28 · Melodee 1.5.x · Changing a step's pitch with knob 2 is silent, so a melody is corrected from note names alone; the preview option sounded only when moving the playhead. "a melody with only silent names of notes" · *partly: preview option in the hold-HOME menu*
- [ChoralRoot #8](https://github.com/Quixotic7/ChoralRootFM1/issues/8) · 2026-10-13 · ChoralRoot 0.18 · Loop editing would be much better if moving to a step played it. · *fixed in 0.22-beta4*
- [Sloop #293](https://github.com/isod89/sloop-fm1/issues/293) · 2026-12-01 · Sloop 3.4.4 · Sloop 3's drum grid gives no sound when picking a sound or placing a step unless the sequencer runs, unlike 2.x's preview. "there is currently no sound in the DRUMS grid editor unless Play is running" · *open*
- [Sloop #121 (comment)](https://github.com/isod89/sloop-fm1/issues/121#issuecomment-6128455749) · 2026-10-12 · Sloop 2.6 · The opposite wish: in 2.6 the grid keys place markers instead of playing sounds, and moving the grid cursor auto-plays with no way to turn it off. "the keys trigger sounds instead of placing markers" · *not answered*
- [Sloop3 #3](https://github.com/isod89/sloop3-fm1/issues/3) · 2026-11-16 · Sloop 3.3.6 · With SEQ held, the screen and key lights say SNARE but a placed step writes a KICK, with no message. "A step placed then does not use that sound" · *open*
- [Sloop3 #1](https://github.com/isod89/sloop3-fm1/issues/1) · 2026-11-16 · Sloop 3.3.6 · While recording, a key lights only when released, so the player can't judge timing; the beta also stopped showing melodic steps, and the user went back to 2.8. "it's useful to know if you timed well" · *closed without comment*
- [Sloop #97](https://github.com/isod89/sloop-fm1/issues/97) · 2026-10-10 · Sloop 2.5 · In the web editor, setting DIV, LEN, SWG or GATE on a second track to the value last sent for another was never sent; the control looked stuck and reverted with no error. · *fixed in 2.6*

### 6.8 Locks and automation are hard to set up, find, edit and clear
**Recurs:** Frequent · 6 users · 9 threads · Felucca, Felucca-derived, Melodee, Skiff.
**Skiff:** Partly addressed: since 2.0 chance, ratchet, nudge and type are set on the step itself (SEQ › FEEL), and SEQ › AUTOMATION lists every move and lock to edit, move or delete (README › Features). A lock on a synth track's piano roll is made on the step being entered, with REC armed and the transport stopped (README › Controls). Per-step grain position ([Skiff #127](https://github.com/illuminus5/skiff/issues/127)) has no reply.

- [Skiff #127](https://github.com/illuminus5/skiff/issues/127) · 2026-11-11 · Skiff 2.5.1 · Sequencing grain position needs a lock on every step and can't be done live; asks for a mode where keys trigger positions, as on the slicer. "doing it live is impossible" · *open, no reply*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · After chance and ratchet moved into the AUTOMATION list, editing one step meant remembering its number, switching pages and finding or adding a row; a second user had the same trouble. "feels quite cumbersome to me" · *fixed in 1.5.1: a DETAIL page edits the cursor step's CHANCE, RATCH, NUDGE, VEL*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · Finds automation setup confusing and proposes keyframes: set a value at two steps and get a sweep between them. "how to set them up is quite confusing" · *open (noted)*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · Turning K3 on some AUTOMATION rows jumped the selection to another row, because rows on the same step re-sorted. · *fixed in 1.6: rows keep insertion order*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · With more than one effect automated, their rows interleave in the list; asks for grouping by effect. "they start interleaving in the list, which makes it hard to find things" · *open*
- [Felucca D#167](https://github.com/hugelton/Felucca/discussions/167) · 2026-10-08 · Felucca 1.1.5 · The docs say to hold a step for a lock, but synth tracks have no step keys; the user found by trial that REC + PLAY, then holding the note key, works. "which physical key should I hold to select/hold a step?" · *explained; clearer docs promised*
- [Melodee #39](https://github.com/keremimo/melodee/issues/39) / [Melodee #29](https://github.com/keremimo/melodee/issues/29) · 2026-10-11 / 2026-10-13 · Melodee 1.2–1.3 · Recorded edit-page moves kept playing after the sequence was erased, and motion could not be edited or cleared per parameter without wiping the pattern. "There is currently no way to edit automation curves" · *#29 fixed in 1.3; #39 slated for 1.4*
- [Elektronauts #891](https://www.elektronauts.com/t/m-vave-fm-1/252170/891) · 2026-11-08 · Felucca-derived (not named) · Searched the manual and still could not find how to clear one parameter's recorded automation. "I didn't find a way to clear a specific parameter automation."

### 6.9 Deleting one note or step is hard to find, or impossible while the loop plays
**Recurs:** Frequent · 6 users · 9 threads · stock, Felucca, X0X, Sloop 3, Skiff.
**Skiff:** Partly addressed: 2.0's NOTES picks notes with their keys and SHIFT + EDIT deletes them, and EDIT with REC armed clears the cursor step (README › Controls); erasing while the pattern plays ([Skiff #39](https://github.com/illuminus5/skiff/issues/39)) is under consideration (status table).

- [Skiff #39](https://github.com/illuminus5/skiff/issues/39) · 2026-10-23 · Skiff 1.4 · Needs to erase a note other than the last one recorded, or one note of a chord, while the loop plays (as Sloop allows with EDIT held); undoing the last take isn't enough. "So undo is not enough :)" · *partly: 2.0 NOTES picks and deletes notes; live erase not confirmed*
- [M-VAVE forum (topic 23)](https://forum.m-vave.com/topic/23) · 2026-10-22 · stock V16 · Wants a held erase key that removes notes at the playhead while the loop keeps recording, instead of stopping to edit on the small display. "abusive edit orgies on tiny displays"
- [sequencer.de (post 3133889)](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3133889) · 2026-09-25 · stock V15 · Could delete step 1 or the whole sequence but could not select any other step, and found no instructions. "Ich finde auch keine Anleitung im Internet oder ähnliches dazu." · *another user's workaround: hold REC + SELECT, turn knob 4*
- [Sloop3 #33](https://github.com/isod89/sloop3-fm1/issues/33) · 2026-11-24 · Sloop 3.4.x · Deleting steps the 2.8 way did nothing in Sloop 3; another user suggested EDIT on the step, and the reporter went back to 2.8. "I followed the same process I use with sloop 2.8" · *open*
- [X0X #47](https://github.com/charlesvestal/fm1-x0x/issues/47) · 2026-11-08 · X0X 1.2.x · Taps to remove steps were often ignored or needed many presses, then flipped in bursts, while adding always worked. "removing notes lags to the point, that notes just can't be removed" · *fixed in 1.2.2*
- [Felucca #271](https://github.com/hugelton/Felucca/issues/271) · 2026-10-16 · Felucca tracker, reported as v2.7 · Expected LEN to offer REST to remove a note; a step could be overwritten but not deleted, until another user pointed to EDIT. "Note can be overriden but not deleted" · *declined: EDIT clears the step by design*

### 6.10 Clearing a pattern is slow, asks for too many confirmations, or happens by accident
**Recurs:** Frequent · 6 users · 8 threads · Felucca, Melodee, Skiff.
**Skiff:** Open in Skiff: [Skiff #144](https://github.com/illuminus5/skiff/issues/144) and [Skiff #153](https://github.com/illuminus5/skiff/issues/153) are noted for a later version. Today the REC layer (SHIFT + REC) clears the track's sequence with F3 held (README › Controls), and DESIGN.md rule 7 (citing Felucca D#91) asks for a named hold or a dialog, with undo where possible, and says clearing must still be quick.

- [Skiff #144](https://github.com/illuminus5/skiff/issues/144) · 2026-11-16 · Skiff 2.6 · Clearing automation means a list action or lane-by-lane deletes with a confirmation each, and clearing everything takes two confirmations and only works stopped; asks for single presses under hold SEQ, undoable and working while playing. "Clearing today is clunky and asks for a lot of confirmation." · *open, noted for a later version*
- [Skiff #153](https://github.com/illuminus5/skiff/issues/153) · 2026-11-17 · Skiff 2.7 · Asks for Sloop 2.8.5's erase (hold REC for 2 seconds while a circle draws) instead of a two-key combination. "easy and quick recording erase" · *open, noted for a later version*
- [Felucca D#91](https://github.com/hugelton/Felucca/discussions/91) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Clearing a pattern became slow after 1.0 removed the REC-hold clear, which the maintainer had dropped because patterns were being wiped by accident; a second user agreed. "Clearing a sequence takes a very long time." · *fixed in 1.0.4: hold REC, confirm with OCT+, undo with SAVE held*
- [Felucca D#108](https://github.com/hugelton/Felucca/discussions/108) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Misses the quick clear for trying out ideas; another user missed it too. "a quick way to clear a sequence can be useful" · *fixed in 1.0.4*
- [Melodee #25](https://github.com/keremimo/melodee/issues/25) · 2026-10-10 · Melodee 1.1 · Asked for Sloop's hold-SAVE track erase, not knowing it existed as hold EDIT with REC on while the track plays. "keeping pressed the save button just as sloop." · *exists in another form*

### 6.11 Step entry is hard to find, or the keys write notes when they shouldn't
**Recurs:** Frequent · 6 users · 8 threads · Felucca, Melodee, FMini-1, Skiff.
**Skiff:** Open in Skiff: [Skiff #167](https://github.com/illuminus5/skiff/issues/167) has no reply. REC on FEEL starting live recording is by design ([Skiff #66](https://github.com/illuminus5/skiff/issues/66), declined): step entry is on NOTES with REC armed, where the footer says KEYS: WRITE (DESIGN.md › Visual tokens, Footer).

- [Skiff #167](https://github.com/illuminus5/skiff/issues/167) · 2026-11-27 · Skiff 1.1 (as reported) · Moving across steps with PRESETS, the knobs that should set note, length and velocity do nothing, so notes only go in by recording. "doesn’t allow me to write the notes per step" · *open, no reply*
- [Skiff #66](https://github.com/illuminus5/skiff/issues/66) · 2026-10-26 · Skiff 2.0.1 · In 1.4, REC on the step overview entered notes step by step; in 2.0, REC on FEEL starts looping live recording, which surprised the user. "instead of directly looping the track when pressing REC" · *declined: step entry lives on NOTES; arm REC there, then go to FEEL*
- [Felucca D#133](https://github.com/hugelton/Felucca/discussions/133) · 2026-10-07 · Felucca 1.0.5 · Stopped, notes could not be entered at the cursor, and just being on a SEQ page recorded notes while practising; proposed SEQ for viewing and REC for step entry. "sometimes you practice and accidentally record cuz your on SEQ" · *fixed in 1.1.5: REC arms step entry; without REC the keys only play*
- [Melodee D#84](https://github.com/keremimo/melodee/discussions/84) · 2026-10-28 / 2026-10-30 · Melodee 1.5.x · On the piano roll, playing the keys adds notes to the pattern even with REC off; two users want to try melodies freely, and one called this part of what made the firmware unusable. "We want to freely play notes when REC is not pressed" · *fixed in 1.6*
- [FMini D#36](https://github.com/ruppert/fmini-1/discussions/36) · 2026-11-25 to 2026-11-28 · FMini-1 2.6.2 · Could not see how to enter accents or record in real time; REC on HOME and on SEQ behaved differently and was undocumented; arp notes also sound louder than step notes. "musicians shouldn't need to look at the code" · *open, no reply*

### 6.12 Live recording drops held notes or plays them back short
**Recurs:** Recurring · 5 users · 9 threads · Felucca, X0X, FM1 Open, Sloop, Skiff.
**Skiff:** Addressed: 2.0 lets notes overlap, each with its own length, and REC and TAKE record held lengths ([Skiff #25](https://github.com/illuminus5/skiff/issues/25)). Per DESIGN.md › SEQ › NOTES and FEEL this applies to POLY tracks playing forward; on MONO, LEGATO and UNISON a new note still ends the held one.

- [Skiff #25](https://github.com/illuminus5/skiff/issues/25) · 2026-10-19 · Skiff 1.3.3 · TIE held every note of the step before, so two notes couldn't sustain while a third retriggered; splitting them across tracks loses the shared engine and effects. · *fixed in 2.0: each note its own length, notes can overlap, REC and TAKE record held lengths*
- [Sloop #145](https://github.com/isod89/sloop-fm1/issues/145) / [Sloop #217](https://github.com/isod89/sloop-fm1/issues/217) · 2026-10-16 / 2026-10-26 · Sloop 2.7 / 2.8.1 · A held bass note is cut as soon as the next note of a line over it arrives, in recording and playback; a newcomer found it made recording almost impossible. "C1 will cut out and stutter making it almost impossible to record." · *open; maintainer working on it*
- [Felucca D#268](https://github.com/hugelton/Felucca/discussions/268) · 2026-10-15 · Felucca 1.6 · Notes held across steps are not recorded as held because of the step format; proposes a held flag per note and points to Sloop 2.7. "Held notes like in my figure are not recorded in the sequencer" · *open, no reply*
- [X0X #39](https://github.com/charlesvestal/fm1-x0x/issues/39) · 2026-11-01 · X0X 1.2.0 · Recording from the keys wrote every note one step long, however long it was held, and no slides. · *fixed on main: held length written as ties, overlaps as slides*
- [fm1_open #15](https://github.com/m-vave/fm1_open/issues/15) · 2026-11-02 · FM1 Open V14 · Held notes recorded live play back staccato, and fixing gate or tie note by note doesn't serve live capture. · *open*

### 6.13 Recording snaps to the grid, and the free-timing option is missing or hidden
**Recurs:** Recurring · 5 users · 8 threads · Felucca, Sloop, h1.
**Skiff:** Partly addressed: FEEL (REC layer, knob 4; off by default) keeps where you played by setting the step's NUDGE (DESIGN.md › NUDGE). Nudge belongs to the step, so notes recorded onto one step share one timing (DESIGN.md › SEQ › NOTES and FEEL). Not raised in Skiff.

- [Felucca D#98](https://github.com/hugelton/Felucca/discussions/98) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Recording forces notes onto strict step positions; wants to lay down melodies with loose timing. The maintainer suggested a shorter DIV. "it squashes or forces notes into strict areas" · *noted for 1.1*
- [Felucca D#162](https://github.com/hugelton/Felucca/discussions/162) · 2026-10-08 · Felucca 1.1.5, then 1.4 · Asked for unquantized recording; after 1.4's per-step nudge, fast strums still land on one step and share one timing, so asks for per-note nudge. "its notes will most likely fall all on the same step" · *1.4: NUDGE per step, QUANTIZE ON/OFF per track; per-note open*
- [Felucca D#235](https://github.com/hugelton/Felucca/discussions/235) · 2026-10-11 · Felucca 1.5.1 · Even with nudge, timing isn't fully free; asks for a simple menu option and has been switching to another firmware for it. "it does not allow for a completely free unquantized experience" · *open, no reply*
- [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121) · 2026-10-12 · Sloop 2.6 · Everything played snaps to the grid, so natural swing can't be recorded; couldn't find a way around it. · *maintainer: QUANT off on the REC screen in the next update*
- [h1 #23](https://github.com/jakehandy/h1/issues/23) · 2026-11-20 · h1 0.2.2 · Wished loop recording weren't quantized; the FREE setting already existed on the SEQ page but had gone unnoticed. "Oh wow, I did not notice! Perfect!" · *already in 0.2.2*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 (before 0.4.0) · The grid applies to every note; would like a quantize setting, and found no chance or sync settings either. "Would be nice to have a quantize setting."
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · The arp's beat sync always snapped to 1/16, whatever its rate. · *fixed in 0.4.0: records at the arp's RATE*

### 6.14 Some parts can't be put into the sequence at all
**Recurs:** Recurring · 5 users · 8 threads · Felucca, X0X, FM1 Open, Elixir, Skiff.
**Skiff:** Partly addressed: REC and TAKE record the arpeggiator along with the keys and MIDI (DESIGN.md › TAKE in detail); placing a kit's alternative hits by hand is still open ([Skiff #56](https://github.com/illuminus5/skiff/issues/56)).

- [Skiff #56](https://github.com/illuminus5/skiff/issues/56) · 2026-10-25 · Skiff 2.0.1 · The grid's keys place only each lane's main hit, so a kit's alternative hits (another snare, toms, a hat) can only be recorded or sent over MIDI; later suggested holding a lane key so the white keys offer its variants. "The only way to have them in is by recording them." · *open; the idea is noted*
- [Elektronauts #934](https://www.elektronauts.com/t/m-vave-fm-1/252170/934) · 2026-11-09 · Elixir 1.2 · Wants to finger-drum a whole kit into the sequencer, but only one chromatic voice records; also can't tell which button the manual means by CLEAR. "Which button is CLEAR?" · *kit recording fixed in Elixir 1.3; CLEAR question unanswered*
- [M-VAVE forum (topic 17)](https://forum.m-vave.com/topic/17) · 2026-10-19 · FM1 Open v13 · The arpeggiator can only be played live; found no way to record its output into a track.
- [X0X #36](https://github.com/charlesvestal/fm1-x0x/issues/36) · 2026-10-25 · X0X 1.1 · After hours with the manual, couldn't make the break track play chosen slices at chosen points; slices can be played live but not recorded. "I can play it live, but can’t find the way to record it." · *declined, to keep X0X simple*
- [Felucca D#225](https://github.com/hugelton/Felucca/discussions/225) · 2026-10-10 · Felucca 1.5.1 · Asks for a web-editor switch to sequence a user sample set on the drum grid instead of the note sequencer, as a cheaper route to custom kits. · *open, no reply*

### 6.15 Entering chords and steering the cursor in step entry is fiddly
**Recurs:** Recurring · 4 users · 6 threads · stock, Felucca, Sloop.
**Skiff:** Partly addressed: an SMK-37 pad in CHORD mode that wrote only one note was fixed in 2.7.1 ([Skiff #161](https://github.com/illuminus5/skiff/issues/161), status table). Otherwise not raised in Skiff; step entry takes a chord as keys held together and then moves the cursor past its ties (DESIGN.md › SEQ › NOTES and FEEL).

- [Felucca #155](https://github.com/hugelton/Felucca/issues/155) · 2026-10-08 · Felucca 1.1.5 · Chords couldn't be step-recorded on a MONO track, and on POLY every note had to be held at once; asked to build a chord one note at a time. "you can only record chord by holding several notes - hard with one hand" · *fixed in 1.4: CHORD ENTRY ADD; MONO records one note by design*
- [Felucca D#133](https://github.com/hugelton/Felucca/discussions/133) · 2026-10-08 · Felucca 1.1.5 · The same user in Discussions, also asking for an option to keep the cursor in place after a note for fully manual entry. "Recording chords is hard with one hand" · *CHORD ENTRY ADD shipped in 1.4; cursor option not answered*
- [Sloop #146](https://github.com/isod89/sloop-fm1/issues/146) · 2026-10-16 · Sloop 2.7 · The small rubber keys make chords easy to mis-press, and every attempt moves the cursor on; asks for ADVANCE ON/OFF. "each attempt sends the cursor on to the next step" · *maintainer: fixed in the 2.7.1 hotfix*
- [Sloop #41](https://github.com/isod89/sloop-fm1/issues/41) · 2026-10-07 · Sloop 2.3 · In chord mode the whole chord sounded but only one note was written to the step. · *fixed in the next hotfix*
- [Elektronauts #30](https://www.elektronauts.com/t/m-vave-fm-1/252170/30) · 2026-06-25 · stock (launch) · Noticed in a first-look video that step recording could not skip steps. · *fixed in an update within days of launch*

### 6.16 Long patterns are hard to follow and audition while editing
**Recurs:** Recurring · 4 users · 6 threads · Felucca, Sloop.
**Skiff:** Partly addressed: the step pages follow the playhead past step 16 while playing (1.3, README › Features). Playing from the edit point and vertical scrolling were not raised in Skiff; one user asked for an option to stop NOTES following ([Skiff #55](https://github.com/illuminus5/skiff/issues/55), noted).

- [Felucca #242](https://github.com/hugelton/Felucca/issues/242) · 2026-10-13 · Felucca 1.5.x · With patterns over 16 steps, the step roll stayed on one page during playback, so the user couldn't see what was playing. · *fixed in 1.6: the roll follows; editing pins it, following resumes after 3 s*
- [Felucca D#238](https://github.com/hugelton/Felucca/discussions/238) · 2026-10-11 · Felucca 1.5.1 · The same user's idea: follow playback, pause while the step knob turns, resume after a few seconds. "it will automatically follow the song position" · *see #242*
- [Felucca D#217](https://github.com/hugelton/Felucca/discussions/217) · 2026-10-10 · Felucca 1.5.1 · Notes outside the visible octave are only hinted, so exact pitch is hard to see; wants an encoder to scroll vertically, and another user suggested SELECT. · *open, no reply*
- [Sloop #259](https://github.com/isod89/sloop-fm1/issues/259) · 2026-11-14 · Sloop 2.8.5 · Editing a 64-step pattern means waiting for the loop to come round; wants playback from the edit point or a short loop around it. "wait for the whole 64 step loop to come back around" · *open*

### 6.17 The sequencer is too basic for building tracks
**Recurs:** Recurring · 4 users · 4 threads · stock, h1.
**Skiff:** Not raised in Skiff: README › At a glance lists chords, per-note lengths, velocity, chance, ratchets, trig conditions, nudge, automation, and live and step recording.

- [Elektronauts #71](https://www.elektronauts.com/t/m-vave-fm-1/252170/71) · 2026-07-02 · stock V12/V13 · Doubts the FM-1 is a sequencing tool at all; even budget Korg sequencers are far better, and a Synthtopia commenter said much the same. "even the Korg sequencers are day and night better than FM-1’s sequencer" · *V15 and V16 expanded the sequencer*
- [Synth Anatomy](https://synthanatomy.com/2026/07/m-vave-fm-1-review-low-budget-pocket-fm-ynthesizer-with-iconic-sounds.html) · 2026-07-15 · stock V14 · The review finds the sequencer basic, with no probability, ratchets or motion recording; a commenter asks for chords and more sequencing options.
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · A wish list: a drum grid, chance on the arp and per note, chords, more scales, more than ±2 octaves, velocity on the keys. · *not addressed in the thread*

### 6.18 Recording does things the user can't see
**Recurs:** Recurring · 3 users · 6 threads · Felucca, h1.
**Skiff:** Not raised in Skiff: as in Felucca, knob moves are recorded as automation while a track is armed (README › Features), and REC's light stays on while any track is armed (README › Controls).

- [Felucca #63](https://github.com/hugelton/Felucca/issues/63) · 2026-10-05 · Felucca 1.0 · Parameters began moving on their own: REC stayed armed after stop, so knob moves were recorded into MOTION and replayed every loop, a feature the user didn't know about. "Didn't know Felucca could do this." · *1.0.2 marks motion-driven cards with an icon; MOTION PLAY OFF or CLEAR stops it*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · A layer shorter than the first loop stopped recording by itself while the progress bar showed the longest loop, so it looked cut off; another user called it intended, the reporter still found it confusing. · *open, debated, no maintainer reply*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-28 · h1 0.4.0 · Holding REC cleared an instrument and all four of its layers; users agreed the word LAYER is used for two different things. · *open*
- [h1 #52](https://github.com/jakehandy/h1/issues/52) · 2026-11-20 · h1 0.3.0 · Whether a knob changes recorded notes depends on the LAYERS mode at recording time, switching modes acts unevenly, and some knobs ignore the rule. "While this is somewhat confusing and perhaps not fully intuitive" · *0.3.1: recorded layers keep their own settings*

### 6.19 Copying steps and editing several notes at once
**Recurs:** Recurring · 3 users · 5 threads · stock, Melodee, Skiff.
**Skiff:** Partly addressed: since 2.0 SHIFT + PRESETS stretches the selection over a range edited as one, and SHIFT + OCT− / OCT+ copy and paste it with its step values (README › Controls); pasting with locks and automation would be new ([Skiff #55](https://github.com/illuminus5/skiff/issues/55)).

- [Skiff #55](https://github.com/illuminus5/skiff/issues/55) · 2026-10-25 · Skiff 2.0.1 · Asked for COPY and PASTE in SEQ TOOLS, with PASTE unlit when nothing is copied, and a choice of pasting with or without locks and automation. "Paste not highlighted when nothing copied before." · *existed in part: notes and step values, not locks or automation*
- [Melodee #107](https://github.com/keremimo/melodee/issues/107) · 2026-10-31 · Melodee 1.6 RC · With several notes highlighted, wants K3/K4 to change all their lengths or velocities relatively, as for one note. · *fixed in nightly: relative edits, one undo per run of turns*
- [M-VAVE forum (topic 23)](https://forum.m-vave.com/topic/23) · 2026-10-25 · stock V16 · Asks for a real-time recording mode and a copy/repeat function.

### 6.20 More sequencing on a small screen: other views wanted, clutter feared
**Recurs:** Recurring · 3 users · 4 threads · X0X, Melodee, Skiff.
**Skiff:** Open in Skiff: an event list is noted as a job for the web editor, not the unit ([Skiff #80](https://github.com/illuminus5/skiff/issues/80)).

- [Skiff #80](https://github.com/illuminus5/skiff/issues/80) · 2026-10-29 · Skiff 2.0.3 · Besides the piano roll and grid, wants a list editor to change, delete and insert events per track. "a simple list editor where one could manually modify events" · *open: hard to read on the small screen; the web editor would be the place*
- [Melodee D#77](https://github.com/keremimo/melodee/discussions/77) · 2026-10-29 · Melodee 1.5 · Proposes a nanoloop-style sequencer as better suited to a small screen. · *declined: the sequencer is one of the most liked features*
- [X0X #24](https://github.com/charlesvestal/fm1-x0x/issues/24) · 2026-10-17 · X0X 1.0.x · A contributor offered per-part swing; the maintainer welcomed it but feared making the UI more complicated, and it stayed open over that. "I worry about making the UI more complicated than it already is" · *open*

### 6.21 Steps can't be edited from the keys while the pattern plays
**Recurs:** Occasional · 2 users · 5 threads · Skiff, hardware wish.
**Skiff:** Open in Skiff: a step focus mode ([Skiff #55](https://github.com/illuminus5/skiff/issues/55)) and lit-key editing while playing ([Skiff #39](https://github.com/illuminus5/skiff/issues/39)) are noted with nothing promised; pad editing is on the list ([Skiff #161](https://github.com/illuminus5/skiff/issues/161)). Today a synth track's keys write steps only with REC armed (README › Controls).

- [Skiff #39](https://github.com/illuminus5/skiff/issues/39) · 2026-10-23 · Skiff 1.4 · On SEQ page 1, wants to add and remove the selected step's notes from the keys while the pattern plays, with those notes lit. "Not only when stopped, without lights." · *open; under consideration*
- [Skiff #55](https://github.com/illuminus5/skiff/issues/55) · 2026-10-25 · Skiff 2.0.1 · Proposed a step focus mode: pick a step with the encoder and add or remove its notes from lit keys during playback, without REC, with note length on the same screen. "edit steps by the keys when playing" · *open; noted, nothing promised*
- [Skiff #161](https://github.com/illuminus5/skiff/issues/161) · 2026-11-20 · Skiff 2.7 · On the SMK-37's pads: hold a pad and play keys to add or remove notes, hold a step and tap a later pad to set its length, hold a step and press OCT+ to copy it. "Ableton Push and many others use this method." · *pad editing on the list; CHORD-mode bug fixed in 2.7.1*
- [Elektronauts #655](https://www.elektronauts.com/t/m-vave-fm-1/252170/655) · 2026-10-29 · hardware wish (FM-2) · Wants 16 step buttons, so a held step shows its notes on the keys, and larger keys; a sequencer.de user notes that ten white keys make x0x-style entry impossible. "16 dedicated sequencer buttons, so you can hold a step" · *n/a (hardware)*

### 6.22 Capturing an idea needs tempo, length and quantize set up first
**Recurs:** Occasional · 2 users · 4 threads · Melodee, Sloop, Skiff.
**Skiff:** Addressed: 2.5's FREE TAKE takes what was played with the transport stopped (SHIFT + SAVE) and finds the tempo, the bars and the first beat, and TAKE keeps the last loop played after the fact (README › Features). [Skiff #26](https://github.com/illuminus5/skiff/issues/26) itself got no reply (status table).

- [Skiff #26](https://github.com/illuminus5/skiff/issues/26) · 2026-10-19 · Skiff 1.3.3 · Wanted Sloop-style free take: play without a click, then let the unit find BPM and loop length on REC, as Ableton does. "play freely without a click" · *no reply; 2.5's FREE TAKE does this without citing the issue*
- [Melodee #65](https://github.com/keremimo/melodee/issues/65) · 2026-10-17 · Melodee 1.4 · The same user: MIDI capture is of little use unless loop length and BPM are guessed from free playing, as Sloop and Ableton do. "Midi capture is not particularly of use without it." · *nightly: play stopped, hold REC on the next 1; BPM snaps to fit*
- [Sloop #7](https://github.com/isod89/sloop-fm1/issues/7) · 2026-10-05 · Sloop ~2.2 · Wants to press Record, play freely with exact timing and no length or quantize to set, then stop and save. "capture everything they play in realtime" · *partly exists (free REC builds a quantized loop); a rolling capture planned; DAW over USB MIDI as workaround*

## 7. Performance

**Synthesis.** Mutes are the most-raised performance pain, across six firmwares: users want them latching or momentary as needed, per drum voice, several at a time, quantized to the bar, and silencing notes that are already ringing. Next come interruptions to arp and chord play (opening the ARP page, changing preset or switching arp mode stops or resets it, and changing chord type means stopping), holding notes for drones and pads, and changes that land late or not at all (key lag, notes dropping on page changes, edits that wait for the next note-on, crackles under load). Transposing every track live, punch-in FX behaviour, keeping levels and sounds at hand, and keyboard layouts for live playing recur at lower counts, often one or two threads per firmware. Skiff's 2.0 One mute model, PERFORM's staged mutes and scenes cover nearly every mute request, KBD HOLD (2.0.3) covers the hold request, and MOMENTARY with one return time covers the snap-back requests; open in Skiff are changing chord type live (#169), a separate octave for the solo keys (#173) and a semitone transpose of all tracks (#123, unanswered).

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 7.1 | Mutes clumsy or missing | Frequent · 12 users · 13 threads | Felucca, Hortator, h1, Melodee, Sloop, Skiff | Addressed |
| 7.2 | Arp and chord play interrupted | Frequent · 7 users · 8 threads | ChoralRoot, FMini-1, LOOM-8, Sloop, Skiff | Open in Skiff |
| 7.3 | Holding notes live | Frequent · 6 users · 6 threads | Sloop, Skiff | Addressed |
| 7.4 | Crackles under load; obscure fixes | Frequent · 6 users · 3 threads | Melodee | Not raised in Skiff |
| 7.5 | Live changes don't land | Recurring · 5 users · 5 threads | stock, Felucca, X0X, fm1-dock | Not raised in Skiff |
| 7.6 | Changing key across tracks live | Recurring · 4 users · 6 threads | Felucca, LOOM-8, Sloop, Skiff | Partly addressed |
| 7.7 | Levels and sounds not at hand | Recurring · 4 users · 6 threads | Melodee, Optimist, h1, FMini-1 | Not raised in Skiff |
| 7.8 | Punch-in FX behaviour | Recurring · 4 users · 5 threads | Felucca, Sloop, FM1 Open | Not raised in Skiff |
| 7.9 | Keyboard limits for live play | Recurring · 3 users · 4 threads | Felucca, Melodee, Skiff | Partly addressed |
| 7.10 | Momentary tweaks that snap back | Single · 1 user · 5 threads | Felucca | Not raised in Skiff |

### 7.1 Muting tracks and drum sounds live is clumsy or missing
**Recurs:** Frequent · 12 users · 13 threads · Felucca, Hortator, h1, Melodee, Sloop, Skiff.
**Skiff:** Addressed: 2.0's One mute puts each track's mute on the black keys of GLO, FX and PERFORM alike: a tap latches it, holding cuts the track only while held, and a muted track goes silent at once, sounding notes too (README › Features; DESIGN.md › One mute). PERFORM stages mutes for the next LOOP, BAR, BEAT or NOW, and scenes recall every track's mute together (README › Features). Drum lanes mute in the EDIT layer, and 2.0.1 added OCT+ to turn every lane back on ([Skiff #54](https://github.com/illuminus5/skiff/issues/54)).

- [Skiff #54](https://github.com/illuminus5/skiff/issues/54) · 2026-10-24 · Skiff 1.4 · After dropping drum lanes to build tension, turning them all back on quickly is clumsy and can hit a key that changes the engine; OCT− only restored the lanes as they were when the layer opened. "Trying to press all individual drum part toggles fast is clumsy" · *fixed in 2.0.1: OCT+ in the EDIT layer turns every lane on*
- [Hortator #11](https://github.com/DeadActive/hortator/issues/11) · 2026-10-27 · Hortator ~0.24 · The mute screen shows only while its button is held, which is very hard to use live; asked for a latch or spare keys as mute toggles, and others wanted mutes and FX throws on one performance page. "otherwise it is very hard to use" · *open*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · GLO mutes latch; wants holding FX to give a momentary mute that can also briefly unmute a GLO-muted track. · *open, no reply*
- [Felucca D#221](https://github.com/hugelton/Felucca/discussions/221) · 2026-10-10 · Felucca 1.5.1 · Wants spare FX-layer keys to reset a macro in one press and to mute the kick, snare/clap and hats while jamming (also [Felucca D#150](https://github.com/hugelton/Felucca/discussions/150)). "Reset individual macros to their default values with a single key press." · *open, no reply*
- [Sloop #102](https://github.com/isod89/sloop-fm1/issues/102) · 2026-10-10 · Sloop 2.5 · No way to mute the kick, snare or hats for a moment without deleting their steps, from the drum grid or the GLO layer. · *fixed in 2.6*
- [Melodee #87](https://github.com/keremimo/melodee/issues/87) · 2026-10-26 · Melodee 1.5 · Track mute only blocked new notes, so long chords kept ringing, unlike any DAW or groovebox. "seems it's controlling the midi note signal, not audio signal" · *fixed in 1.6.0-rc.6: mute fades sounding notes*
- [h1 #55](https://github.com/jakehandy/h1/issues/55) · 2026-11-21 · h1 0.3.0 · Proposed hold PLAY plus white keys to mute layers, lit by state, for live variation and stems; the workaround was turning a layer's volume to zero, and layers of one instrument weren't independent. · *fixed in 0.3.1: layer view, tap to mute, hold to solo*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Asked to mute several tracks at a time. · *open*
- [Hortator #6](https://github.com/DeadActive/hortator/issues/6) · 2026-10-22 · Hortator ~0.23 · Bar-quantized mutes worked on the internal clock but did nothing when slaved to an app over USB. · *fixed in 0.23.3*

### 7.2 Arp and chord play is interrupted, or hard to change mid-performance
**Recurs:** Frequent · 7 users · 8 threads · ChoralRoot, FMini-1, LOOM-8, Sloop, Skiff.
**Skiff:** Open in Skiff: changing chord type while playing ([Skiff #169](https://github.com/illuminus5/skiff/issues/169)) has no reply. The other cases were not raised in Skiff.

- [Skiff #169](https://github.com/illuminus5/skiff/issues/169) · 2026-11-28 · Skiff 2.7.2 · Trying a chord as minor, then with a 7th, then inverted means stopping, going to SCL › CHORD and turning a knob; proposed black keys that change the held chord live, as Orchid or Sloop do. "means stopping, going to the page and turning a knob" · *open, no reply*
- [FMini D#9](https://github.com/ruppert/fmini-1/discussions/9) / [FMini D#11](https://github.com/ruppert/fmini-1/discussions/11) · 2026-10-29 / 2026-10-31 · FMini-1 1.8 · Pressing ARP to edit it stopped playback, and switching arp mode off and back lost the held notes. "when you want to edit the ARP, it should keep playing" · *both fixed*
- [Sloop #108](https://github.com/isod89/sloop-fm1/issues/108) · 2026-10-11 · Sloop 2.6 · Choosing a new preset clears the arp settings and notes, so sounds can't be browsed over a running arpeggio. "this makes auditioning impossible." · *open, no reply*
- [ChoralRoot #29](https://github.com/Quixotic7/ChoralRootFM1/issues/29) · 2026-10-24 · ChoralRoot 0.2x · Going from arpeggios in a verse to plain chords in a chorus means scrolling through the arp modes to reach OFF. "Toggling on/off from a pad is functionally much better." · *status unknown*
- [ChoralRoot #10](https://github.com/Quixotic7/ChoralRootFM1/issues/10) · 2026-10-13 · ChoralRoot 0.18 · Wants to press the next chord slightly early and have it change on a chosen 1/16, beat or bar without restarting the arpeggio (also [FMini #37](https://github.com/ruppert/fmini-1/issues/37)). "you could press the next chord slightly ahead of time" · *open; maintainer likes the idea*
- [LOOM-8 #50](https://github.com/charlesvestal/fm1-loom/issues/50) · 2026-12-01 · LOOM-8 0.20 · Wanted a finely adjustable arp gate for gradual change in a performance, and to combine strum's chord entry with the arp; found no way. · *open*

### 7.3 Holding notes live: the hold is buried, can't be stopped, or drops notes
**Recurs:** Frequent · 6 users · 6 threads · Sloop, Skiff.
**Skiff:** Addressed: 2.0.3 added KBD HOLD, ARP 2 › HOLD ON with the ARP's MODE OFF ([Skiff #72](https://github.com/illuminus5/skiff/issues/72)); turning HOLD off, the ARP on or another track ends it, and a key pressed with none down starts a new chord (README › Features). The Sloop problems (a buried toggle, re-struck keys, chords sharing notes) were not raised in Skiff.

- [Skiff #72](https://github.com/illuminus5/skiff/issues/72) · 2026-10-27 · Skiff 2.0.2 · Two users asked for Sloop's keyboard hold, so pads and drones keep sounding after letting go, without an arpeggio. · *fixed in 2.0.3: ARP 2 › HOLD ON with ARP MODE OFF*
- [Sloop #103](https://github.com/isod89/sloop-fm1/issues/103) · 2026-10-11 · Sloop 2.5 · Note hold for drones and live playing is buried three steps deep; would give up the OCT− + OCT+ octave reset to toggle it. "ARP → change page → turn KNOB 3" · *open, no reply (a KBD Hold appears by 2.7.1)*
- [Sloop #283](https://github.com/isod89/sloop-fm1/issues/283) · 2026-11-24 · Sloop (version not stated) · With the arp and hold on, the held note keeps playing and the user found no way to stop it. "there appears to be no way to turn it off" · *open*
- [Sloop #160](https://github.com/isod89/sloop-fm1/issues/160) · 2026-10-17 · Sloop 2.7.1 · Under KBD HOLD, keys can be added, but a key let go and pressed again within the held chord stays silent; wants a sustain-pedal style mode. "they will never make another sound" · *open*
- [Sloop #268](https://github.com/isod89/sloop-fm1/issues/268) · 2026-11-19 · Sloop 2.8.5 · In one-key chord mode, overlapping changes between chords that share notes cut the shared notes, so the chord has to be pressed again (also [Sloop #217](https://github.com/isod89/sloop-fm1/issues/217)). · *open*

### 7.4 Crackles under load, fixed only by obscure global settings
**Recurs:** Frequent · 6 users · 3 threads · Melodee.
**Skiff:** Not raised in Skiff: Skiff plays up to 16 voices shared on two cores (MENU › SYSTEM › CPU), and a new note takes the quietest fading voice first (README › Features).

- [Melodee D#106](https://github.com/keremimo/melodee/discussions/106) · 2026-10-18 to 2026-11-09 · Melodee 1.4–1.6.1 · Six users hit crackles and screeches with effects and several tracks (also [Melodee #67](https://github.com/keremimo/melodee/issues/67), [Melodee #78](https://github.com/keremimo/melodee/issues/78)). The fixes were lowering BUDGET in GLO, turning effects off or GUARD ON; one didn't know BUDGET applies to every project, one asked why GUARD is off by default, one heard notes vanish at a lower budget. "Principle of least surprise vs. screeches ?" · *declined: GUARD stays off; insert FX replaced by sends*

### 7.5 Changes made while playing arrive late, cut notes, or don't reach what is sounding
**Recurs:** Recurring · 5 users · 5 threads · stock, Felucca, X0X, fm1-dock.
**Skiff:** Not raised in Skiff.

- [Felucca D#233](https://github.com/hugelton/Felucca/discussions/233) · 2026-10-11 · Felucca 1.5.1 · Octave, chord-type and some synth changes apply only at the next note-on, so held notes can't be tweaked live; a second user raised the same in [Felucca D#257](https://github.com/hugelton/Felucca/discussions/257). "without having to release and retrigger them" · *open, no reply in either thread*
- [sequencer.de (post 3143329)](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3143329) · 2026-10-21 · stock V15/V16 · Filter and effects can't be changed while the sequencer plays, because they are stored with the sequence; the user installed another firmware within minutes. "Filter und Effekte werden mit der Sequenz gespeichert"
- [X0X #58](https://github.com/charlesvestal/fm1-x0x/issues/58) · 2026-12-03 · X0X 1.3.x · Noticeable lag between pressing a key and hearing the 303 at 130 BPM, even with the second core on. · *open*
- [fm1-dock #154](https://github.com/joakimeriksson/fm1-dock/issues/154) · 2026-11-30 · fm1-dock 1.0.x (ESQ-1 module) · Switching pages with the buttons often cuts notes, especially with external MIDI. "When I change between menus with the buttons, the notes often drop out." · *open*

### 7.6 Changing key live doesn't reach every track or the notes already sequenced
**Recurs:** Recurring · 4 users · 6 threads · Felucca, LOOM-8, Sloop, Skiff.
**Skiff:** Partly addressed: QNT SEQ maps a track's sequenced notes onto ROOT and SCALE as they play, SEQ+T also moves them by TRANSP (README › Scale keyboard, › Features), and chord follow moves one track with another's chords (README › Chord follow). A semitone transpose of all tracks at once ([Skiff #123](https://github.com/illuminus5/skiff/issues/123)) got no answer.

- [Skiff #123](https://github.com/illuminus5/skiff/issues/123) · 2026-11-17 · Skiff 2.7 · Asked for a live global tune; after being pointed to MENU › AUDIO › TUNE (±50 cents), explained they meant transposing every non-drum track in semitones on the fly. "to change the key of all the traks on the fly" · *closed after the TUNE answer; the follow-up got no reply*
- [Sloop #192](https://github.com/isod89/sloop-fm1/issues/192) · 2026-10-22 · Sloop 2.8 · Per-track transpose doesn't suit a groovebox; wants every track but the drums transposed together while running. "Transposing just a single track doesn't make much sense." · *open*
- [Felucca #37](https://github.com/hugelton/Felucca/issues/37) · 2026-10-05 · Felucca 1.0 · Changing ROOT or SCALE affected only the keys and new recordings, not the pattern already there. "defeats the point of scale if we cant change what we already have" · *fixed in 1.0.1: QNT = SEQ maps sequenced notes as they play*
- [Felucca #218](https://github.com/hugelton/Felucca/issues/218) · 2026-10-10 · Felucca 1.5 · Turning TRN left the recorded pattern unchanged; notes recorded while TRN is set are stored already transposed. · *1.6: QNT SEQ+T makes the sequence follow TRN*
- [Felucca #191](https://github.com/hugelton/Felucca/issues/191) · 2026-10-09 · Felucca 1.4.1 · With ARP HOLD on, changing TRN, ROOT, SCALE or QNT had no effect on the held notes. · *fixed in 1.5: the arp re-maps held keys every step*
- [LOOM-8 #49](https://github.com/charlesvestal/fm1-loom/issues/49) · 2026-11-28 · LOOM-8 0.19 · A track following the Conductor diatonically didn't snap to the scale at degree 0; the workaround (degree −7, played an octave up) was annoying. · *fixed on main*

### 7.7 Levels and sounds aren't at hand while playing
**Recurs:** Recurring · 4 users · 6 threads · Melodee, Optimist, h1, FMini-1.
**Skiff:** Not raised in Skiff: the GLO layer holds levels, solos, mutes and tap tempo, HOME and the MIXER show all six tracks, and Program Change loads a track's nth preset (README › Features).

- [Optimist #97](https://github.com/w0ts/optimist/issues/97) / [Optimist #123](https://github.com/w0ts/optimist/issues/123) · 2026-10-28 / 2026-10-29 · Optimist 0.2 · Wanted one page where K1–K4 set four track levels, like a 4-track recorder, and couldn't tell whether it existed; once added (OCT+ and HOME on the mixer), couldn't get the combo to work. "I didn't know if this is already available, I couldn't find it." · *fixed on main: OCT+ + HOME toggles the 4-track view*
- [h1 #63](https://github.com/jakehandy/h1/issues/63) · 2026-11-22 · h1 0.3.0 · Wanted a list of layers as tracks to see what runs and set volume, pan and mute, plus a MIDI channel per layer for a DAW. · *0.3.1 layer view and MIDI-file export; MIDI channel per layer not yet*
- [Melodee #25](https://github.com/keremimo/melodee/issues/25) · 2026-10-10 · Melodee 1.1 · Turning MASTER shows no level, so it can't be checked in the dark, and SELECT does nothing on HOME. "the Select button while youre on home screen doesnt do nothing" · *maintainer accepted a configurable HOME SELECT*
- [FMini D#20](https://github.com/ruppert/fmini-1/discussions/20) · 2026-11-04 · FMini-1 2.x · Wants a hold-HOME live mode with 16 presets on MIDI channels for quick sound changes, and built it in a fork. "easily switch presets during a live session" · *declined: program change and bank select suggested*

### 7.8 Punch-in effects don't behave the way performers want
**Recurs:** Recurring · 4 users · 5 threads · Felucca, Sloop, FM1 Open.
**Skiff:** Not raised in Skiff: the FX layer plays an effect while its key is held and latches it when the layer is locked; REPEAT and REVERSE start on the next sixteenth, and the macros come back over MENU › CONTROL › RETURN's time (README › The FX layer's keys).

- [Felucca D#291](https://github.com/hugelton/Felucca/discussions/291) · 2026-10-22 · Felucca 1.6.1+ · Asks why the punch-in effects became punch-in-punch-out, and says Sloop's work better when performing an arrangement. "more useable in an actual performance of the arrangement" · *open, no reply*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Wants the FX layer's spare sharp keys to choose which track the punch effects hit, and a quantize option so effects start in time. · *1.4: any white key holds any effect; per-track targeting not added*
- [Sloop #173](https://github.com/isod89/sloop-fm1/issues/173) · 2026-10-18 · Sloop 2.7.1 · The fade punch-in's speed can't be changed. "any way to change the fade key speed?" · *open; maintainer working on it*
- [M-VAVE forum (topic 21)](https://forum.m-vave.com/topic/21) · 2026-10-23 · FM1 Open · Asks for punch-in effects like Sloop's (also [Elektronauts #858](https://www.elektronauts.com/t/m-vave-fm-1/252170/858)).

### 7.9 The keyboard is limited as a live instrument (no split, no expression, solo keys share the chord octave)
**Recurs:** Recurring · 3 users · 4 threads · Felucca, Melodee, Skiff.
**Skiff:** Partly addressed: QUANTIZE SOLO (2.1, [Skiff #74](https://github.com/illuminus5/skiff/issues/74)) plays chords on the white keys and a single-note line on the black ones, and chord follow lets one track follow another's chords (README › Scale keyboard, › Chord follow). A separate octave for the black keys is open ([Skiff #173](https://github.com/illuminus5/skiff/issues/173), no reply). SELECT turns pages in Skiff (DESIGN.md rule 3).

- [Skiff #173](https://github.com/illuminus5/skiff/issues/173) · 2026-11-29 · Skiff 2.7.2 · Under QUANTIZE SOLO, the black-key solo notes change octave with the chord keys and clash with their range; wants a separate octave for bass or lead lines. "without stepping on the range of the triggered chord keys" · *open, no reply*
- [Melodee D#126](https://github.com/keremimo/melodee/discussions/126) · 2026-11-09 · Melodee 1.6.x · Coming from sloopDX's OMNI mode, wants key zones (black keys one track, white keys another), chord follow between tracks, and two tracks armed in one pass; today the keys play only the selected track. "two tracks would have to be armed at once" · *open*
- [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) · 2026-10-10 · Felucca 1.5.1 · Wants SELECT as an expressive control (velocity or mod wheel), not only for navigation. · *fixed in 1.6: SELECT = MODW (CC1) or VEL*

### 7.10 No way to tweak a sound for a moment and have it snap back
**Recurs:** Single · 1 user · 5 threads · Felucca.
**Skiff:** Not raised in Skiff: MOMENTARY (1.3) restores values turned with LFO held on HOME, a sound page, an FX page or the MIXER, OCT+ keeps them, and since 2.0 it shares one return time with the FX macros and PERFORM's throws (README › Features; DESIGN.md › One way back).

- [Felucca #195](https://github.com/hugelton/Felucca/issues/195) · 2026-10-09 · Felucca 1.4.1 · Holding LFO and turning reverb snapped back on the FX page but stuck on the MIXER page, so one gesture behaved two ways. "the parameter stays at the adjusted value instead of returning to its original value" · *fixed in 1.5.1: MIXER values jump back too*
- [Felucca #56](https://github.com/hugelton/Felucca/issues/56) · 2026-10-05 · Felucca 1.0.x · Asked for a modifier to change any parameter, such as the filter, for a moment and restore it on release, with a gesture to latch it (also [Felucca #55](https://github.com/hugelton/Felucca/issues/55)). "release the modifier and have the original value restored" · *partly: FX macros already restored; 1.4 MOMENTARY with LFO held*
- [Felucca D#72](https://github.com/hugelton/Felucca/discussions/72) · 2026-10-05 · Felucca 1.0.x · The same idea in Discussions: hold a modifier, turn a knob, let go to restore, optionally latch (also [Felucca D#73](https://github.com/hugelton/Felucca/discussions/73)). · *fixed in 1.4: MOMENTARY (hold LFO; OCT+ keeps)*

## 8. Feedback and legibility

**Synthesis.** Reading the screen is the most common complaint in this theme: 21 users across Felucca, Melodee, Sloop, Skiff and the forums say text is too small or pages too crowded, ten want the screen mirrored to a phone or computer, and blind users ask for screen-reader output in 17 threads. The LEDs come next: on the black FM-1 unlit buttons can't be read (14 users), users want the keys to show the scale (13) and the notes being played, and LEDs that blink or flash read as faults. A third strand is state the screen leaves out or gets wrong: battery level (10 users across seven firmwares), wrong or stale values, which sound is loaded, toggle and octave state, and settings that silently change the sound. Skiff has fixed nearly every report filed against it in this theme (battery, page numbers, sound names on HOME, SCALE LEDS brightness, REC under inverted LEDs, the editor's Screen tab), and DESIGN.md rules 2, 6, 9 and 11 write many of these lessons down. Still open in Skiff: screen-reader output (#105), wider text (#151), a theme readable on every page (#113), notes shown on FEEL (#66) and a standby LED (#98).

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 8.1 | Text too small, screens too crowded | Frequent · 21 users · 38 threads | Felucca, Melodee, Sloop, Skiff, X0X, Jiant, Shrub, others | Partly addressed |
| 8.2 | Unlit buttons unreadable on the black FM-1 | Frequent · 14 users · 15 threads | Felucca, Sloop, Sloop 3, Clipper, Hortator, FM1 Open, stock | Addressed |
| 8.3 | Keys don't show the scale | Frequent · 13 users · 12 threads | Felucca, Sloop, Sloop 3, ChoralRoot, h1, Skiff | Addressed |
| 8.4 | Themes low-contrast or washed out | Frequent · 12 users · 12 threads | Felucca, LOOM-8, Hortator, Sloop, Sloop 3, Skiff | Partly addressed |
| 8.5 | Screen wanted on a bigger display | Frequent · 10 users · 18 threads | Felucca, Sloop, Skiff, DUB-1, stock V16, Elixir | Addressed |
| 8.6 | No battery level, or a hidden one | Frequent · 10 users · 10 threads | Melodee, ChoralRoot, AMB-1, FM1 Open, Sloop, Sloop 3, Skiff | Addressed |
| 8.7 | Values wrong, stale, truncated or jumpy | Frequent · 10 users · 10 threads | Felucca, FM1 Open, X0X, ChoralRoot, Sloop, Skiff | Addressed |
| 8.8 | States not shown or shown misleadingly | Frequent · 7 users · 12 threads | Melodee, ChoralRoot, fm1-sampler, Sloop, Skiff | Partly addressed |
| 8.9 | LEDs or screen blink and flash | Frequent · 7 users · 10 threads | Felucca, Sloop, Optimist, Skiff | Partly addressed |
| 8.10 | Settings silently change the sound | Frequent · 7 users · 9 threads | Sloop, Sloop 3, ChoralRoot, Skiff | Partly addressed |
| 8.11 | Screens inconsistent between pages | Frequent · 6 users · 9 threads | Felucca, Sloop, Sloop 3, Skiff | Addressed |
| 8.12 | Keys don't show the notes played | Frequent · 6 users · 8 threads | Felucca, h1, Sloop 3 | Addressed |
| 8.13 | Text where a picture is wanted | Recurring · 5 users · 8 threads | Felucca, LOOM-8, h1 | Not raised in Skiff |
| 8.14 | Can't tell which track or sound is selected | Recurring · 5 users · 5 threads | Felucca, Melodee, Skiff | Addressed |
| 8.15 | Right key hard to find on key-mapped layers | Recurring · 5 users · 5 threads | Felucca, Sloop | Not raised in Skiff |
| 8.16 | Dark screen gives no sign of life | Recurring · 5 users · 3 threads | Skiff, Firmware Hub | Partly addressed |
| 8.17 | Labels don't say what a control does | Recurring · 4 users · 5 threads | Felucca, Melodee | Addressed |
| 8.18 | Step contents hard to read while editing | Recurring · 4 users · 5 threads | Felucca, X0X, Sloop 3, Skiff | Partly addressed |
| 8.19 | Raw numbers or codes instead of names | Recurring · 4 users · 4 threads | LOOM-8, Melodee, Sloop | Not raised in Skiff |
| 8.20 | No screen-reader output for blind users | Recurring · 4 users · 20 threads | Felucca, Sloop, Skiff, X0X, Hortator, Melodee, FMini, others, RemoteFM1, rhythmer, CoralFlower | Open in Skiff |
| 8.21 | SPEAKER setting misleads | Recurring · 3 users · 6 threads | Felucca, Melodee, Sloop 3 | Partly addressed |
| 8.22 | Animation and decoration get in the way | Recurring · 3 users · 4 threads | Felucca, Skiff | Partly addressed |

### 8.1 Text is too small, and pages too crowded, to read on the device
**Recurs:** Frequent · 21 users · 38 threads · Felucca, Melodee, Sloop, Skiff, X0X, Jiant, Shrub, Groove OS and custom firmwares in general.
**Skiff:** Partly addressed: DESIGN.md rule 9 sets a legibility floor (values in large numerals, no hairline glyph details; it cites Felucca D#80 and #50), and MENU › DISPLAY › LARGE grows the knob cards with values about twice the size (README › Menu); wider, more readable text by showing eight tracks four to a page is noted but needs memory ([Skiff #151](https://github.com/illuminus5/skiff/issues/151)).

- [Skiff #151](https://github.com/illuminus5/skiff/issues/151) · 2026-11-17 · Skiff 2.7 · Asked for eight tracks shown four per page, partly so labels get more width and become easier to read. "The text of the page would be wider and more easily readable." · *open: noted, needs memory first*
- [Felucca D#80](https://github.com/hugelton/Felucca/discussions/80) · 2026-10-04 · Felucca 1.0 · Found the on-screen text very hard to read because of its size and offered to contribute accessible screens. "I find the text really hard to read" · *fixed in 1.0.3: LARGE ON gives taller cards with values about twice the size; lists, piano roll, drum grid and SONG keep the small layout*
- [Felucca #15](https://github.com/hugelton/Felucca/issues/15) · 2026-10-04 · Felucca ~1.0 · The same reporter, in the issue tracker, sketched a layout with bigger text and smaller graphics. · *changed in 1.0: a clearer font and HI-CON and MONO palettes; a LARGE option followed*
- [Felucca D#80](https://github.com/hugelton/Felucca/discussions/80) · 2026-10-06 · Felucca 1.0.2 · A user with normal sight needed a magnifying glass to see that the header's circled Roman numerals were track numbers. "it took a magnifying glass to realise that it was track numbers"
- [Felucca #50](https://github.com/hugelton/Felucca/issues/50#issuecomment-6000616006) · 2026-10-05 · Felucca 1.0.x · Roman-numeral track numbers were unreadable because their thin strokes blur together at this size. "fine details are aliasing into each other" · *fixed in 1.0.2: plain digits*
- [Felucca D#122](https://github.com/hugelton/Felucca/discussions/122) · 2026-10-07 · Felucca ~1.0.5 · Because the screen and controls are so small, the user drives Felucca from an AI agent over the editor protocol to save time and eyesight. "it is really hard to see the thing with the small screen"
- [Felucca #251](https://github.com/hugelton/Felucca/issues/251) · 2026-10-13 · Felucca 1.6 · With LARGE on, knob values switched between big and small digits as their length changed, on HOME and most layers. "Some values change size" · *fixed in 1.6.1: one size per knob for its whole range*
- [Melodee #43](https://github.com/keremimo/melodee/issues/43) · [Melodee #24](https://github.com/keremimo/melodee/issues/24) · [Melodee #92](https://github.com/keremimo/melodee/issues/92) · [Melodee #123](https://github.com/keremimo/melodee/issues/123) · 2026-10-11 to 2026-11-07 · Melodee 1.0–1.6.1 · Five users: one needed a magnifying glass, one couldn't read the letters on a train, one called dropping the larger font in a release candidate a step backwards, and a low-vision user streamed the screen to a tablet. "I am actually having to use a magnifying glass to read things." · *fixed: larger fonts in 1.1 and 1.4, kept in 1.6; the big-screen build stayed unofficial*
- [Sloop #213](https://github.com/isod89/sloop-fm1/issues/213) · [Sloop #246](https://github.com/isod89/sloop-fm1/issues/246) · 2026-10-26 / 2026-11-04 · Sloop ~2.8.1–2.8.4 · Asks for larger or bolder fonts because the small text strains the eyes within minutes. "After 10 min Im done with my eyes" · *open; on the maintainer's list*
- [Elektronauts #388](https://www.elektronauts.com/t/m-vave-fm-1/252170/388) · 2026-10-14 · custom firmwares in general · The screen is about the size of an SD card and many firmwares use tiny fonts and cram too much in; later posts add that Felucca-style large, high-contrast modes are still not big enough and that most Felucca-derived firmwares try to do too much. "some of the firmwares use tiny fonts, and cram too much in"
- [Elektronauts #393](https://www.elektronauts.com/t/m-vave-fm-1/252170/393) · 2026-10-16 · Groove OS, Sloop · Finds Sloop easy because of its bigger UI, and Groove OS's text far too small.
- [Elektronauts #524](https://www.elektronauts.com/t/m-vave-fm-1/252170/524) · 2026-10-23 · Sloop, X0X · Impressed by both but finds them too dense for the screen; asks for firmwares easier on older eyes. "I don't want a DAW squished into a 2cm screen"
- [Elektronauts #526](https://www.elektronauts.com/t/m-vave-fm-1/252170/526) · 2026-10-23 · custom firmwares in general · Many firmwares look good in browser emulators but are unusable on the hardware for this user's eyes; two are singled out as legible. "useless with my eyes once I get them on the actual hardware"
- [Elektronauts #540](https://www.elektronauts.com/t/m-vave-fm-1/252170/540) · 2026-10-25 · custom firmwares in general · Most firmwares are either too small to read or overcomplicate what should be simple; a reply recommends one firmware for poor eyesight. "the screen is too small or it overcomplicate something that I want simple"
- [Elektronauts #734](https://www.elektronauts.com/t/m-vave-fm-1/252170/734) · 2026-11-02 · general · Puts readability first on a wish list, and later looks for a simpler four-track firmware for a friend with presbyopia.
- [Elektronauts #739](https://www.elektronauts.com/t/m-vave-fm-1/252170/739) · 2026-11-02 · general · A firmware developer says he too wants a bigger screen, on a future model. "my old man eyes would kill for a bigger screen"
- [Elektronauts #880](https://www.elektronauts.com/t/m-vave-fm-1/252170/880) · 2026-11-07 · Jiant · Jiant's large mode barely enlarges the text because the screen still carries knob labels, percentages, a slider and sub-menu names. "Large mode isn't great. Not much bigger." · *open: the developer will try a BIG mode*
- [Elektronauts #1095](https://www.elektronauts.com/t/m-vave-fm-1/252170/1095) · 2026-11-18 · Shrub 1.13–1.14 · Before Shrub 1.14 some values could not be read even with magnifying glasses. "before I couldn't read some values even with magnifying glasses" · *fixed in Shrub 1.14: larger text after repeated requests*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145037) · 2026-10-25 · some custom firmwares · Likes the hardware; the main problem is far-too-tiny text on some firmwares.
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145077) · 2026-10-25 · custom firmwares in general · Nothing has stayed installed: packing the small display so full takes away the wish to play; hopes for narrower firmwares with sane UI and legible fonts.

### 8.2 On the black FM-1, unlit buttons can't be read, and light settings are too dim or hard to find
**Recurs:** Frequent · 14 users · 15 threads · Felucca, Sloop, Sloop 3, Clipper, Hortator, FM1 Open, stock firmware.
**Skiff:** Addressed: DESIGN.md rule 6 makes idle buttons glow so the black unit's labels stay readable (it cites Felucca #35 and Sloop #10), and MENU › DISPLAY › LEDS offers OFF, DIM LO, DIM HI (the default) and INV (README › Menu). Not raised in Skiff's tracker.

- [Felucca #35](https://github.com/hugelton/Felucca/issues/35) · 2026-10-05 · Felucca 1.0 · On the black FM-1, unselected buttons were almost impossible to find in low light; asked for a configurable backlight. "the buttons are almost impossible to discern in lower light" · *fixed in 1.0.1: idle button and key LEDs glow dim; LEDS INV for the stock look*
- [Sloop #10](https://github.com/isod89/sloop-fm1/issues/10) · 2026-10-05 · Sloop ~2.2 · The stock firmware lights the mode buttons by default; without that, the black unit's labels can't be read. "they're not readable without lights enabled" · *maintainer working on it; a light setting existed by 2.7, still too dim for some*
- [Sloop #32](https://github.com/isod89/sloop-fm1/issues/32) · 2026-10-06 · Sloop ~2.3 · Black-pad models have no white labels, so unlit buttons can't be read; asks for all twelve lit as in the stock firmware. "on some of the devices you can't read them if they are off" · *closed without comment*
- [Sloop #78](https://github.com/isod89/sloop-fm1/issues/78) · 2026-10-08 · Sloop ~2.4 · In darker rooms the buttons are hard to tell apart; after a change, a second user still found a black-key unit very dark. "When using FM1 in darker rooms, its hard to see which button is which." · *changed, apparently implemented; still too dim for one user*
- [Sloop #163](https://github.com/isod89/sloop-fm1/issues/163) · 2026-10-17 · Sloop 2.7 · Even on the High light setting the button text is hard to read; another owner finds Low enough, so needs differ. "Even with light setting High, its dificult to really  see the buttons text." · *open*
- [Sloop #290](https://github.com/isod89/sloop-fm1/issues/290) · 2026-11-29 · Sloop ~2.8.5 · Compared with stock V16 the backlight is much too weak and the function labels can't be read in daylight; also wants an inverted option. · *open*
- [Sloop3 #23](https://github.com/isod89/sloop3-fm1/issues/23) · 2026-11-22 · Sloop 3.4.x · An owner of a dark-button unit asked how to turn the backlight on; another user pointed to the light menu under hold HOME. · *answered by another user: the setting exists*
- [Clipper #34](https://github.com/isod89/clipper-fm1/issues/34) · 2026-10-29 · Clipper 1.2–1.3 · Only the selected button is lit, so on the black case finding the right one takes repeated pressing; a second user agreed. "Cue much button pressing trying to find the one I want." · *closed, pointing to the light setting (Clipper #13)*
- [Hortator #5](https://github.com/DeadActive/hortator/issues/5) · 2026-10-15 · Hortator ~0.22 · Asked for a setting that keeps inactive keys dimly lit, as Felucca does. · *fixed*
- [fm1_open #30](https://github.com/m-vave/fm1_open/issues/30) · 2026-12-02 · FM1 Open V14 · The twelve dark function buttons are hard to identify on the black unit; proposes a soft pulse when inactive and full light when active. "the dark function buttons are quite difficult to see and identify" · *open*
- [Elektronauts #49](https://www.elektronauts.com/t/m-vave-fm-1/252170/49) · 2026-06-30 · stock firmware · On the all-black FM-1 the button labels can't be read, so the user bought a second unit in a lighter colour; sequencer.de users describe the same. "On the black one it's impossible to read those labels" · *changed: one owner recalls black-unit backlighting was adjusted after feedback*

### 8.3 The keys don't show the current scale
**Recurs:** Frequent · 13 users · 12 threads · Felucca, Sloop, Sloop 3, ChoralRoot, h1, Skiff.
**Skiff:** Addressed: MENU › CONTROL › SCALE LEDS shows the selected track's scale on the keys all the time, half lit with the root fully lit (README › Menu); 2.7.1 made them about five times brighter after a user found them barely visible ([Skiff #108](https://github.com/illuminus5/skiff/issues/108)). That user had not known the setting existed (see 9.3).

- [Skiff #108](https://github.com/illuminus5/skiff/issues/108) · 2026-11-07 · Skiff 2.2, then 2.7 · Asked for an option that lights the scale's keys without snapping notes; pointed to SCALE LEDS, the user had not known about it and then found it barely visible, with no distinct root. "I didn’t know about SCALE LEDS." · *fixed in 2.7.1: scale keys at mid brightness, root fully lit*
- [Felucca D#5](https://github.com/hugelton/Felucca/discussions/5) · 2026-10-03 · Felucca 1.0.0 · In scale mode the black keys replayed the neighbouring white key where silence was expected, and the played note wasn't shown on screen. "i would expect black keys to be silent" · *fixed: an existing setting (QNT = WHITE); keys light for played notes since 1.0.1*
- [Felucca D#127](https://github.com/hugelton/Felucca/discussions/127) · 2026-10-07 · Felucca 1.0.5 · The scale showed on the keys only while SCL was held; a constant display helps when composing or playing along. "it helps a lot if you're composing or playing along" · *fixed in 1.1.5: SCALE LEDS, off by default*
- [Sloop #139](https://github.com/isod89/sloop-fm1/issues/139) · [Sloop #181](https://github.com/isod89/sloop-fm1/issues/181) · [Sloop #253](https://github.com/isod89/sloop-fm1/issues/253) · 2026-10-15 to 2026-11-09 · Sloop 2.6–2.8.5 · Six users want the scale lit passively when it isn't mapped to the white keys, not only while SEL is held; several say it helps them learn. · *open, no maintainer reply*
- [ChoralRoot #61](https://github.com/Quixotic7/ChoralRootFM1/issues/61) · [ChoralRoot #54](https://github.com/Quixotic7/ChoralRootFM1/issues/54) · [ChoralRoot #82](https://github.com/Quixotic7/ChoralRootFM1/issues/82) · 2026-11-12 to 2026-12-02 · ChoralRoot 0.41–0.46 · A played chord showed only its last note on screen; others want in-key keys highlighted and dim LEDs left as a harmonic guide after a chord is released. "the screen simply reflects the last note played" · *#61 fixed in 0.44; #54 and #82 open*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · H1 before 0.4.0 · Misses key lights for the scale, while the sequence is shown on the keys on every page. "sequence is shown on keys in all pages, disturbing" · *fixed in H1 0.4.0: scale lights*

### 8.4 Themes are low-contrast, or colours wash out on the real screen
**Recurs:** Frequent · 12 users · 12 threads · Felucca, LOOM-8, Hortator, Sloop, Sloop 3, Skiff.
**Skiff:** Partly addressed: DESIGN.md rule 9 calls for true-black and high-contrast palettes, and Skiff has a HI-CON theme plus CUSTOM colours set from the editor (1.4, [Skiff #27](https://github.com/illuminus5/skiff/issues/27); README › Themes); the report that no theme stays readable on every page is open, with the maintainer asking which screens ([Skiff #113](https://github.com/illuminus5/skiff/issues/113)). Faded colours on newer panels are not raised in Skiff.

- [Skiff #113](https://github.com/illuminus5/skiff/issues/113) · 2026-11-09 · Skiff 2.2 · On the real screen none of the colour themes stays clear across all pages. "none remain consistently clear and easy to read across all the different interfaces" · *open: maintainer suggests HI-CON, LARGE or a custom theme and asked for photos*
- [Felucca #50](https://github.com/hugelton/Felucca/issues/50) · 2026-10-05 · Felucca 1.0.x · Users missed 0.9's black background with tinted lines; another suggested separate theme and tint options, greyscale and high contrast among them. "I really miss the old aesthetic" · *changed in 1.0.2: NIGHT (true black) and MONO palettes, a LINE style*
- [Felucca #57](https://github.com/hugelton/Felucca/issues/57) · 2026-10-05 · Felucca 1.0.x · Preferred 0.9's black-and-white look with small colour accents and asked for it back. · *changed in 1.0.2: LINE style, MONO and NIGHT palettes*
- [Felucca #334](https://github.com/hugelton/Felucca/issues/334) · 2026-11-22 · Felucca 1.8.3 · Custom colours came out inconsistent, with boxes merging into the background and menu text hard to read; another owner saw washed-out reds even on built-in palettes on a newer unit. "text and symbols can become hard to read in other menus" · *fixed: the editor sent colours in the wrong order; 1.8.4 sends the full panel setup to newer units*
- [LOOM-8 #3](https://github.com/charlesvestal/fm1-loom/issues/3) · 2026-10-21 · LOOM-8 ~0.6 · Both themes are flat and hard to read; asked for high-contrast themes for bad light. "The two themes are a little flat an hard to read." · *maintainer promised a black-and-white theme*
- [Hortator #35](https://github.com/DeadActive/hortator/issues/35) · 2026-11-29 · Hortator ~0.26 · The themes' contrast is poor even on an older unit; asked for white on black. "the contrast is poor in general" · *open*
- [Sloop #269](https://github.com/isod89/sloop-fm1/issues/269) · [Sloop3 #46](https://github.com/isod89/sloop3-fm1/issues/46) · 2026-11-19 / 2026-11-30 · Sloop 2.8.5, Sloop 3.4.x · Four users of newer units: the panel is left at its reset gamma, so greys turn white and the drum velocity colours look identical. "hardly useable like this" · *open; a community patch was tested*
- Related requests: [Felucca #244](https://github.com/hugelton/Felucca/issues/244) a personal UI palette defined in the web editor (fixed in 1.6) — see requests.md

### 8.5 The screen is too small; users want it shown on a phone, tablet or computer
**Recurs:** Frequent · 10 users · 18 threads · Felucca, Sloop, Skiff, DUB-1, stock V16, Elixir.
**Skiff:** Addressed: 2.6 added the editor's Screen tab, which draws the FM-1's screen large on a computer or an Android tablet in Chrome, and 2.7 added full screen and clickable Controls round it ([Skiff #103](https://github.com/illuminus5/skiff/issues/103); README › The web editor).

- [Skiff #103](https://github.com/illuminus5/skiff/issues/103) · 2026-11-04 · Skiff 2.2 · Asked to see the tiny screen on an Android device; another user suggested a simulated screen in the editor. "It would help greatly given the FM1's screen is so tiny." · *first not planned; fixed in 2.6 (Screen tab), with Controls in 2.7*
- [Felucca D#288](https://github.com/hugelton/Felucca/discussions/288) · 2026-10-22 · Felucca 1.6.1+ · The 240x240 panel is hard to read or sits low in a setup; proposes streaming the screen over USB to a companion app or the web editor. "anyone who finds the 240×240 panel hard to read" · *open, no reply*
- [Sloop #37](https://github.com/isod89/sloop-fm1/issues/37) · [Sloop #117](https://github.com/isod89/sloop-fm1/issues/117#issuecomment-6134381051) · 2026-10-07 / 2026-10-12 · Sloop ~2.3–2.6 · Three users want the screen shown 1:1 on a phone; one, whose LCD died, notes the editor lacks the recording screens. "puts FM-1's small screen on the larger screen of an Android phone" · *open; maintainer: the app side needs more work*
- [Sloop #236](https://github.com/isod89/sloop-fm1/issues/236) · [Sloop #248](https://github.com/isod89/sloop-fm1/issues/248) · 2026-11-01 / 2026-11-07 · Sloop 2.8.4–2.8.5 · A low-vision user built a mirror app and a big-screen fork, and offers the screen-over-SysEx code for large or high-contrast viewing. "the FM-1's 1.54-inch screen is hard for me to read" · *open, no maintainer reply*
- [fm1_open #18](https://github.com/m-vave/fm1_open/issues/18) · 2026-11-04 · stock V16 · The same user offered a screen-mirror module to the official firmware so people with low vision can view the screen large. · *open*
- [Elektronauts #1285](https://www.elektronauts.com/t/m-vave-fm-1/252170/1285) · 2026-12-01 · Elixir · The screen is too small for this user's eyes, so he changed the firmware to mirror the display into a browser and submitted it upstream; others point to big-screen builds of several firmwares. · *changed: the Elixir developer will merge it*
- Related requests: [Felucca D#220](https://github.com/hugelton/Felucca/discussions/220) a phone over USB as a larger display (open); [fm1-dub #18](https://github.com/sbegueria/fm1-dub/issues/18) the FM-1 Screen Mirror module, also for live use (open) — see requests.md

### 8.6 No battery level, or one that is hard to find
**Recurs:** Frequent · 10 users · 10 threads · Melodee, ChoralRoot, AMB-1, FM1 Open, Sloop, Sloop 3, Skiff.
**Skiff:** Addressed: since 1.2.1 the header shows the battery at every level, charging on USB ([Skiff #5](https://github.com/illuminus5/skiff/issues/5); DESIGN.md › Visual tokens › Header).

- [Skiff #5](https://github.com/illuminus5/skiff/issues/5) · 2026-10-16 · Skiff 1.2 · The battery icon appeared only at the lowest level or on USB, so the charge was unknown the rest of the time. "Battery indicator only showing up on lowest level" · *fixed in 1.2.1 (before, hidden on purpose to leave room for the page name)*
- [Melodee #49](https://github.com/keremimo/melodee/issues/49) · [Melodee #25](https://github.com/keremimo/melodee/issues/25) · [Melodee D#84](https://github.com/keremimo/melodee/discussions/84) · 2026-10-11 to 2026-10-30 · Melodee 1.3.5–1.5.1 · Three users found no battery level on any screen; one took a USB or low-battery icon for a gauge that never showed charging. "I can't seem to find a battery level indicator on the screens" · *open, waiting for battery calibration*
- [ChoralRoot #17](https://github.com/Quixotic7/ChoralRootFM1/issues/17) · 2026-10-14 · ChoralRoot 0.19 · Couldn't find the battery level; it was only in global settings because a battery on every screen looked bad. "Any reason there's no way to tell your battery level?" · *declined: stays in global settings*
- [AMB-1 #9](https://github.com/charlesvestal/fm1-amb/issues/9) · 2026-10-30 · AMB-1 1.3 · Using it with young children, the user couldn't find a battery level. · *fixed in 1.3.1: a three-bar battery with a charging bolt*
- [fm1_open #13](https://github.com/m-vave/fm1_open/issues/13) · 2026-10-25 · FM1 Open V14 · No battery level anywhere. · *open*
- [M-VAVE forum](https://forum.m-vave.com/topic/4) · 2026-10-27 · FM1 Open · Asks for a battery indicator, alongside a richer FX page.
- [Sloop #54](https://github.com/isod89/sloop-fm1/issues/54) · [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-10-07 / 2026-11-16 · Sloop ~2.3, Sloop 3.3.7 · Wants the battery level somewhere unobtrusive such as the About page; in Sloop 3.3.7 the bottom line no longer shows it. "I don't want it to take up any screen real estate"

### 8.7 Displayed values are wrong, stale, truncated or jumpy
**Recurs:** Frequent · 10 users · 10 threads · Felucca, FM1 Open, X0X, ChoralRoot, Sloop, Skiff.
**Skiff:** Addressed: Skiff's one report was fixed in 2.0.2, which highlights only the selected route's row on the MOD grid ([Skiff #61](https://github.com/illuminus5/skiff/issues/61)). The other reports are against other firmwares and not raised in Skiff.

- [Skiff #61](https://github.com/illuminus5/skiff/issues/61) · 2026-10-26 · Skiff 2.0.1 · Selecting route 8 on the MOD routing grid also lit the fixed ENV › AMP cell, which was confusing. · *fixed in 2.0.2*
- [Felucca #31](https://github.com/hugelton/Felucca/issues/31) · 2026-10-05 · Felucca 0.9/1.0 · Swing showed as a share of 127, so 100 read 79 %, and track and global swing added up past 100, giving more swing than either control showed. · *fixed in 1.0*
- [Felucca #157](https://github.com/hugelton/Felucca/issues/157) · 2026-10-08 · Felucca 1.1.5 · Changing SCREEN OFF didn't update its row until the user left the tab and came back; a second user reported the same. "You have to switch submenus and go back to Display to see the change" · *fixed in 1.1.5.1*
- [Felucca D#259](https://github.com/hugelton/Felucca/discussions/259) · 2026-10-14 · Felucca 1.6 · In FM6's FIXED operator mode the values cycle 1, 10, 100, 1000 Hz and then 1 again, which reads as repeated values. · *open, no reply*
- [fm1_open #8](https://github.com/m-vave/fm1_open/issues/8) · 2026-10-20 · FM1 Open V14 · The DX7 track's EDIT showed only two digits, so patches beyond 99 were misnumbered. · *fixed in source: three digits*
- [X0X #3](https://github.com/charlesvestal/fm1-x0x/issues/3) · 2026-10-06 · X0X 0.10.1-beta · The tempo on screen jittered while following TRS clock although playback was steady. "The tempo shown on screen keeps jumping while slaved." · *fixed: display smoothed*
- [ChoralRoot #23](https://github.com/Quixotic7/ChoralRootFM1/issues/23) · [ChoralRoot #39](https://github.com/Quixotic7/ChoralRootFM1/issues/39) · 2026-10-18 / 2026-11-02 · ChoralRoot 0.2x–0.29 · Notes from a MIDI keyboard play but the screen shows nothing; under external clock the tempo jumps by 1 BPM when touched, and a second user asks for a read-only clock display. "it plays the note but does not update the display" · *#23 open; #39 fixed in 0.37*
- [Sloop #64](https://github.com/isod89/sloop-fm1/issues/64) · 2026-10-08 · Sloop 2.4.1 · The drum level dial's needle ran opposite to what was heard, with hard on the left. · *fixed in the next update*

### 8.8 A state isn't shown, or is shown misleadingly (toggles, transport, recording, octave)
**Recurs:** Frequent · 7 users · 12 threads · Melodee, ChoralRoot, fm1-sampler, Sloop, Skiff.
**Skiff:** Partly addressed: an armed REC breathes under LEDS INV (2.7, [Skiff #134](https://github.com/illuminus5/skiff/issues/134)); the header drops the word OCT, or the octave, rather than cover the BPM (2.0.3, [Skiff #70](https://github.com/illuminus5/skiff/issues/70)); per DESIGN.md › LEDs, PLAY is lit green while playing, REC while a track is armed, and OCT± show the octave. On/off badges for toggle values and a volume overlay are not raised in Skiff.

- [Skiff #134](https://github.com/illuminus5/skiff/issues/134) · 2026-11-14 · Skiff 2.6 · With LEDS INV, used in dark rooms, an armed REC showed unlit, so recording looked off. "Record led off while recording on inverted LEDs is unintuitive." · *fixed in 2.7: an armed REC breathes*
- [Skiff #70](https://github.com/illuminus5/skiff/issues/70) · 2026-10-27 · Skiff 2.0.2 · On pages with long titles (FM6 OPERATOR), the octave indicator was drawn over the BPM. "the octave text gets overlaid with the BPM text" · *fixed in 2.0.3 by a contributor's PR*
- [Melodee #39](https://github.com/keremimo/melodee/issues/39) · 2026-10-13 · Melodee 1.3.1 · On/off parameters show no badge or colour, so users scroll back and forth to work out the state while shaping sounds or playing live. "requiring the user to scroll back and forth to deduce the current state" · *fixed for 1.4*
- [Melodee #24](https://github.com/keremimo/melodee/issues/24) · 2026-10-10 · Melodee 1.0 · The header is crowded with redundant track information; when the octave badge appears the page indicator disappears, and the footer only repeats the preset name. · *fixed in 1.1*
- [Melodee D#71](https://github.com/keremimo/melodee/discussions/71) · 2026-10-19 · Melodee 1.4 · The PLAY/STOP LED shows red and green together; proposes green when stopped and red while running. "green when stopped (as the button is then play)" · *open; maintainer reluctant but agrees*
- [ChoralRoot #53](https://github.com/Quixotic7/ChoralRootFM1/issues/53) · [ChoralRoot #55](https://github.com/Quixotic7/ChoralRootFM1/issues/55) · [ChoralRoot #56](https://github.com/Quixotic7/ChoralRootFM1/issues/56) · 2026-11-12 · ChoralRoot 0.41 (SMK-37 build) · The lock pad's LED is lit when lock is off, the drawn keyboard doesn't match the controller's range, and the arp view shows the whole chord rather than the stepping notes. "Seems counter intuitive and it's was a bit confusing to me" · *open*
- [fm1-sampler #3](https://github.com/ferluht/fm1-sampler/issues/3) · 2026-11-03 · fm1-sampler 0.37 · Nothing on screen shows the octave shift; a knob on another page does nothing. "no visual feedback or indication on screen showing the current octave shift" · *open*
- [Sloop #134](https://github.com/isod89/sloop-fm1/issues/134) · 2026-10-14 · Sloop ~2.6 · The stock firmware blinks OCT to show how far you've shifted; Sloop shows it only on some pages' top bar. "the blinking makes it easy to keep track" · *open*
- Related requests: [Sloop #19](https://github.com/isod89/sloop-fm1/issues/19) a master volume overlay shown only while MASTER turns, as in the stock firmware — see requests.md

### 8.9 LEDs or the screen blink and flash, which annoys or looks like a fault
**Recurs:** Frequent · 7 users · 10 threads · Felucca, Sloop, Optimist, Skiff.
**Skiff:** Partly addressed: DESIGN.md rule 6 says LEDs breathe and never blink, and that nothing is shown only on an LED (it cites Felucca #119 and Sloop #62); the GLO fader flash was fixed in 1.2.1 ([Skiff #15](https://github.com/illuminus5/skiff/issues/15)). Skiff's docs say nothing about LED flicker during saves (Felucca #197, #236).

- [Skiff #15](https://github.com/illuminus5/skiff/issues/15) · 2026-10-16 · Skiff 1.2 · In GLO, turning ALGORITHM to change track made the whole fader area flash. "flashes every time it is changed with 'Algorithm'" · *fixed in 1.2.1: only the gaps are redrawn*
- [Felucca #28](https://github.com/hugelton/Felucca/issues/28) · 2026-10-04 · Felucca 0.9 · Button LEDs blinked far too fast. · *fixed in 1.0: steady LEDs*
- [Felucca #119](https://github.com/hugelton/Felucca/issues/119) · 2026-10-07 · Felucca 1.0.3.1 · With a secondary window locked open, the key LEDs blinked constantly, which is annoying in a dim room. "it becomes annoying when you're not in a well-lit room" · *fixed in 1.0.5: keys breathe softly instead; user confirmed*
- [Felucca #197](https://github.com/hugelton/Felucca/issues/197) · 2026-10-09 · Felucca 1.4.1 · Every detent of the LIST knob on PRESETS made the whole LED panel flash. "When changing the K4 (List) parameter on the Presets page, all LEDs flash." · *fixed in 1.5.1: the setting is saved once, not on every detent*
- [Felucca #236](https://github.com/hugelton/Felucca/issues/236) · 2026-10-11 · Felucca 1.5.1 · The panel flashed rapidly some seconds after playing; it happened only with autosave on, because each write pauses the LED scan. · *changed in 1.6; the reporter says it persists and keeps autosave off*
- [Felucca #181](https://github.com/hugelton/Felucca/issues/181) · 2026-10-08 · Felucca 1.0.5.1 · Turning PRESETS in GLO made the mixer flash between redraws. · *fixed in 1.4*
- [Sloop #62](https://github.com/isod89/sloop-fm1/issues/62) · 2026-10-07 · Sloop ~2.4 · With low key lighting, the keys sometimes flashed at full brightness for a second; the user reported a bug, but it was the autosave confirmation, which nothing on screen explained. "sometimes It flashes like a second on max brightness" · *declined as a bug: by design*
- [Optimist #121](https://github.com/w0ts/optimist/issues/121) · 2026-10-29 · Optimist 0.2 · The whole screen blinked black about a second after a popup closed or a note name timed out. · *fixed: popups close without clearing the screen*

### 8.10 A setting silently changes the sound, and nothing on screen says why
**Recurs:** Frequent · 7 users · 9 threads · Sloop, Sloop 3, ChoralRoot, Skiff.
**Skiff:** Partly addressed: Skiff's one report was answered in 1.2.1 by letting the LFO run free on drum tracks and dimming PHASE and FADE there ([Skiff #9](https://github.com/illuminus5/skiff/issues/9)), and MENU › SYSTEM › RESET SETTINGS puts every MENU setting back as a new unit has it (README › Menu). The general case, a saved setting changing the sound unseen, is not raised in Skiff.

- [Skiff #9](https://github.com/illuminus5/skiff/issues/9) · 2026-10-16 · Skiff 1.2 · Changing the LFO page on DRUM and DRUM-X tracks had no audible effect; the user expected it to be disabled, as ENV is on drums. "Changing the values doesnt change the sound." · *fixed in 1.2.1*
- [Sloop #114](https://github.com/isod89/sloop-fm1/issues/114) · [Sloop #122](https://github.com/isod89/sloop-fm1/issues/122) · [Sloop #215](https://github.com/isod89/sloop-fm1/issues/215) · 2026-10-11 to 2026-10-26 · Sloop 2.6–2.8.1 · Hiss turned out to be a master DUST setting saved with projects and the autosave, so it can return from older work; a second case points to TEXTURE; a third user changed a setting, forgot which, and had no sound even after reinstalling. "forgot what setting I adjusted and now no sound coming out" · *#114 resolved by the user; #122 open; #215 closed without comment*
- [Sloop #164](https://github.com/isod89/sloop-fm1/issues/164) · 2026-10-17 · Sloop 2.7.1 · The drum track's FX page showed greyed sends with other text in their place, so the user couldn't tell where the drum sends were or why the delay seemed not to work. · *open*
- [ChoralRoot #25](https://github.com/Quixotic7/ChoralRootFM1/issues/25) · 2026-10-18 · ChoralRoot 0.2x · It is easy to land in a bass mode that plays only bass, without chords or single notes, with no clear indication; a second user took a forgotten bass layer for a bug. · *open*

### 8.11 Screens are inconsistent: elements overlap, shift or go missing between pages
**Recurs:** Frequent · 6 users · 9 threads · Felucca, Sloop, Sloop 3, Skiff.
**Skiff:** Addressed: Skiff's three reports were fixed: hints no longer overlap on HOME (1.2, [Skiff #3](https://github.com/illuminus5/skiff/issues/3)), page numbers on FM6 and DRUM-X pages (1.2.1, [Skiff #7](https://github.com/illuminus5/skiff/issues/7)), and the drum grid at one height on every SEQ page (1.2.1, [Skiff #10](https://github.com/illuminus5/skiff/issues/10)); DESIGN.md rule 2 requires every screen to show its page as n/m.

- [Skiff #3](https://github.com/illuminus5/skiff/issues/3) · 2026-10-15 · Skiff 1.1 · Going from the STEP or drum-grid page straight to HOME left that page's hints drawn under HOME's own, so the text ran together. · *fixed in 1.2, with a pixel test*
- [Skiff #7](https://github.com/illuminus5/skiff/issues/7) · 2026-10-16 · Skiff 1.2 · FM6's operator pages and DRUM-X's SOUND page showed a hint where the page number belongs, so you couldn't tell where you were in the family. "Page numbers not showing for those options." · *fixed in 1.2.1*
- [Skiff #10](https://github.com/illuminus5/skiff/issues/10) · 2026-10-16 · Skiff 1.2 · SEQ page 1 drew the drum grid one row higher than pages 2 and 3. "Layout being the same through the pages for uniformity." · *fixed in 1.2.1*
- [Felucca D#217](https://github.com/hugelton/Felucca/discussions/217) · 2026-10-10 · Felucca 1.5.1 · Row labels push the piano roll and DETAIL lanes out of line with the step strip below, so moving between steps feels less natural. "the piano roll and the new details screens don't then line up" · *open, no reply*
- [Sloop #86](https://github.com/isod89/sloop-fm1/issues/86) · 2026-10-09 · Sloop ~2.5 · EDIT pages show every parameter twice; proposes a 4x4 overview with the big knob view only while a knob turns. "they now show every parameter twice" · *closed without comment*
- [Sloop #148](https://github.com/isod89/sloop-fm1/issues/148) · 2026-10-16 · Sloop ~2.7 · Unlike other pages, ARP page 1 doesn't show its options large and leaves the middle empty. "its just empty space in the middle" · *open*
- [Sloop3 #30](https://github.com/isod89/sloop3-fm1/issues/30) · [Sloop3 #49](https://github.com/isod89/sloop3-fm1/issues/49) · 2026-11-23 / 2026-12-01 · Sloop 3.4.x · Two users: a unit label appears on some STRUM values and not others, the bottom-bar text jumps between pages, and the drum kit counter loses a digit. "displays 26/3 instead of 26/37" · *open*

### 8.12 The keys don't show the notes being played, sequenced or stored
**Recurs:** Frequent · 6 users · 8 threads · Felucca, h1, Sloop 3.
**Skiff:** Addressed: per DESIGN.md › LEDs the keys light for notes sounding or held, the sequencer's notes and incoming MIDI notes. Stale key lights after a track change (Sloop 3) and step lights on every page (h1) are not raised in Skiff.

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Asked for pressed keys to light, and for chord notes to stay lit while entering a step. · *fixed by 1.0.1–1.0.2*
- [Felucca #38](https://github.com/hugelton/Felucca/issues/38) · 2026-10-05 · Felucca 1.0 · Asked for the keys to show what the sequencer plays on each track, so a pattern can be followed on the keyboard. "display the keys thats being played while the sequencer is playing" · *fixed in 1.0.1: the selected track's sequencer and arp notes*
- [Felucca D#89](https://github.com/hugelton/Felucca/discussions/89) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Two users want the keys of the note or chord stored in the selected step lit, to link screen and keyboard while editing. · *fixed in 1.0.4 (SEQ › STEP, transport stopped)*
- [Felucca D#81](https://github.com/hugelton/Felucca/discussions/81) · 2026-10-06 · Felucca 1.0.2 · Wants keys lit for incoming MIDI notes, which the user calls the stock firmware's best feature for mapping sounds. · *fixed in 1.0.3*
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · Sequence steps lit the keys on every page, which disturbed playing, while the current scale wasn't lit. "really disturbing to play" · *fixed: step lights only on SEQ (0.3.1), scale lights (0.4.0)*
- [Sloop3 #18](https://github.com/isod89/sloop3-fm1/issues/18) · [Sloop3 #26](https://github.com/isod89/sloop3-fm1/issues/26) · 2026-11-18 / 2026-11-22 · Sloop 3.4.0–3.4.1 · After switching tracks, keys stay lit with the previous track's notes. "When switching tracks, the lights keep in memory the last key(s) played" · *closed without comment*

### 8.13 Pages show text where users want a picture of what the sound does
**Recurs:** Recurring · 5 users · 8 threads · Felucca, LOOM-8, h1.
**Skiff:** Not raised in Skiff. Skiff draws a graph on every page, FM6's algorithm and the envelopes among them (README › At a glance › Screen; README › A tour › Sound).

- [h1 #26](https://github.com/jakehandy/h1/issues/26) · 2026-11-19 · h1 0.2.1 · Praised home screens where the knobs move sound and picture together, but FX, ENV, LFO, ARP and tempo are plain text; suggests pictures there and pictogram messages, keeping screen-reader output. "That stops at the edge of the home screen" · *open; maintainer may take some, flash is tight*
- [Felucca D#165](https://github.com/hugelton/Felucca/discussions/165) · 2026-10-08 · Felucca 1.1.5 · The oscilloscope shrinks with MASTER volume; wants it independent of output level. · *fixed in 1.4: SCOPE = MIX*
- [LOOM-8 #35](https://github.com/charlesvestal/fm1-loom/issues/35) · 2026-11-20 · LOOM-8 0.17 · The wavetable picture showed a plain sine for every table and didn't change while scanning. "scanning does not change the visual at all" · *fixed in 0.17.1*
- Related requests: [Felucca D#184](https://github.com/hugelton/Felucca/discussions/184) FX icons, visualisers and a livelier UI (another user would rather spend memory on function); [Felucca D#196](https://github.com/hugelton/Felucca/discussions/196) the algorithm with its selected operator, and the envelope shape, in FM page titles; [Felucca #6](https://github.com/hugelton/Felucca/issues/6#issuecomment-5982063644) an FM algorithm visualiser — see requests.md

### 8.14 Can't tell which track or sound is selected
**Recurs:** Recurring · 5 users · 5 threads · Felucca, Melodee, Skiff.
**Skiff:** Addressed: since 1.3.3 HOME's footer names the selected track's engine and sound in the views without lanes ([Skiff #22](https://github.com/illuminus5/skiff/issues/22)); 2.5 lists the six tracks' sounds under LARGE's cards ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)); DESIGN.md rule 9 always pairs a track colour with its number. Preset packs, asked for in the same thread, remain open ([Skiff #20](https://github.com/illuminus5/skiff/issues/20)).

- [Skiff #22](https://github.com/illuminus5/skiff/issues/22) · 2026-10-18 · Skiff 1.3.2 · While playing on HOME there was no way to tell which instrument was in use; another user argued the highlighted lane shows it, and the maintainer found the LARGE and scope views named nothing. "there is no way to know which instrument is currently in use" · *fixed in 1.3.3*
- [Skiff #20](https://github.com/illuminus5/skiff/issues/20) · 2026-10-17 · Skiff 1.3.1 · Wanted to see preset names while changing sounds on HOME, and more presets. "see the presets names when you change them on home screen" · *partly fixed: 1.3.3 footer; 2.0 keeps user-sound names; preset packs open*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · Turning LARGE on quietly removed the track list from HOME; unable to find the cause, the user reflashed, and cites another user caught the same way. "ended up reflashing before finding the culprit" · *fixed in 2.5: LARGE lists the six tracks' sounds*
- [Felucca #309](https://github.com/hugelton/Felucca/issues/309) · 2026-10-31 · Felucca 1.7.0 · After loading a bank voice the footer kept the previous preset's name, and nothing showed which voice was playing. "makes it look like the wrong sound is loaded" · *fixed in 1.8.1*
- [Melodee #24](https://github.com/keremimo/melodee/issues/24) · 2026-10-10 · Melodee 1.0 · In record mode all track dots turn red, hiding which track is selected. "making it difficult or impossible to identify which track is currently active" · *fixed in 1.1*

### 8.15 On key-mapped layers the right key is hard to find, and the screen's map doesn't match the keys
**Recurs:** Recurring · 5 users · 5 threads · Felucca, Sloop.
**Skiff:** Not raised in Skiff. README › Controls offers a printable strip, to lay by the keys, naming what each key is in Skiff, and a table of the FX layer's keys.

- [Felucca D#129](https://github.com/hugelton/Felucca/discussions/129) · 2026-10-08 · Felucca 1.1.5 (emulator) · The SEQ TOOLS map showed C for RANDOM but B was the key that worked, so the user pressed the wrong one. "the screen shows C, then press C but actually it should be B key" · *no reply*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Has to count keys to find a punch effect and asks for alternating light and dark columns; the FX knob settings also reset whenever the layer is left. "I often have to count each note to figure out which effect I need" · *partly changed in 1.5: alternating columns on screen; key LEDs and the reset unchanged*
- [Sloop #50](https://github.com/isod89/sloop-fm1/issues/50) · 2026-10-07 · Sloop ~2.3 · Lighting landmark keys (1–4 and 9–12) on 16-choice pages such as PUNCH would make effects quicker to find. "That way it would be quicker to find the effect you are looking for." · *closed*
- [Sloop #152](https://github.com/isod89/sloop-fm1/issues/152) · 2026-10-16 · Sloop ~2.7 · The punch-in grid's rows should mirror the black and white key groups (3-2-3-2) so screen and keys line up. · *open*
- [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121) · 2026-10-12 · Sloop 2.6 · The redesigned FX layer is harder to read although the controls are unchanged. "The new FX UI, same controls, but visually it is less intuitive" · *not answered*

### 8.16 A dark screen gives no sign that the unit is on or working
**Recurs:** Recurring · 5 users · 3 threads · Skiff, Firmware Hub (installer).
**Skiff:** Partly addressed: since 2.7.1 any control wakes the screen after SCREEN OFF, and a dim breathing LED in standby is on the maintainer's list ([Skiff #98](https://github.com/illuminus5/skiff/issues/98)). README › Menu says SCREEN OFF only darkens the screen while sound, sequencer, MIDI and USB go on.

- [Skiff #98](https://github.com/illuminus5/skiff/issues/98) · 2026-11-03 · Skiff 2.1.1 · With the screen switched off automatically, the user left the FM-1 on overnight and drained the battery; asked for a slowly breathing LED in standby. "I had accidentally left the FM1 switched on overnight" · *open: the unit keeps running with the screen off; a breathing LED is on the list*
- [Skiff #98](https://github.com/illuminus5/skiff/issues/98#issuecomment-6615291224) · 2026-11-03 · Skiff 2.1–2.2, again on 2.7 · Once the screen timed out no button woke it, and getting back needed a power cycle; the user wasn't sure whether recent changes had been saved. "pressing a single button doesn't wake the device up" · *fixed in 2.7.1; confirmed by a second user*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3153242) · 2026-11-12 · Firmware Hub · Flashing from the browser hub showed only a black screen with no sign anything was happening; a reply notes a thin progress bar on the computer that is too subtle, and nothing on the device.

### 8.17 Labels don't say what a control or page does
**Recurs:** Recurring · 4 users · 5 threads · Felucca, Melodee (plus a hardware wish).
**Skiff:** Addressed: DESIGN.md rule 2 has every screen label every live control, with SHIFT's map (HOME held) showing what every encoder, button and key does on that page (it cites Felucca D#80), and the rules' list of things to avoid names jargon, with MOTION renamed AUTOMATION. Not raised in Skiff's tracker.

- [Felucca #15](https://github.com/hugelton/Felucca/issues/15#issuecomment-6010532758) · 2026-10-06 · Felucca 1.0.x · Asked whether a zoom mode would help, the low-vision reporter said the bigger problem is knowing each encoder's job on each screen; with up to four pages a screen, muscle memory takes long. "the problem is knowing what the rotary encoders do for each screen" · *no reply; issue closed*
- [Felucca D#93](https://github.com/hugelton/Felucca/discussions/93) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Didn't know what SEQ's MOTION tab was until searching for how to remove automation. "i had no idea what the motion tab in seq was" · *fixed in 1.0.4: renamed AUTOMATION everywhere*
- [Melodee D#84](https://github.com/keremimo/melodee/discussions/84) · 2026-10-30 · Melodee 1.5.1 · Didn't understand the FX section's NOTE segment and missed a plain delay; a LOOP 1/4 punch-in also sounded shorter than a quarter. · *changed: insert FX removed, sends on the next page; loop length to be checked*
- Related requests: [M-VAVE forum](https://forum.m-vave.com/topic/11) small displays that label each encoder with its current function (a hardware wish) — see requests.md

### 8.18 It is hard to read what each step holds while editing
**Recurs:** Recurring · 4 users · 5 threads · Felucca, X0X, Sloop 3, Skiff.
**Skiff:** Partly addressed: MENU › CONTROL › STEP PREVIEW sounds the step the cursor lands on, when stopped (README › Menu); showing each step's note on FEEL until a knob is turned is noted but open ([Skiff #66](https://github.com/illuminus5/skiff/issues/66)).

- [Skiff #66](https://github.com/illuminus5/skiff/issues/66) · 2026-10-26 · Skiff 2.0.1 · On SEQ › FEEL the tiles show the last-turned knob's values, so you can't see which step holds which note when choosing one to change. "show the pitch/note on each step when initially opening the page" · *open: noted*
- [Felucca D#169](https://github.com/hugelton/Felucca/discussions/169) · 2026-10-08 · Felucca 1.1.5 · Hearing each step as the cursor lands on it would make a pattern understandable without playing it. "much easier to understand the pattern just by watching the sequencer" · *fixed in 1.4: STEP PREVIEW, off by default*
- [X0X #21](https://github.com/charlesvestal/fm1-x0x/issues/21) · 2026-10-14 · X0X 1.0.6 · On this unit dim and bright step LEDs were too close to tell apart, so the user's own fork dims beats 1, 5, 9 and 13 when empty and blinks slides and accents. "the dim level is too close to bright to read anything that moves" · *on the user's fork; no maintainer reply*
- [Sloop3 #1](https://github.com/isod89/sloop3-fm1/issues/1) · [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-11-16 · Sloop 3.3.6–3.3.7 · The erase hint is squeezed into a corner, the bar counter keeps counting instead of looping, and on a four-on-the-floor part sometimes only the first beat lights. · *closed without comment*

### 8.19 Values appear as raw numbers or codes rather than musical names
**Recurs:** Recurring · 4 users · 4 threads · LOOM-8, Melodee, Sloop.
**Skiff:** Not raised in Skiff. Skiff shows the delay's dotted times as note values (1/8D, 1/16D, 1/4D) and envelope times in milliseconds or note values (README › Features; README › At a glance).

- [Melodee #51](https://github.com/keremimo/melodee/issues/51) · 2026-10-14 · Melodee 1.3 · Pulse width seemed missing from the mod destinations; unlabelled entries E1–E8 turned out to include it (E4). · *closed; maintainer will look into it*
- [LOOM-8 #10](https://github.com/charlesvestal/fm1-loom/issues/10) · 2026-10-28 · LOOM-8 ~0.8 · Wants delay time as 1/4, 1/8, 1/16 rather than raw numbers, with dotted values for delay and arp. "rather than just raw numbers or milliseconds" · *fixed in 0.16*
- [Sloop #140](https://github.com/isod89/sloop-fm1/issues/140) · 2026-10-15 · Sloop ~2.6 · Note names come only as C-D-E; do-re-mi users need fixed-do names, perhaps in a compact custom font. "Not every country in the world uses C D E ..." · *open*
- Related requests: [LOOM-8 #24](https://github.com/charlesvestal/fm1-loom/issues/24) recorded chords shown by name (C, Cm, Cdim7), fixed in 0.15 — see requests.md

### 8.20 Blind users need the screen's text sent to a screen reader
**Recurs:** Recurring · 4 users · 20 threads · Felucca, Sloop, Skiff, X0X, Hortator, Melodee, FMini, zp12, fm1-dock, KARMA, RemoteFM1, rhythmer, CoralFlower.
**Skiff:** Open in Skiff: support for the community screen reader is on the list but needs about 1.5–2.3 KB of flash plus text for every page, a release of its own ([Skiff #105](https://github.com/illuminus5/skiff/issues/105)).

- [Skiff #105](https://github.com/illuminus5/skiff/issues/105) · 2026-11-04 · Skiff 2.2 · Asked Skiff to support the community FM-1 Screen Reader, which needs the screen's text sent over USB MIDI. "making as many firmwares as possible accessible to blind people" · *open: on the list*
- [Felucca D#323](https://github.com/hugelton/Felucca/discussions/323) · 2026-11-05 · Felucca 1.8.x · The same advocate made the same request to Felucca. · *open, no reply*
- [Sloop #254](https://github.com/isod89/sloop-fm1/issues/254) · 2026-11-09 · Sloop ~2.8.5 · Asks for the community screen reader, or an on-device reader as another firmware has. · *open*
- [Hortator #23](https://github.com/DeadActive/hortator/issues/23) · 2026-11-05 · Hortator ~0.26 · The same request, addressed to every firmware. · *open*
- [Melodee D#121](https://github.com/keremimo/melodee/discussions/121) · [FMini D#21](https://github.com/ruppert/fmini-1/discussions/21) · [FMini D#29](https://github.com/ruppert/fmini-1/discussions/29) · [zp12 #5](https://github.com/zvenson/zp12/issues/5) · [fm1-dock #68](https://github.com/joakimeriksson/fm1-dock/issues/68) · 2026-11-05 to 2026-11-09 · several · The advocate asked each developer in turn; one firmware (KARMA) implemented it. · *open in Melodee, FMini, zp12 and the dock; done in KARMA 3.1*
- [X0X #9](https://github.com/charlesvestal/fm1-x0x/issues/9) · 2026-10-10 · X0X 1.0.x · Asked for an on-board screen reader or a text output over USB. · *changed: a tethered web app reads the screen over USB*
- [M-VAVE forum](https://forum.m-vave.com/topic/129) · 2026-11-29 · any firmware · A totally blind musician asks for firmwares usable without the screen: predictable counting of presses and detents, beeps or speech, and screen text sent to a reader; a single gap can rule a firmware out. "Such as not being able to save a patch."
- [RemoteFM1 #6](https://github.com/Quixotic7/RemoteFM1/issues/6) · 2026-11-02 · any firmware (host app) · A visually impaired developer of a low-vision FM-1 firmware asks the remote-control app to expose control names, values, menus and state changes to screen readers across firmwares. · *maintainer: per-firmware work; AMB-1 already sends its text to the FM-1 Screen Reader*
- [rhythmer #1](https://github.com/jazzyrhythmer/rhythmer/issues/1), [CoralFlower #9](https://github.com/FicusFicusov/CoralFlower/issues/9) · 2026-11-09/10 · other firmwares · The same request for FM-1 Screen Reader support as in Skiff's tracker, posted to further firmwares by the same user. · *open*

### 8.21 The SPEAKER setting doesn't do what its name suggests
**Recurs:** Recurring · 3 users · 6 threads · Felucca, Melodee, Sloop 3.
**Skiff:** Partly addressed: README › Menu calls SPEAKER EQ a tone setting, not a switch, says the firmware cannot turn the speaker off (headphones in the jack do), and warns that it also shapes the headphone and USB output, so it should stay FLAT when recording. In Skiff the low-cut still reaches those outputs, the case that misled the Sloop 3 user.

- [Felucca #42](https://github.com/hugelton/Felucca/issues/42) · 2026-10-05 · Felucca 1.0 · SPEAKER (OFF, LOWCUT, BASS+) read like an on/off switch, but OFF didn't silence the speaker and the other values seemed inert; the user wanted a plain off while using USB audio. "the speaker doesn't seem to be turning off" · *changed in 1.0.2: renamed SPEAKER EQ; a true speaker off declined, as there is no control line to the amp*
- [Melodee #5](https://github.com/keremimo/melodee/issues/5) · 2026-10-06 · Melodee 1.x · The same user hit the same label on Melodee, where OFF meant speaker effects; another user also wanted the speaker silent during USB audio. "the speaker setting OFF meant that it's going to turn it actually off" · *declined: the speaker is hard-wired*
- [Sloop3 #15](https://github.com/isod89/sloop3-fm1/issues/15) · [Sloop3 #16](https://github.com/isod89/sloop3-fm1/issues/16#issuecomment-6996458938) · 2026-11-17 / 2026-11-18 · Sloop 3.3.7–3.4.0 · A user wrote a full bug report about missing bass before finding SPEAKER LOWCUT on, and that it also cut the headphone output. "didn't know it affected the phone out" · *changed in 3.4.0: the low-cut no longer affects USB, and the unit says so at power-on*

### 8.22 Animations and decorative styling get in the way
**Recurs:** Recurring · 3 users · 4 threads · Felucca, Skiff.
**Skiff:** Partly addressed: MENU › DISPLAY › ANIM OFF shows every change at once (DESIGN.md rule 9, which cites Felucca #46; README › Menu) and PLAYHEAD LINE drops the theme's animated cursor (1.4, [Skiff #27](https://github.com/illuminus5/skiff/issues/27)); an option to turn off NEON's italic numbers is kept open because flash is tight ([Skiff #132](https://github.com/illuminus5/skiff/issues/132)).

- [Skiff #27](https://github.com/illuminus5/skiff/issues/27) · 2026-10-20 · Skiff 1.3.3 · Asked for user-defined theme colours and a way to switch off the animated playhead cursor in some themes. "it's a bit distracting for the vaporwave and quark schemes" · *fixed in 1.4: THEME CUSTOM via the editor, PLAYHEAD LINE*
- [Skiff #132](https://github.com/illuminus5/skiff/issues/132) · 2026-11-13 · Skiff 2.6 · Likes the NEON theme but not its slanted numbers, and asked for a way to turn them off. "I don't really like that all the numbers are italicized" · *open: flash is tight*
- [Felucca #46](https://github.com/hugelton/Felucca/issues/46) · 2026-10-05 · Felucca 1.0.x · Rolling digits and gliding animations on the slow screen made the device feel heavier and slower than it is; asked for a toggle. "the animation kind of make the whole device feel heavier and slower" · *fixed in 1.0.2: ANIM OFF; user confirmed*

## 9. Learning curve and discoverability

**Synthesis.** Learning problems show up in nearly every firmware's tracker and on every forum. The most frequent are manuals that are missing, thin, out of date or self-contradictory (13 users), and learners who build their own manuals, books, exercises and apps because a reference guide alone doesn't get them playing (10). Eight users asked for features that already existed, and eight more couldn't find how to edit a single step's note or velocity, a gap seen in Hortator, Optimist and Skiff alike. Others find firmwares overwhelming and build simplified modes for children, and say the number of firmwares and updates, with controls named differently from the printed panel, means they never learn one well. Skiff answers part of this with a chaptered Learn manual with videos, a browser emulator, SHIFT's map and a hint line, and has fixed its own SEL label; but its tracker still shows users missing existing features (#49, #81, #93, #99), and overload and churn are not raised in Skiff.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 9.1 | Manuals missing, thin, outdated or contradictory | Frequent · 13 users · 19 threads | stock, FM1 Open, Melodee, Sloop, Clipper, others, RemoteFM1 | Partly addressed |
| 9.2 | The manual alone isn't enough to learn | Frequent · 10 users · 12 threads | Felucca, Sloop, Clipper, DUB-1, Skiff | Addressed |
| 9.3 | Existing features not found | Frequent · 8 users · 13 threads | Felucca, FMini, DUB-1, Clipper, Hortator, Skiff | Partly addressed |
| 9.4 | Editing one step's values not found | Frequent · 10 users · 12 threads | Hortator, Optimist, Skiff, stock | Partly addressed |
| 9.5 | Overwhelming at first; simpler modes wanted | Frequent · 7 users · 12 threads | Felucca, Sloop, h1, Jiant, Optimist, others | Not raised in Skiff |
| 9.6 | Too many firmwares and updates to learn one | Frequent · 8 users · 10 threads | custom firmwares in general | Not raised in Skiff |
| 9.7 | Names differ from the printed panel | Recurring · 5 users · 5 threads | Skiff, Hortator, FM1 Open, others | Addressed |
| 9.8 | Help on the device wanted | Occasional · 2 users · 3 threads | Felucca | Addressed |

### 9.1 Manuals are missing, thin, out of date or contradictory
**Recurs:** Frequent · 13 users · 19 threads · stock firmware, FM1 Open, Melodee, Sloop, Clipper, custom firmwares in general, RemoteFM1.
**Skiff:** Partly addressed: Skiff publishes Learn Skiff, a manual in chapters each with a video of every press (README intro), and re-made the videos on 2.0 (README › New in 2.0.3); one user could not find a page the manual shows, and the maintainer asked which version they run ([Skiff #81](https://github.com/illuminus5/skiff/issues/81), open; see 9.4).

- [Elektronauts #56](https://www.elektronauts.com/t/m-vave-fm-1/252170/56) · 2026-07-01 · stock firmware at launch · A user posted a video of the MIDI CC map the manual leaves out; others struggled to find the manual at all. "the MIDI CC implementation mapping thats missing from the user manual" · *changed: V15 shipped a separate MIDI CC guide*
- [Synth Anatomy](https://synthanatomy.com/2026/07/m-vave-fm-1-review-low-budget-pocket-fm-ynthesizer-with-iconic-sounds.html) · 2026-07-15 · stock V14 · The reviewer at first couldn't reach banks B–D because the key combination isn't documented, nor is the CC map.
- [fm1_open #13](https://github.com/m-vave/fm1_open/issues/13) · 2026-10-25 · FM1 Open V14 · Lists weak documentation among the firmware's annoyances and offers a pull request. · *open*
- [M-VAVE forum](https://forum.m-vave.com/topic/4) · 2026-10-18 · FM1 Open V13/V14 · Asks for a manual for the open firmware, saying others don't understand it either; also wants preset drum rhythms to start from. "I'm not the only one who doesn't understand how it works."
- [Synthtopia](https://www.synthtopia.com/content/2026/11/03/how-to-vibe-code-your-own-firmware-for-the-m-vave-fm-1-synthesizer/) · 2026-11 · custom firmwares in general · A commenter can't find tutorials for the firmwares.
- [Melodee #39](https://github.com/keremimo/melodee/issues/39) · 2026-10-13 · Melodee 1.3.1 · The README's main image still shows Felucca's button and page labels although Melodee changed its layers, shortcuts and pages, which confuses new users. · *fixed for 1.4*
- [Sloop #133](https://github.com/isod89/sloop-fm1/issues/133) · [Sloop #144](https://github.com/isod89/sloop-fm1/issues/144) · [Sloop #190](https://github.com/isod89/sloop-fm1/issues/190) · 2026-10-14 to 2026-10-21 · Sloop 2.6–2.8 · Two manuals duplicate each other and drift apart; wants one guide plus an A4 PDF for offline use, and notes the guide linked for 2.8 still said 2.7. "When duplicates have to be synced, they fall out of sync very quickly." · *maintainer agreed; the version mismatch fixed within hours*
- [Sloop #227](https://github.com/isod89/sloop-fm1/issues/227) · 2026-10-28 · Sloop 2.8.x · The guide says other CCs work once mapped with MIDI LEARN, then lists the mod wheel among CCs that are never learned. "So it has to be learned, but can't be learned?" · *open*
- [RemoteFM1 #17](https://github.com/Quixotic7/RemoteFM1/issues/17) · 2026-11-14 · any firmware (host app) · A user asks for each firmware's manual inside the remote app. · *maintainer: a good addition; it links web managers today*
- [KVR forum](https://www.kvraudio.com/forum/viewtopic.php?t=632127) · 2026-09-12 · stock firmware · A user calls the official documentation poor and wrote a longer tutorial manual; another later asks for it to be updated for V16. "The documentation is dreadful, so I decided to augment it slightly."

### 9.2 The manual alone isn't enough: learners want hands-on, visual or guided ways in
**Recurs:** Frequent · 10 users · 12 threads · Felucca, Sloop, Clipper, DUB-1, Skiff.
**Skiff:** Addressed: Try Skiff runs the real firmware in the browser on a drawn FM-1, updated with each release ([Skiff #18](https://github.com/illuminus5/skiff/issues/18)), and the Learn manual pairs every chapter with a video, starting with a first-beat chapter (README intro). A read-only status output for guided learning (Sloop #4) is not raised in Skiff.

- [Skiff #18](https://github.com/illuminus5/skiff/issues/18) · 2026-10-17 · Skiff 1.3.1 · Asked for a browser emulator to see whether the workflow clicks before flashing; another user pointed to a general FM-1 emulator. "it is quite useful to mess around with it prior to installing it" · *fixed the next day: Try Skiff, the firmware in WebAssembly*
- [Felucca D#280](https://github.com/hugelton/Felucca/discussions/280) · 2026-10-19 · Felucca 1.6.1 · To understand Felucca the user wrote a full manual and tutorial, checked against the code, suggesting the release notes and README were not enough. "To get my head around things I created a manual and a tutorial" · *show-and-tell*
- [Sloop #285](https://github.com/isod89/sloop-fm1/issues/285) · [Sloop #287](https://github.com/isod89/sloop-fm1/issues/287) · [Sloop #291](https://github.com/isod89/sloop-fm1/issues/291) · 2026-11-27 to 2026-11-30 · Sloop 2.8.5 · Three users built an interactive panel diagram with step-by-step recipes, a 100-exercise learning app and a 48-page beginner book for a child; all found the guide thorough but lacking a hands-on or visual layer. · *open: contributions offered*
- [Clipper #57](https://github.com/isod89/clipper-fm1/issues/57) · 2026-11-10 · Clipper ~1.3 · Without deep synthesis knowledge the features are hard to explore; asks for a manual beyond the quick start and tutorials on the engines, and a second user only got it after heavy use plus the editor's overview. "it can be difficult to explore and utilize its features" · *open*
- [Sloop #4](https://github.com/isod89/sloop-fm1/issues/4) · 2026-10-05 · Sloop ~2.2 · Learning with an assistant means repeatedly asking what the screen shows; asks for a read-only status command (view, layer, transport) in the editor protocol for guided learning and accessibility. "Currently it must repeatedly ask what the hardware screen shows." · *accepted for a future protocol version*
- [fm1-dx7-patch-importer #583](https://github.com/benny-sparra/fm1-dx7-patch-importer/issues/583) · 2026-11-27 · Sloop, Felucca, others · A user built a free course of short exercises that walks learners through installing and playing several firmwares, and offers it to the firmware catalogue. · *open*
- Related requests: [fm1-dub #16](https://github.com/sbegueria/fm1-dub/issues/16) the firmware's visual cheat sheets in Spanish (on the to-do list) — see requests.md

### 9.3 Features exist, but users don't find them and ask for them
**Recurs:** Frequent · 8 users · 13 threads · Felucca, FMini, DUB-1, Clipper, Hortator, Skiff.
**Skiff:** Partly addressed: [Skiff #93](https://github.com/illuminus5/skiff/issues/93) was answered by pointing to FOLLOW (README › Chord follow), and Skiff's tracker shows the same pattern elsewhere: [Skiff #88](https://github.com/illuminus5/skiff/issues/88), [#123](https://github.com/illuminus5/skiff/issues/123) and [#162](https://github.com/illuminus5/skiff/issues/162) were answered with an existing feature or the Learn page, and [#42](https://github.com/illuminus5/skiff/issues/42) was closed once the reporter learned of an existing combination (Skiff status table). SHIFT's map lists every control's job on the current page (DESIGN.md rule 2).

- [Skiff #93](https://github.com/illuminus5/skiff/issues/93) · 2026-11-02 · Skiff 2.1.1 · Asked for tracks to follow another track's chords played live, not knowing FOLLOW already does it. "without needing a chord in the sequencer, so it can be played live" · *already existed: FOLLOW follows a held chord too*
- [Felucca D#301](https://github.com/hugelton/Felucca/discussions/301) · 2026-10-25 · Felucca · Couldn't find how to initialise a sound or save a patch; another user spelled out the multi-step key sequences. "How do I INIT a preset and where to save my Patches?" · *answered by a community member*
- [Felucca D#292](https://github.com/hugelton/Felucca/discussions/292) · 2026-10-22 · Felucca 1.6.1+ · Complained that patches can't be imported, though the web editor imports .syx files, as the same user had been told earlier. "no ability to import any patches??????" · *no reply*
- [Clipper #13](https://github.com/isod89/clipper-fm1/issues/13) · [Clipper #17](https://github.com/isod89/clipper-fm1/issues/17) · 2026-10-21 / 2026-10-22 · Clipper 1.1–1.2 · One user didn't know where the key backlight was or what a knob did; another asked for step locks, which already existed behind a hold combination. · *answered: the features exist*
- [fm1-dub #9](https://github.com/sbegueria/fm1-dub/issues/9) · 2026-11-02 · DUB-1 1.4.x · Couldn't find how to play the voices by hand; the firmware is generative by design, with the keys changing the scale. "I can't find anywhere to play the voices manually" · *declined: by design*
- [FMini D#17](https://github.com/ruppert/fmini-1/discussions/17) · 2026-11-02 · FMini-1 2.0–2.1 · Couldn't find where to set the modulation amount; 2.1 had made the mod wheel vibrato only. "I can't find out how to set the amount of modulation" · *open: all MOD options to come*
- [Hortator #29](https://github.com/DeadActive/hortator/issues/29) · 2026-11-11 · Hortator ~0.26 · Could save single sounds and whole projects but not a kit of eight sounds, and assumed they had missed something. "Sorry if I'm missing something obvious" · *open*

### 9.4 Users can't find how to edit one step's note, velocity or other values
**Recurs:** Frequent · 10 users · 12 threads · Hortator, Optimist, Skiff, stock.
**Skiff:** Partly addressed: since 2.0 the drum grid's KNOB 4 is VELOCITY, and the maintainer linked the Learn page ([Skiff #49](https://github.com/illuminus5/skiff/issues/49)); a user who couldn't find the manual's NOTES page was asked which version they run ([Skiff #81](https://github.com/illuminus5/skiff/issues/81), open); a visible way to copy all drum lanes got no specific answer ([Skiff #99](https://github.com/illuminus5/skiff/issues/99), open). README › Controls: hold a step and turn KNOB 1–4 to lock values on it.

- [Skiff #49](https://github.com/illuminus5/skiff/issues/49) · 2026-10-24 · Skiff 1.4 · Selecting a drum-grid step, no knob offered velocity, and manuals and videos didn't help; the user liked the workflow otherwise. "I have searched manuals and videos but can’t find an answer." · *fixed in 2.0: KNOB 4 VELOCITY; Learn page linked*
- [Skiff #81](https://github.com/illuminus5/skiff/issues/81) · 2026-10-30 · Skiff (version unknown) · Chapter 6 of the online manual shows a page with PITCH, START, LENGTH and VELOCITY; scrolling the SEQ pages, the user never found it. "I enter SEQ, scroll pages with SELECT but never find this page." · *open: NOTES exists from 2.0; maintainer asked for the version*
- [Skiff #99](https://github.com/illuminus5/skiff/issues/99) · 2026-11-04 · Skiff 2.2 · Didn't know that pressing OCT− twice copies all drum lanes; a visible all-lanes selection would make copying a whole step clearer. "I wasn't initially aware of the "press Oct- twice" method" · *open: no specific answer*
- [Hortator #28](https://github.com/DeadActive/hortator/issues/28) · 2026-11-11 · Hortator ~0.26 · Couldn't find how to change a step's pitch outside step recording, and the manual didn't say; the path another user gave takes several moves through layers and shows a number, not a note. "Thats some serious menu diving foo." · *open*
- [Hortator #16](https://github.com/DeadActive/hortator/issues/16) · 2026-10-31 · Hortator ~0.24 · Could toggle steps and accents but not set a step's note except by live recording; another user couldn't find note or velocity editing either. "I can't seem to find this basic functionally." · *closed by the user*
- [Hortator #1](https://github.com/DeadActive/hortator/issues/1) · 2026-10-08 · Hortator 0.2x · Couldn't find a CHANCE parameter; it was a hold-step plus knob combination. · *fixed*
- [Optimist #104](https://github.com/w0ts/optimist/issues/104) · 2026-10-28 · Optimist 0.2 · Couldn't find slide and accent or drum hit levels; the answer was a hold-and-press combination that the browser tester can't perform. "could not hold keys and turn a knob" · *fixed in 0.3: per-step cards and an accent lane*
- [KVR forum](https://www.kvraudio.com/forum/viewtopic.php?t=632127) · 2026-08-10/11 · stock V15 · Scrolling through sequencer steps (REC + SELECT) is awkward for ties, and another user says the method is not obvious and asks whether it is documented at all. "not that obvious, from the video. is it even mentioned?"

### 9.5 Firmwares feel overwhelming at first, and users want simpler modes
**Recurs:** Frequent · 7 users · 12 threads · Felucca, Gnomad (a Felucca fork), Sloop, h1, Jiant, Baudgirl, Optimist, fm1-dock.
**Skiff:** Not raised in Skiff.

- [Felucca D#159](https://github.com/hugelton/Felucca/discussions/159) · 2026-10-08 · Felucca 1.1.5 · Praises Felucca as logical and easy, says Sloop's growing feature set makes it too complex to navigate, and favours optional modules for those who want more. "it's way to complex to navigate for its own good" · *plugin plan later put on hold*
- [h1 #23](https://github.com/jakehandy/h1/issues/23) · 2026-11-20 · h1 0.2.2 · Calls h1 the best FM-1 UI and fears that updates will add menu complexity. "it becomes more complex in terms of menus" · *maintainer intends to stay minimal*
- [Elektronauts #879](https://www.elektronauts.com/t/m-vave-fm-1/252170/879) · 2026-11-07 · Jiant, Baudgirl · So many options that it is overwhelming at first; he searches the web for whatever he can't work out, and found another firmware confusing too. "it's a bit overwhelming at first, so many options"
- [Sloop #9](https://github.com/isod89/sloop-fm1/issues/9#issuecomment-6007554931) · 2026-10-06 · Sloop ~2.3 · Lining up all drum hits in one WAV to chop feels clumsy for someone who expected the FM-1 to be simply a synth. "its not terribly awful just a bit clumsy at times" · *a user kit on the drum lanes is on the maintainer's list*
- [Felucca D#286](https://github.com/hugelton/Felucca/discussions/286) · 2026-10-21 · Gnomad (Felucca fork) · A parent built an easy mode (sounds picked by picture, four named knobs, ready grooves, loop recording with a click) with Felucca's full UI behind a key combination, because his children needed something they could play. "I wanted something they could actually play" · *show-and-tell*
- [Optimist #118](https://github.com/w0ts/optimist/issues/118) · [fm1-dock #146](https://github.com/joakimeriksson/fm1-dock/issues/146) · 2026-10-29 / 2026-11-27 · Optimist 0.2, fm1-dock · One parent built a stripped-down Optimist for an 8-year-old; another asks for a set of firmwares chosen for immediacy and ease of use for children. "so he can have fun without too much digging around" · *dock request open*

### 9.6 Too many firmwares and too many updates: users never learn one well
**Recurs:** Frequent · 8 users · 10 threads · custom firmwares in general (h1, Sloop, LOOM-8, Melodee, Felucca and Skiff named).
**Skiff:** Not raised in Skiff's tracker, though one forum post names Skiff among the firmwares that change too often ([Elektronauts #648](https://www.elektronauts.com/t/m-vave-fm-1/252170/648)).

- [h1 #52](https://github.com/jakehandy/h1/issues/52) · 2026-11-20 · h1 0.3.0 · Observes that FM-1 owners switch between very different firmwares often, so anything non-obvious or inconsistent is less likely to be found or overcome. "anything that is not obvious has a smaller chance to be discovered"
- [fm1-emu #80](https://github.com/joakimeriksson/fm1-emu/issues/80) · 2026-11-03 · several firmwares in an emulator · With several firmwares running in a DAW, the next problem was learning how to navigate each one and which buttons to use.
- [YouTube](https://www.youtube.com/watch?v=24OsyV_bixM) · 2026-11-05 · 90+ firmwares · A video built around owners having no idea which custom firmware to install; another video calls the number of firmwares and daily updates mind-boggling. "now you have no idea what custom firmware to install"
- [Synthtopia](https://www.synthtopia.com/content/2026/11/03/how-to-vibe-code-your-own-firmware-for-the-m-vave-fm-1-synthesizer/) · 2026-11 · Sloop · A commenter liked the original Sloop better than later versions and is lost among the options.
- [Elektronauts #648](https://www.elektronauts.com/t/m-vave-fm-1/252170/648) · 2026-10-29 · LOOM-8, Melodee, Sloop, Felucca, Skiff and others · Stays on the official open firmware because the others change daily or hourly; a news commenter also lost track of releases. "I don't want to spend my time with FW management"
- [fm1-dx7-patch-importer #219](https://github.com/benny-sparra/fm1-dx7-patch-importer/issues/219) · 2026-10-08 · firmware catalogue · With firmwares listed A–Z, a user asks to sort them by popularity so the established ones aren't buried. · *added: an A–Z / Most starred toggle*

### 9.7 Screens and docs name controls differently from the printed panel
**Recurs:** Recurring · 5 users · 5 threads · Skiff, Hortator, FM1 Open, custom firmwares in general.
**Skiff:** Addressed: since 1.2.1 Skiff says SEL everywhere on screen, as the button is printed, and calls the page it opens SCALE ([Skiff #8](https://github.com/illuminus5/skiff/issues/8)); README › Controls offers a printable key strip naming what each key is in Skiff.

- [Skiff #8](https://github.com/illuminus5/skiff/issues/8) · 2026-10-16 · Skiff 1.2 · On-screen labels said SCL, a guess inherited from Felucca, where the button is printed SEL. "Functions labeled SCL instead of SEL." · *fixed in 1.2.1*
- [fm1_open #10](https://github.com/m-vave/fm1_open/issues/10) · 2026-10-20 · FM1 Open V14 workbench · The web workbench, where new users learn the panel, called the SEL button SCL, so they would look for a button that doesn't exist. · *fixed in source; the hosted workbench not yet updated*
- [Hortator #21](https://github.com/DeadActive/hortator/issues/21) · 2026-11-05 · Hortator ~0.26 · Two users couldn't reach the compressor from the README because the SEL button and the SELECT encoder are easily confused; one also couldn't find per-step motion recording until pointed to the lock section. "I was trying to PUSH the SEL button instead of TURN the SELECT knob." · *open*
- [fm1-base #41](https://github.com/charlesvestal/fm1-base/issues/41) · 2026-11-06 · custom firmwares in general · A learning-app developer notes that custom firmwares rarely match the printed labels and all behave differently, and proposes optional SysEx reporting which control was used so an app can guide users. "which rarely match the actual labeled panel and all behave dramatically differently" · *declined: outside the base's scope*

### 9.8 Users want help on the device: hints and a map of shortcuts
**Recurs:** Occasional · 2 users · 3 threads · Felucca.
**Skiff:** Addressed: DESIGN.md rule 11 gives one line of hint saying what to do next, which MENU › DISPLAY › HINTS can turn off (it cites Felucca D#88), and HOME held is SHIFT, whose map shows every control's job on the page (DESIGN.md rules 2 and 4; README › Controls).

- [Felucca D#88](https://github.com/hugelton/Felucca/discussions/88) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Help text for the selected menu item would demystify the engines and make learning faster. "context-specific help on each menu item would be fantastic" · *noted; footer hints shipped in 1.5*
- [Felucca D#156](https://github.com/hugelton/Felucca/discussions/156) · 2026-10-08 · Felucca 1.1.5 · With frequent changes, wants to hold a button to see all of a page's shortcuts, plus a master SHIFT. "it would be nice to hold a button to see all the shortcuts" · *changed: layer maps shown on hold; HELP footer hints in 1.5, off by default; SHIFT declined then*

## 10. Sounds and presets

**Synthesis.** Finding the right sound is the most common difficulty: long preset lists without categories, engine "filters" that only jump, favourites that were removed, and users' own presets lost among the factory ones, reported on eight firmwares. Next come engines that behave in ways the screen doesn't explain (an inert ENV page on FM6, tunings that need QNT, surprise sounds), uploaded samples and patches that can't be found on the unit, and drum work: building a kit from your own samples and balancing its lanes. Starting from INIT and keeping an edited sound each trouble a handful of users, mostly because the way to do it is hidden or indirect. Skiff already lists every sound by type with favourites, plays a user sample slot as a drum kit, and has per-sample and per-lane mix, INIT SOUND and on-device FM6 editing; few of these points were raised in Skiff's own tracker, where the open threads are lane controls (#85) and lane levels above 100 % (#86), plus sampler mix persistence (#163, section 2.2).

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 10.1 | Finding a sound in long preset lists | Frequent · 10 users · 16 threads | Felucca, Melodee, Sloop, Clipper, h1, FMini-1, LOOM-8, Optimist | Not raised in Skiff |
| 10.2 | Sound behaviour the screen doesn't explain | Frequent · 7 users · 8 threads | Felucca, ChoralRoot, Melodee, h1 | Not raised in Skiff |
| 10.3 | Own samples and patches can't be found or loaded | Frequent · 7 users · 5 threads | Felucca, Sloop, Sloop 3, fm1-dock | Partly addressed |
| 10.4 | Own drum kits are awkward to build and navigate | Frequent · 6 users · 10 threads | Felucca, Sloop, Skiff | Partly addressed |
| 10.5 | Balancing a drum kit takes many steps | Recurring · 4 users · 8 threads | Felucca, Skiff | Partly addressed |
| 10.6 | Saving an edited sound is hidden or indirect | Recurring · 4 users · 6 threads | Felucca, Sloop, Clipper, Melodee | Not raised in Skiff |
| 10.7 | No INIT, or INIT unclear | Recurring · 4 users · 5 threads | Felucca, Sloop, FMini-1 | Not raised in Skiff |
| 10.8 | Deep sound editing needs the computer | Single · 1 user · 5 threads | Felucca | Not raised in Skiff |

### 10.1 Finding a sound means scrolling long lists; categories, filters and favourites are missing or hidden
**Recurs:** Frequent · 10 users · 16 threads · Felucca, Melodee, Sloop, Clipper, h1, FMini-1, LOOM-8, Optimist.
**Skiff:** Not raised in Skiff. SAVE › PRESETS' KNOB 4 LIST picks ALL, FAV or a type (BASS to FX) across every engine, the PRESETS knob steps through that list on HOME and the sound pages, KNOB 3 marks favourites, KNOB 2 jumps to the next engine, and user sounds appear on ALL and FAV; the LIST is the unit's, not the track's (README › A tour, "Find a sound by type").

- [Felucca D#90](https://github.com/hugelton/Felucca/discussions/90) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Wanted preset categories such as bass, lead and pad so as not to cycle through every preset. "instead of cycling through the entire library" · *fixed in 1.4: categories on SAVE › PRESETS LIST (K4)*
- [Felucca D#94](https://github.com/hugelton/Felucca/discussions/94) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Sounds could only be changed on HOME; wanted to change the preset from SEQ and other pages while sequencing. "presets can only be changed from HOME" · *fixed in 1.0.4: PRESETS changes the sound on every non-list page (the knob now has three meanings)*
- [Sloop #95](https://github.com/isod89/sloop-fm1/issues/95), [Sloop #136](https://github.com/isod89/sloop-fm1/issues/136), [Clipper #2](https://github.com/isod89/clipper-fm1/issues/2) · 2026-10-10 · Sloop 2.5–2.6, Clipper 1.1 · The engine knob only jumps to a preset of the next engine in a list sorted by type, so related presets are missed; users asked for an engine-then-preset list, sort and filter knobs, a per-track type lock for live browsing, and favourites. "as the list is sorted by type it doesnt really help" · *Sloop #136: maintainer likes the idea; Clipper #2 fixed in 1.3 (KNOB 2 picks ALL, an engine or USER)*
- [Melodee #70](https://github.com/keremimo/melodee/issues/70) · 2026-10-13 · Melodee 1.3–1.4 · Reaching an engine meant click-scrolling hundreds of patches because the jump on K4 wasn't obvious; after hopping firmwares the user forgot how to filter and asked for knob labels in the list, and another hunted FM6 patches while the filter silently defaulted to bass ([Melodee #59](https://github.com/keremimo/melodee/issues/59)). "I've been hopping and completely forgot how to filter type, engine etc!" · *labels accepted; #59 fixed in 1.4.2 (filter defaults to all)*
- [FMini D#19](https://github.com/ruppert/fmini-1/discussions/19) · 2026-10-31 · FMini-1 2.x · Favourites and a user bank were removed, so the user scrolls past factory presets to reach their own, and is unsure whether saving to a slot overwrites or moves the original. "rather than scrolling thru 200 factory presets" · *declined: save anywhere, e.g. use slots 180–199 as your own bank*
- [Clipper #30](https://github.com/isod89/clipper-fm1/issues/30), [Clipper #33](https://github.com/isod89/clipper-fm1/issues/33) · 2026-10-28 · Clipper 1.2 · Getting to, saving and finding favourite sounds is harder than on FMini-1. "F Mini-1 is sooo easy to navigate and save user favorites" · *open*
- [h1 #70](https://github.com/jakehandy/h1/issues/70) · 2026-11-24 · h1 0.3.x · The three drum instruments are spread across the instrument rotation, so finding drum sounds means juggling between them; asked to group them. "Sometimes I am juggling between the three looking for just drum sounds" · *open*
- [LOOM-8 #45](https://github.com/charlesvestal/fm1-loom/issues/45) · 2026-11-26 · LOOM-8 0.18/0.19 · With two or more user presets saved, PRESETS jumped to unrelated slots, and newer user presets could only be reached by going backwards from preset 1. · *fixed in 0.19*
- [Optimist #288](https://github.com/w0ts/optimist/issues/288) · 2026-11-26 · Optimist v0.2.1 · Coming from Sloop, the user looked for the FM6 user bank and found no selector on the FM6 EDIT page, while the librarian reported no user presets. "There is no PTCH or BANK selector on the FM6 EDIT page." · *changed in v0.4: FM6 sounds share the 32 user presets*

### 10.2 Sounds behave in ways the screen doesn't explain
**Recurs:** Frequent · 7 users · 8 threads · Felucca, ChoralRoot, Melodee, h1.
**Skiff:** Not raised in Skiff. DESIGN.md › Controls: a page that changes nothing on the track's engine is left out (ENV and ENV 2 on FM6), a card that does nothing there is dimmed, and a button with no page says so (NO ENV ON DRUM).

- [Felucca #330](https://github.com/hugelton/Felucca/issues/330) · 2026-11-17 · Felucca (reported as 1.0.2) · Every ENV setting did nothing on an FM6 track, which looked like a bug. "using the envelope menu does not affect fm6" · *declined: by design, FM6 operators have their own envelopes on EDIT › OP ENV*
- [Melodee #118](https://github.com/keremimo/melodee/issues/118) · 2026-11-05 · Melodee 1.6.1 · Microtonal tunings only apply with QNT on, so quarter-tones didn't reach the keyboard, and a second user heard no difference after picking JI scales; the reporter prefers other firmwares' quick switch back to 12-TET and warns against moving tunings deep into GLO. "burying them deep in GLO" · *open: maintainer will add per-tuning behaviour*
- [ChoralRoot #79](https://github.com/Quixotic7/ChoralRootFM1/issues/79) · 2026-11-27 · ChoralRoot 0.46 · A latched chord faded out over 15–20 s; with two latch shortcuts in play it was unclear whether the latch or the sound was at fault, and it turned out to depend on the voice.
- [h1 #62](https://github.com/jakehandy/h1/issues/62) · 2026-11-22 · h1 0.3.0 · A hidden easter-egg sound in some algorithms fired often and sounded like a phone notification, spoiling ambient textures; later a different hidden sound was taken for a glitch ([h1 #85](https://github.com/jakehandy/h1/issues/85)). "like a hair in the soup" · *fixed in 0.3.1: rarer, and SETUP › EGGS OFF*

### 10.3 Your own samples and patches can't be found or loaded on the device
**Recurs:** Frequent · 7 users · 5 threads · Felucca, Sloop, Sloop 3, fm1-dock.
**Skiff:** Partly addressed: the 2.7 README says where user kits are ([Skiff #124](https://github.com/illuminus5/skiff/issues/124)): not among the PRESETS but on a DRUM track's EDIT › KIT, KNOB 1 past PERC to USR1–USR3; an empty sample slot plays a sine and says NO SAMPLE (README › Engines). Samples still come in from a computer, through the Skiff Editor's Samples tab (README › The web editor).

- [Felucca #124](https://github.com/hugelton/Felucca/issues/124) · 2026-10-07 · Felucca 1.0.3.1 · After writing a recorded sample to the USR1 slot from the computer, the user didn't know how to reach it on the FM-1. "I'm unsure how to access it on a real device" · *explained: SAMPLE engine, KNOB 1 past the built-in sets to USR1; since 1.0.4 an empty slot says NO SAMPLE*
- [Sloop #213](https://github.com/isod89/sloop-fm1/issues/213) · 2026-10-26 · Sloop ~2.8.1 · Voice samples uploaded in the web editor couldn't be found or played on the unit, while drum samples could. · *open*
- [fm1-dock #104](https://github.com/joakimeriksson/fm1-dock/issues/104) · 2026-11-16 · fm1-dock 0.9 · Tried several librarians and the emulator's bank button to load own FM6 patches; only the command line worked. "a short explanation in the module info would be great" · *changed: the command line documented; a page button promised*
- [Felucca #117](https://github.com/hugelton/Felucca/issues/117) · 2026-10-07 · Felucca · Asked to browse and import samples from a USB drive on the device, without a computer; another user suggested a USB host mode for an unlimited library, a third questioned the code cost. "without requiring a computer or separate transfer process" · *declined: the one USB port stays a device*
- [Sloop3 #39](https://github.com/isod89/sloop3-fm1/issues/39) · 2026-11-26 · Sloop 3.4.2 · The Sloop 3 editor dropped multi-file sample upload, so the user reflashed 2.8.5, uploaded the bass samples there and reflashed 3.x. "I reloaded 2.8.5 uploaded my bass samples then reloaded 3.4.2" · *open*

### 10.4 Building and finding your way around your own drum kit is awkward
**Recurs:** Frequent · 6 users · 10 threads · Felucca, Sloop, Skiff.
**Skiff:** Partly addressed: since 2.0 DRUM's KIT USR1–USR3 plays a user sample slot as the kit, a lane with no sample silent and dimmed, and the editor's Samples tab builds it a WAV a lane (README › Engines, DRUM; DESIGN.md › Controls). Open: [Skiff #85](https://github.com/illuminus5/skiff/issues/85), which lanes have TUNE or DECAY and where the crash's settings are (maintainer asked for details).

- [Sloop #178](https://github.com/isod89/sloop-fm1/issues/178), [Sloop #220](https://github.com/isod89/sloop-fm1/issues/220), [Sloop #251](https://github.com/isod89/sloop-fm1/issues/251) · 2026-10-19 · Sloop 2.7.1–2.8.5 · Pads in a user kit keep their factory names and empty pads don't look empty, so a kit of your own samples is hard to navigate; three users want names shown in SEQ, KIT and SOUND, free pad roles (four toms, say) and kits mixed from several sources. "a kit made of my own samples hard to navigate" · *open*
- [Skiff #85](https://github.com/illuminus5/skiff/issues/85) · 2026-11-01 · Skiff 2.1.1 · Some lanes' pitch seemed not to work, it wasn't clear why some lanes lack TUNE or DECAY, and the crash's level, tune and decay couldn't be found; the user wanted a lane's settings on screen as soon as it is selected. "select the lane and immediately get it parameters on the screen" · *open: the crash shares another lane's controls; which lanes have TUNE or DECAY depends on the kit*
- [Felucca D#99](https://github.com/hugelton/Felucca/discussions/99) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Wanted to import a kit as one WAV of 8 or 16 hits; the maintainer's workaround goes through the SLICE engine and pressing EDIT three times. · *declined for the DRUM engine; workaround via SLICE*
- [Sloop #58](https://github.com/isod89/sloop-fm1/issues/58) · 2026-10-07 · Sloop ~2.3 · Coming from an MPC, he couldn't finger-drum chopped breaks on adjacent keys and fell back to the grid editor; wants to choose each slice's key and allow overlapping slices. "my fingers are way too fat to hit keys that close" · *closed without comment*

### 10.5 Balancing a drum kit takes many steps
**Recurs:** Recurring · 4 users · 8 threads · Felucca, Skiff.
**Skiff:** Partly addressed: 1.4 added EDIT › SAMPLES with LEVEL, REVERB and DELAY per sample ([Skiff #21](https://github.com/illuminus5/skiff/issues/21)); 2.0 added EDIT › LANE MIX with each lane's level and pan (DESIGN.md › Controls); 2.5's MENU › CONTROL › KEEP SENDS keeps a track's sends when a sound or kit loads (release notes; not linked to [Skiff #76](https://github.com/illuminus5/skiff/issues/76), where factory kits' sends were declined). Open: lane LEVEL past 100 % ([Skiff #86](https://github.com/illuminus5/skiff/issues/86), noted).

- [Skiff #86](https://github.com/illuminus5/skiff/issues/86) · 2026-11-01 · Skiff 2.1.1 · Every lane starts at 100 %, so a louder clap means lowering up to seven other lanes, then the track, then the other tracks; the user proposed lane levels past 100 % with a red zone. "Its a lot to get a louder clap." · *open: noted, nothing promised*
- [Skiff #21](https://github.com/illuminus5/skiff/issues/21) · 2026-10-18 · Skiff 1.3.2 · With every sample at 100 %, balancing a kit meant editing velocity step by step after each recording; asked for a level and sends per sample. "needs to be edited via Velocity step by step" · *fixed in 1.4: EDIT › SAMPLES*
- [Skiff #76](https://github.com/illuminus5/skiff/issues/76) · 2026-10-29 · Skiff 2.0.3 · Each kit brings its own reverb send, so switching kits while the sequence plays makes the reverb jump; the user wanted a lower default or a send that stays as set, and another user agreed. "the intensity of the reverb is too much as a regular sound" · *declined for factory kits: save a user kit with less REVERB*
- [Felucca D#97](https://github.com/hugelton/Felucca/discussions/97) · 2026-10-06 · Felucca 1.0.2–1.0.3 · Only the whole drum track's volume could be set; wanted a level per sound to balance the kit. "balance the kick, snare, hi-hats, etc. within the kit" · *fixed in 1.1.5: EDIT › LANES levels*
- [Felucca D#149](https://github.com/hugelton/Felucca/discussions/149) · 2026-10-07 · Felucca 1.0.5 · Reverb on everything but the kick needs a send per sound; in [D#206](https://github.com/hugelton/Felucca/discussions/206) the same user notes EDIT's send controls look per-sample but act on the whole slot. "Usualy you do not want to have reverb on a kick" · *open, no reply*

### 10.6 Keeping an edited sound: the way to save it is hidden or indirect
**Recurs:** Recurring · 4 users · 6 threads · Felucca, Sloop, Clipper, Melodee.
**Skiff:** Not raised in Skiff. To save a sound: stop, tap SAVE (USER), pick a slot with KNOB 1, OCT+, name it with the keys, OCT+ (README › Controls); there are 32 user sounds (README › At a glance), and an edited sound must be saved on SAVE › USER before it can go on a song entry (README › Patterns, lists and the song).

- [Felucca #16](https://github.com/hugelton/Felucca/issues/16) · 2026-10-04 · Felucca 0.9 · Couldn't find how to save an adjusted preset on the device, even after reading the guide; pressing or holding SAVE only paged through settings, so the user feared editing needed a computer. "theres no direct way to save my adjusted presets like before" · *changed in 1.0: stop, tap SAVE, pick a slot, name it, confirm; holding SAVE is undo; documented*
- [Sloop #80](https://github.com/isod89/sloop-fm1/issues/80) · 2026-10-08 · Sloop 2.4.1 · In the web editor, Save to File on the sound edit page saved the factory preset rather than the edit; keeping an edit meant leaving the page, copying the patch in the Library and saving it there. "makes the feature largely useless for saving edits" · *closed without comment*
- [Melodee D#73](https://github.com/keremimo/melodee/discussions/73) · 2026-10-24 · Melodee 1.5 · Using Melodee as a sound module, the user wants to save sounds over preset locations as the stock firmware allows, Program Change across engines, and auto-audition in the editor's library. "save sounds on/over the preset location, like in the original fm1 fw" · *open: program change needs a bigger rework*
- Related requests: more than 32 user preset slots ([Felucca D#164](https://github.com/hugelton/Felucca/discussions/164), open: flash full) — see requests.md

### 10.7 Starting a new sound from scratch: no INIT patch, or INIT does something unexpected
**Recurs:** Recurring · 4 users · 5 threads · Felucca, Sloop, FMini-1.
**Skiff:** Not raised in Skiff. INIT SOUND is in the EDIT layer; on FM6 it is a bare sine (OP1 alone), on DRUM-X it puts the factory kit back too, and SAVE held undoes it (DESIGN.md › Controls).

- [Sloop #17](https://github.com/isod89/sloop-fm1/issues/17) · 2026-10-05 · Sloop ~2.2 · To make a user preset you must find a factory preset of the right engine, copy it to a user slot, then edit it; asked for INIT and a direct engine choice. "to create a new user preset, you have to find a system preset" · *closed without comment*
- [Felucca D#190](https://github.com/hugelton/Felucca/discussions/190) · 2026-10-09 · Felucca 1.4–1.5 · It wasn't clear what the engine init did (defaults plus the first preset, with FX sends); wanted a truly basic patch, and later found two engines' clean inits still not neutral. "What does "Init Engine Patch" currently do?" · *partly fixed in 1.6: CLEAN INIT; the follow-up values open*
- [FMini #1](https://github.com/ruppert/fmini-1/issues/1) · 2026-10-29 · FMini-1 1.8–2.x · Two users couldn't find an INIT patch or how to store their edits to a user slot. "How do we INIT a patch and store them to a USER slot?"

### 10.8 Deep sound editing needs the computer
**Recurs:** Single · 1 user · 5 threads · Felucca.
**Skiff:** Not raised in Skiff. Every value of an FM6 patch (6 operators, 32 algorithms) is editable on the unit (README › At a glance).

- [Felucca #49](https://github.com/hugelton/Felucca/issues/49) · 2026-10-05 · Felucca 1.0.x · FM6 operators could only be edited in the web editor; the user liked the original firmware's highlighted top row for picking an operator and wanted that on the device. "a pretty cool and fast solution to this" · *by 1.8, EDIT › OP ENV picks the operator on KNOB 1 (per Felucca #330)*
- [Felucca #45](https://github.com/hugelton/Felucca/issues/45) · 2026-10-05 · Felucca 1.0.1 · Asked for reverb, chorus, phaser and distortion to switch between send and insert with dry/wet, a free delay time, and the FX spread over three reorderable pages. "would be really sick for sound design purposes" · *maintainer: a 1.1 topic, memory and CPU permitting; closed the same day*

## 11. MIDI and external gear (UX side)

**Synthesis.** Routing is the main MIDI pain: external keyboards play the wrong track or nothing, settings such as "CH1-4" don't filter what their names say, and tracks couldn't be put on the channels existing gear uses (Felucca, Sloop, LOOM-8, Melodee, Optimist, X0X, h1). Mapping a controller comes next: fixed CC maps that differ per engine, too few learn slots and relative encoders that confuse. Sequenced notes not reaching a DAW, Bluetooth MIDI, limited USB audio, full sound recall by Program Change and controllers falling out of step with the unit each recur on several firmwares. Skiff has answered MIDI out (2.2 NOTES OUT ALL and EXT tracks, #82) and remote buttons and knobs (#90), and its README shows per-track channels and an AUTO CHANNEL for the selected track; open in Skiff are engine recall (#166), more learn slots (#129), Bluetooth (#128, #138), an automatic clock source (#159, #176) and MIDI input that follows the track's scale (#182).

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 11.1 | External keyboard plays the wrong track | Frequent · 13 users · 15 threads | Felucca, Sloop, Sloop 3, LOOM-8, h1, Melodee, Optimist, X0X | Not raised in Skiff |
| 11.2 | Controller mapping limited or must be memorised | Frequent · 13 users · 11 threads | Felucca, Melodee, Skiff, Clipper, Sloop 3, X0X, LOOM-8 | Partly addressed |
| 11.3 | Sequenced notes don't reach a DAW or other gear | Frequent · 8 users · 8 threads | Felucca, Skiff, ChoralRoot, fm1-chord, Hortator, DUB-1 | Addressed |
| 11.4 | No Bluetooth MIDI; stock advice misleads | Frequent · 8 users · 5 threads | Felucca, Skiff, X0X, LOOM-8 | Open in Skiff |
| 11.5 | USB audio to and from a computer is limited | Frequent · 6 users · 10 threads | Felucca, X0X, FM1 Open, LOOM-8, h1, Skiff, stock | Declined in Skiff |
| 11.6 | A whole sound can't be recalled over MIDI | Recurring · 5 users · 5 threads | Felucca, Skiff, stock | Open in Skiff |
| 11.7 | Tracks can't go on the channels gear uses | Recurring · 4 users · 10 threads | Felucca, Sloop, X0X, h1 | Not raised in Skiff |
| 11.8 | Controller and unit fall out of step | Recurring · 4 users · 7 threads | LOOM-8, Elixir, h1, Sloop 3 | Not raised in Skiff |
| 11.9 | Incoming notes ignore scale or chords | Recurring · 3 users · 4 threads | Skiff, DUB-1, h1 | Open in Skiff |
| 11.10 | Clock source must be switched by hand | Occasional · 2 users · 2 threads | Skiff | Open in Skiff |

### 11.1 An external keyboard plays the wrong track, and routing settings don't do what their names say
**Recurs:** Frequent · 13 users · 15 threads · Felucca, Sloop, Sloop 3, LOOM-8, h1, Melodee, Optimist, X0X.
**Skiff:** Not raised in Skiff. MENU › MIDI IN CH1-6 plays T1–T6 on channels 1–6 and leaves 7–16 free; MIDI IN SEL plays the selected track, and AUTO CHANNEL is a channel that plays the selected track (README › Features, "USB and MIDI"; README › MIDI implementation).

- [Felucca #192](https://github.com/hugelton/Felucca/issues/192) · 2026-10-09 · Felucca 1.4.1 · Browsing presets changed the sound of the FM-1's own keys, but a MIDI keyboard kept playing the same preset, because the default routing sends each channel to a fixed track whatever is selected. "from the MIDI KB you always hear the same preset" · *changed: MIDI IN = SEL follows the selected track; the user confirmed*
- [Felucca #82](https://github.com/hugelton/Felucca/issues/82) · 2026-10-06 · Felucca 1.0.2 · With routing on CH1-4, the active track still took notes from every channel, so the setting didn't do what its name says. "the active track anyway accepts midi notes from any channel" · *fixed in 1.0.3*
- [Felucca D#68](https://github.com/hugelton/Felucca/discussions/68) · 2026-10-06 · Felucca 1.0.2 · A second user found the same: CH1-4 still let channels 5–16 play the selected track. · *fixed in 1.0.3: CH1-4 ignores 5–16; SEL plays the selected track from any channel*
- [Sloop #194](https://github.com/isod89/sloop-fm1/issues/194), [Sloop #207](https://github.com/isod89/sloop-fm1/issues/207), [Sloop #245](https://github.com/isod89/sloop-fm1/issues/245), [Sloop3 #43](https://github.com/isod89/sloop3-fm1/issues/43) · 2026-10-22 · Sloop 2.8–2.8.4, Sloop 3.4.4 · A fixed-channel controller can only drive one track; one user found the keyboard stuck on track 1 when changing tracks, unassigned channels play track 1, and in Sloop 3 keys and pads share one routing, so drums plus selected-track keys can't be combined. "it seems the keyboard is locked on the 1st track" · *open (#207 closed without comment)*
- [LOOM-8 #26](https://github.com/charlesvestal/fm1-loom/issues/26) · 2026-11-14 · LOOM-8 0.15.1 · External keyboards seemed dead until the user found channel 1 drives track 1, the drum kit; two users had the same symptom and wished channel 1 followed the selected track. "an option for loom to listen on midi channel 1" · *explained: channels 12–16 follow the selected track*
- [Melodee #50](https://github.com/keremimo/melodee/issues/50), [Optimist #265](https://github.com/w0ts/optimist/issues/265) · 2026-10-14 · Melodee 1.3.2/1.4 RC, Optimist 0.3 · Melodee played notes from channel 14 with routing set to 1–4, and Optimist plays the selected track on any unassigned channel, so a multi-synth setup has no free channel left. "optimist insists on always playing something" · *fixed: Melodee next release; Optimist SEL CH can be OFF*
- [X0X #3](https://github.com/charlesvestal/fm1-x0x/issues/3) · 2026-10-06 · X0X 0.10.1-beta · Used as a clock slave, the master's track notes played X0X's parts; asked for a clock-only option. · *fixed: MIDI tracks can be set to off*
- [Felucca D#208](https://github.com/hugelton/Felucca/discussions/208) · 2026-10-09 · Felucca 1.4–1.5 · Playing on a track's channel should make that track the active one, so the knobs edit what you hear. · *fixed in 1.6: the track number flashes on incoming MIDI; MENU › MIDI › AUTO SELECT*

### 11.2 Mapping a controller to the sound is limited, and the maps have to be memorised
**Recurs:** Frequent · 13 users · 11 threads · Felucca, Melodee, Skiff, Clipper, Sloop 3, X0X, LOOM-8.
**Skiff:** Partly addressed: a standard CC map and MIDI LEARN for up to 10 controls (README › MIDI implementation); 2.2 REMOTE presses the 14 buttons with CC 102–115 and 2.5 turns the knobs with relative CCs ([Skiff #90](https://github.com/illuminus5/skiff/issues/90)). Open: more learn slots need new settings storage ([Skiff #129](https://github.com/illuminus5/skiff/issues/129)); the relative encoding confused a user, who closed the issue without a maintainer reply ([Skiff #114](https://github.com/illuminus5/skiff/issues/114)).

- [Clipper #62](https://github.com/isod89/clipper-fm1/issues/62) · 2026-11-14 · Clipper 1.3 · Cutoff and resonance sit on different CCs for each engine; he wants the four macro CCs always to control what is on screen, or at least consistent categories. "I need to memorize which CC goes where for each synth engine" · *open*
- [Felucca D#170](https://github.com/hugelton/Felucca/discussions/170) · 2026-10-08 · Felucca 1.1.5 · Controllers that can't remap their CCs can't use a fixed map; wanted learn-style mapping per track, and the momentary FX on CCs too. · *fixed in 1.5: hold GLO + D4 MIDI LEARN, up to 16 CCs; FX by CC open*
- [Melodee #105](https://github.com/keremimo/melodee/issues/105) · 2026-10-30 · Melodee 1.5.1 · MIDI profiles cover global control, but the user misses Sloop's per-parameter MIDI learn. "the only thing I miss after coming from Sloop" · *changed: nightly MIDI LEARN, later bound to panel controls*
- [Skiff #129](https://github.com/illuminus5/skiff/issues/129) · 2026-11-11 · Skiff 2.5.1 · Ten MIDI LEARN slots aren't enough for everything the user wants on the controller. "I can´t map everything I want to my controller" · *open: a 32-byte settings record holds 10; not in 2.7*
- [Skiff #114](https://github.com/illuminus5/skiff/issues/114) · 2026-11-10 · Skiff 2.5.1 · The remote knob CCs moved values in jumps and the wrong way until the user understood the relative two's-complement encoding and wrote rules in a MIDI router. "I didn't understand how the 2 complement midi implementation worked" · *closed by the reporter; no maintainer reply*
- [X0X #15](https://github.com/charlesvestal/fm1-x0x/issues/15) · 2026-10-11 · X0X 1.0.x · Wanted controllers to reach parameters whatever the current screen, and CC out (p-locks included) to drive other synths and keep controllers in sync; two more users added knobs they wanted. · *fixed in 1.2.0: CC in per part channel, CC OUT KNOBS/ALL, all values sent on load and undo*
- Related requests: a standard CC map with Program Change and MMC ([Felucca D#103](https://github.com/hugelton/Felucca/discussions/103), fixed in 1.1.5), CCs for each track's insert mix and LFO speed ([LOOM-8 #37](https://github.com/charlesvestal/fm1-loom/issues/37), fixed), a controller mode with CC banks on K1–K4 and DAW transport ([Felucca D#198](https://github.com/hugelton/Felucca/discussions/198), no reply) — see requests.md

### 11.3 What the FM-1 sequences doesn't reach a DAW or other gear
**Recurs:** Frequent · 8 users · 8 threads · Felucca, Skiff, ChoralRoot, fm1-chord, Hortator, DUB-1.
**Skiff:** Addressed: 2.2's MENU › MIDI › NOTES OUT ALL (the default) sends every note a track plays on its channel, and CH n EXT makes a track MIDI-only, its locks and automation sent as CCs ([Skiff #82](https://github.com/illuminus5/skiff/issues/82)).

- [Skiff #82](https://github.com/illuminus5/skiff/issues/82) · 2026-10-30 · Skiff 2.0.3 · Only the keys went out over USB MIDI; two users wanted sequenced notes out on each track's channel, to record patterns in a DAW or to compose on the couch and later drive analog synths. "compose something sitting on a couch in the evening" · *fixed in 2.2: NOTES OUT ALL; CH n EXT tracks*
- [Felucca D#279](https://github.com/hugelton/Felucca/discussions/279) · 2026-10-19 · Felucca 1.6.1 · Sequencer, arp and chord notes aren't sent, so a DAW can't record what the FM-1 plays; the user proposed a MIDI OUT mode setting, and a fork ([D#332](https://github.com/hugelton/Felucca/discussions/332)) added one, calling the omission an oversight. "So I can't record what the FM-1 plays into a DAW as MIDI" · *open, no maintainer reply*
- [ChoralRoot #37](https://github.com/Quixotic7/ChoralRootFM1/issues/37) · 2026-10-31 · ChoralRoot 0.29, fm1-chord · Users capturing chord ideas in a DAW want chord, bass and strum on separate channels; fm1-chord sends everything on channel 1 ([fm1-chord #2](https://github.com/math0ne/fm1-chord/issues/2)). "This makes midi recording for the strum plate practically unusable" · *open*
- [fm1-dub #11](https://github.com/sbegueria/fm1-dub/issues/11) · 2026-11-07 · DUB-1 1.4.x · Wanted to route DUB-1's notes into a main sequencer; it already sent them on fixed channels with clock, but the manual didn't say. "we haven't documented it well" · *changed: explained; manual to be updated*
- Related requests: one or two MIDI-only tracks for external gear ([Felucca D#105](https://github.com/hugelton/Felucca/discussions/105), noted for later), drum hits sent as MIDI notes ([Hortator #7](https://github.com/DeadActive/hortator/issues/7), open) — see requests.md

### 11.4 There's no Bluetooth MIDI, and advice for the stock firmware misleads
**Recurs:** Frequent · 8 users · 5 threads · Felucca, Skiff, X0X, LOOM-8.
**Skiff:** Open in Skiff ([Skiff #128](https://github.com/illuminus5/skiff/issues/128), [Skiff #138](https://github.com/illuminus5/skiff/issues/138)): Skiff doesn't use Bluetooth and a BLE stack exceeds the flash left, no promise. The 2.7 README now says that holding HOME (the stock Bluetooth switch) opens Skiff's MENU (README › Install).

- [Skiff #128](https://github.com/illuminus5/skiff/issues/128#issuecomment-6877442228) · 2026-11-14 · Skiff 2.6 · Advice online says to hold HOME to toggle Bluetooth; on Skiff that opens its menus, and a user spent hours trying to pair a keyboard. The issue itself asks for BLE MIDI host mode. "hold Home to toggle Bluetooth but that merely cycles through Skiff menus" · *changed: the 2.7 README explains; BLE MIDI and USB host on the wish list*
- [Skiff #138](https://github.com/illuminus5/skiff/issues/138) · 2026-11-14 · Skiff 2.6 · Using M-VAVE's SMC-Mixer needs a phone or MIDI host box in between plus manual CC mapping; asked for BLE pairing and a ready Mackie-mode profile for the six tracks. "requires a phone or external MIDI host box in the middle" · *open: no Bluetooth in Skiff, not enough flash*
- [Felucca #17](https://github.com/hugelton/Felucca/issues/17) · 2026-10-04 · Felucca 0.9/1.0 · The stock firmware's hold-HOME Bluetooth MIDI was gone; five users wanted it for a weighted piano, a keyboard without TRS out and iOS. "would make for great iOS integration" · *declined for now: the vendor BLE stack costs about 250 KB of flash and is closed-source; use USB MIDI or a BLE adapter*
- [X0X #52](https://github.com/charlesvestal/fm1-x0x/issues/52), [LOOM-8 #29](https://github.com/charlesvestal/fm1-loom/issues/29) · 2026-11-14 · X0X 1.2.x, LOOM-8 ~0.17 · The same user asked both firmwares for plug-and-play SMC-Mixer control of faders, mutes and transport, as Hortator offers. · *declined in both (no Bluetooth, no room; LOOM-8 suggests CC mode with relative encoders)*

### 11.5 Getting audio between the FM-1 and a computer over USB is limited
**Recurs:** Frequent · 6 users · 10 threads · Felucca, X0X, FM1 Open, LOOM-8, h1, Skiff, stock.
**Skiff:** Declined in Skiff: playing computer audio through the FM-1 is not planned ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)). Today Skiff sends a stereo USB input of the master, MENU › AUDIO › USB LEVEL FIXED keeps it at full level whatever MASTER is, and the firmware can't turn the speaker off (README › Menu). Per-track USB audio was not raised in Skiff.

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · Stock and Melodee let computer audio play through the FM-1; with Skiff, following a video tutorial meant wearing two pairs of headphones, and the user asked for a switch. · *declined: Skiff's USB audio sends the FM-1's mix to the computer*
- [h1 #83](https://github.com/jakehandy/h1/issues/83) · 2026-11-30 · h1 0.4.0 · The 10-channel stem output stopped an Android phone from seeing h1 as a microphone; asked for a stereo/stems switch and a USB level independent of MASTER for monitoring. "Keep USB audio levels independent on master volume" · *open*
- [Felucca #20](https://github.com/hugelton/Felucca/issues/20) · 2026-10-04 · Felucca 0.9 · The FM-1 appeared only as MIDI on a Mac, not as an audio input, so nothing could be recorded over USB; on macOS 13–15 the input stayed missing for weeks ([Felucca #67](https://github.com/hugelton/Felucca/issues/67)). · *fixed in 1.0: a stereo USB input carrying the master; macOS fix merged 2026-11-22*
- [Elektronauts #106](https://www.elektronauts.com/t/m-vave-fm-1/252170/106) · 2026-07-27 · stock V13/V14 · The speaker goes off with headphones or line out but not with USB audio, and the few settings offer no switch.
- Related requests: separate USB channels per part, or eight channels for a final mix on the computer ([X0X #16](https://github.com/charlesvestal/fm1-x0x/issues/16), [fm1_open #6](https://github.com/m-vave/fm1_open/issues/6), both declined for USB bandwidth and CPU) — see requests.md

### 11.6 A whole sound can't be recalled over MIDI
**Recurs:** Recurring · 5 users · 5 threads · Felucca, Skiff, stock.
**Skiff:** Open in Skiff ([Skiff #166](https://github.com/illuminus5/skiff/issues/166), no reply). Program Change loads the track's nth preset of its current engine (README › MIDI implementation).

- [Skiff #166](https://github.com/illuminus5/skiff/issues/166) · 2026-11-26 · Skiff 2.7.2 · Program Change only picks a preset within the track's current engine, so a DAW or hardware sequencer can't fully recall a sound; the user proposed Bank Select for the engine. "This makes full recall of a sound over MIDI impossible." · *open, no reply*
- [Felucca D#337](https://github.com/hugelton/Felucca/discussions/337) · 2026-11-26 · Felucca 1.8.x · The same user raised the same point on Felucca. · *open, no reply*
- [Felucca D#204](https://github.com/hugelton/Felucca/discussions/204) · 2026-10-09 · Felucca 1.4–1.5 · Wanted Program Change per channel from an external controller; one user said it was all that kept Felucca off stage, another that many presets would need bank select. "This is the only missing feature preventing me from using Felucca live on stage." · *fixed: works per channel*
- Related requests: Program Change on the stock firmware ([Synthtopia](https://www.synthtopia.com/content/2026/07/13/m-vave-introduces-fm-1-fm-pocket-synthesizer/); V13 notes later add PC 0–127) — see requests.md

### 11.7 Tracks can't be put on the channels existing gear uses
**Recurs:** Recurring · 4 users · 10 threads · Felucca, Sloop, X0X, h1.
**Skiff:** Not raised in Skiff. Since 1.3, MENU › MIDI › T1–T6 CHANNEL moves any track to any channel (README › Features, "USB and MIDI").

- [Felucca D#143](https://github.com/hugelton/Felucca/discussions/143) · 2026-10-07 · Felucca 1.0.5 · Only an any-channel mode or channels 1-4 existed; three users wanted each track on any channel to fit the gear they already have. "blocks of contiguous channels is of no help in a DAWless hardware setup" · *fixed: 1.4 blocks of four; 1.6 T1–T4 CHANNEL 1–16/OMNI/OFF, saved per project*
- [Sloop #90](https://github.com/isod89/sloop-fm1/issues/90), [Sloop #89](https://github.com/isod89/sloop-fm1/issues/89) · 2026-10-09 · Sloop ~2.5 · Users need drums on 10, bass on 2 and so on, and a way to make only the selected track listen. "there is no way to use it with external sequencer at the moment" · *fixed in 2.6: a GLO › MIDI page with per-track channels*
- [X0X #8](https://github.com/charlesvestal/fm1-x0x/issues/8) · 2026-10-09 · X0X pre-1.0 · Fixed channels clashed with a live hardware setup. · *fixed in 1.0*
- [X0X #18](https://github.com/charlesvestal/fm1-x0x/issues/18) · 2026-10-13 · X0X 1.0.x · A drum machine with a single drum channel can't drive both kits; asked for a note range per kit on one channel. · *declined: one channel per kit; use a MIDI router*
- [h1 #24](https://github.com/jakehandy/h1/issues/24) · 2026-11-19 · h1 0.2.x · Asked where to choose the MIDI channel. · *fixed in 0.3.1: a MIDI page with the channel*

### 11.8 The controller and the FM-1 fall out of step
**Recurs:** Recurring · 4 users · 7 threads · LOOM-8, Elixir, h1, Sloop 3.
**Skiff:** Not raised in Skiff. CC OUT sends the knobs' CCs, REMOTE turns ALGORITHM (the track) with a relative CC, and the README's MIDI table lists no Program Change going out (README › MIDI implementation).

- [LOOM-8 #31](https://github.com/charlesvestal/fm1-loom/issues/31) · 2026-11-14 · LOOM-8 ~0.17 · A controller's mute pads went out of step when tracks were muted on the FM-1 or by a scene change. · *fixed in 0.18: CC 9 per track on every mute change*
- [LOOM-8 #39](https://github.com/charlesvestal/fm1-loom/issues/39) · 2026-11-23 · LOOM-8 0.18 · Once mute feedback was added, controller pads needed two presses to mute, or acted inverted, unless CC out was off. · *fixed in 0.19*
- [Elektronauts #808](https://www.elektronauts.com/t/m-vave-fm-1/252170/808) · 2026-11-03 · Elixir 0.25.1 · Muting from the controller lights its pads the wrong way round; he wants mutes, PLAY and REC as toggles so the controller shows the state while the FM-1 is on another page ([#772](https://www.elektronauts.com/t/m-vave-fm-1/252170/772)). "Muting from LCXL, works the wrong way round for LED feedback" · *open*
- [h1 #59](https://github.com/jakehandy/h1/issues/59) · 2026-11-21 · h1 0.3.0 · Knobs go out as CCs but instrument and algorithm changes don't, so software can't tell which sound the knobs belong to. · *open*
- [Sloop3 #48](https://github.com/isod89/sloop3-fm1/issues/48) · 2026-11-30 · Sloop 3.4.4 · Tracks can only be selected from outside through the editor's SysEx; wants five pads to select tracks 1–5 for standalone live use. · *open*

### 11.9 Notes played in from outside ignore the track's scale or chords
**Recurs:** Recurring · 3 users · 4 threads · Skiff, DUB-1, h1.
**Skiff:** Open in Skiff ([Skiff #182](https://github.com/illuminus5/skiff/issues/182), no reply). Pitch bend, mod wheel, expression and sustain are received (README › MIDI implementation).

- [Skiff #182](https://github.com/illuminus5/skiff/issues/182) · 2026-12-03 · Skiff 2.7.2 · A MIDI keyboard playing a Skiff track stays chromatic even with SNAP on; asked for an option for MIDI IN to follow the track's ROOT and SCALE. "its notes stay chromatic even with SNAP enabled" · *open, no reply*
- [fm1-dub #2](https://github.com/sbegueria/fm1-dub/issues/2) · 2026-10-19 · DUB-1 1.3/1.4 · Setting the root on the FM-1's keys doesn't suit a guitarist; wanted DUB-1 to take the chords played on a MIDI guitar, like an arranger keyboard. · *open: planned for a coming release*
- Related requests: pitch bend, mod wheel, sustain and a velocity limit ([h1 #47](https://github.com/jakehandy/h1/issues/47), fixed in 0.3.1 and 0.4.0) — see requests.md

### 11.10 The clock source must be switched by hand
**Recurs:** Occasional · 2 users · 2 threads · Skiff.
**Skiff:** Open in Skiff ([Skiff #159](https://github.com/illuminus5/skiff/issues/159) noted for a later version; [Skiff #176](https://github.com/illuminus5/skiff/issues/176) no reply).

- [Skiff #159](https://github.com/illuminus5/skiff/issues/159) · 2026-11-18 · Skiff 2.7 · Wants CLOCK AUTO: follow USB or TRS when pulses arrive, otherwise run on the internal clock. "if no pulse is detected through USB or TRS" · *open: noted for a later version*
- [Skiff #176](https://github.com/illuminus5/skiff/issues/176) · 2026-11-30 · Skiff 2.7.2 · Sync is internal, USB or TRS, chosen by hand; asked for an AUTO setting as other gear has. "this require manual changes" · *open, no reply*

## 12. Scope and complexity

**Synthesis.** A group of forum users say FM-1 firmwares keep adding features until the simplicity that drew them in, and the core workflow, gets lost; they prefer focused, single-purpose firmwares and stability over versatility (Elektronauts, Synth Anatomy, Synthtopia). The pull the other way is also there: Sloop users repeatedly asked for more tracks, and one commenter wants to change firmware from the device instead of a computer. The forum corpus summary counts about 15 users under "too many features, menu diving" and about 8 under "choice overload and update churn"; this section holds the posts whose main point is scope. None of this has been raised in Skiff's tracker; Skiff has six tracks.

| # | Pain point | Recurrence | Firmwares | Skiff status |
|---|---|---|---|---|
| 12.1 | Feature piling loses the core workflow | Recurring · 5 users · 8 threads | Elixir, Hortator, ChoralRoot, Shrub, H1, stock V16, community firmwares | Not raised in Skiff |
| 12.2 | Too few tracks | Recurring · 5 users · 7 threads | Sloop, Sloop 3 | Not raised in Skiff |
| 12.3 | Changing firmware needs a computer | Single · 1 user · 2 threads | any | Not raised in Skiff |

### 12.1 Firmwares pile on features until the core workflow gets lost
**Recurs:** Recurring · 5 users · 8 threads · Elixir, Hortator, ChoralRoot, Shrub, H1, stock V16, community firmwares.
**Skiff:** Not raised in Skiff.

- [Elektronauts #976](https://www.elektronauts.com/t/m-vave-fm-1/252170/976) · 2026-11-11 · Elixir and other all-in-one firmwares · Liked early Elixir, but it became one more firmware that does everything; hardware should be an escape from the DAW's option paralysis, so he asks developers for modesty and focus. "I really wish devs would stop adding the kitchen sink."
- [Elektronauts #952](https://www.elektronauts.com/t/m-vave-fm-1/252170/952) · 2026-11-10 · Elixir, Hortator, ChoralRoot, Shrub · Finds firmwares that add every engine overwhelming, says Hortator's interface gains from being only a drum machine ([#418](https://www.elektronauts.com/t/m-vave-fm-1/252170/418)), and worries Shrub's additions could clutter its core workflow ([#1324](https://www.elektronauts.com/t/m-vave-fm-1/252170/1324)). "I'd generally vote for stability over versatility"
- [Elektronauts #1256](https://www.elektronauts.com/t/m-vave-fm-1/252170/1256) · 2026-11-28 · H1 and others · Contrasts H1's simple but deep interface with the many firmwares that pack in too much. "Lots of firmwares cram too much in"
- [Synth Anatomy](https://synthanatomy.com/2026/07/m-vave-fm-1-review-low-budget-pocket-fm-ynthesizer-with-iconic-sounds.html) · 2026-11-21 · stock V16 and earlier · A commenter feels newer firmware has worn away the simplicity that made the original appealing.
- [Synthtopia](https://www.synthtopia.com/content/2026/11/03/how-to-vibe-code-your-own-firmware-for-the-m-vave-fm-1-synthesizer/) · 2026-11 · community firmwares · A commenter calls the community firmwares' workflows unfinished ([sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3160898) has a similar remark). "half-baked workflow"

### 12.2 There are too few tracks for a full arrangement
**Recurs:** Recurring · 5 users · 7 threads · Sloop, Sloop 3.
**Skiff:** Not raised in Skiff. Skiff has six tracks (README › Features; DESIGN.md › Six tracks).

- [Sloop #159](https://github.com/isod89/sloop-fm1/issues/159), [Sloop #179](https://github.com/isod89/sloop-fm1/issues/179) · 2026-10-17 · Sloop 2.7.1 · Users asked for two more tracks, one pointing out that FM1 Open has twice as many; three earlier issues ([#22](https://github.com/isod89/sloop-fm1/issues/22), [#25](https://github.com/isod89/sloop-fm1/issues/25), [#51](https://github.com/isod89/sloop-fm1/issues/51)) asked the same, one for a click output without giving up one of the four tracks. · *open in 2.x (the maintainer's stance on four tracks is in [Sloop #40](https://github.com/isod89/sloop-fm1/issues/40)); Sloop 3 has five tracks, which a user thanks it for in [Sloop3 #1](https://github.com/isod89/sloop3-fm1/issues/1)*

### 12.3 Changing firmware means reflashing from a computer
**Recurs:** Single · 1 user · 2 threads · any.
**Skiff:** Not raised in Skiff.

- [Synthtopia](https://www.synthtopia.com/content/2026/11/23/free-firmware-turns-m-vave-fm-1-into-an-elektron-monomachine-inspired-groovebox/) · 2026-11 · any · Asks for a way to switch firmware from the device itself instead of reflashing from a computer ([Elektronauts #516](https://www.elektronauts.com/t/m-vave-fm-1/252170/516) discusses the same hopping).
