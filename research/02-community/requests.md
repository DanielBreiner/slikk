# Requests that imply unmet UX needs

Phase 2 of the [research](../README.md), collected 2026-12-03; the companion to [pain-points.md](pain-points.md), with every source listed in [sources.md](sources.md). Evidence only: the requests are the users' own, and nothing here is a design decision.

This file collects the 409 feature and workflow requests (plus 9 added in a final sweep of smaller repositories) found in the community research: GitHub issues and discussions of Skiff, Felucca, Sloop and the other FM-1 firmwares, plus forum and video threads (Elektronauts, sequencer.de, the M-VAVE forum, Synthtopia, YouTube). They are grouped into 102 clusters by the need behind the request, with song and arrangement building first; each "Implied need" line names what users cannot do today, not a design. Recurrence counts distinct users (forum handles and +1 commenters included), threads (the entries' own threads plus threads named as raising the same point) and firmwares: **Frequent** is 6 or more users, **Recurring** 3 to 5, **Occasional** 2 and **Single** 1. **Skiff** status is taken only from the Skiff threads, the maintainer's replies, DESIGN.md and README.md: *Addressed*, *Partly addressed* (what remains), *Open in Skiff* (raised, no fix yet), *Declined in Skiff*, *Not raised in Skiff* (with what Skiff does today where the docs say it plainly) or *Unknown*. Each evidence line gives the thread, the date, the firmware and version, a paraphrase, at most one short quote, and the thread's own outcome in italics; firmware names in the bullets refer to the firmware where the request was made.

| # | Area | Clusters | Requests |
|---|---|---|---|
| 1 | Song and arrangement building | 29 | 117 |
| 2 | Pattern management (outside songs) | 2 | 10 |
| 3 | Saving, projects and undo | 3 | 5 |
| 4 | Navigation and control mapping | 7 | 36 |
| 5 | Modifiers and shortcuts | 3 | 12 |
| 6 | Sequencer editing | 16 | 69 |
| 7 | Performance | 9 | 31 |
| 8 | Display and feedback | 11 | 59 |
| 9 | Documentation and learning | 5 | 15 |
| 10 | Sounds and presets | 6 | 17 |
| 11 | MIDI and external gear | 8 | 39 |
| 12 | Other | 3 | 8 |
| | **Total** | **102** | **418** |

## 1. Song and arrangement building

### Song capacity and structure

### 1.1 More tracks for a full arrangement

**Implied need:** Users can't carry a full arrangement (several instruments plus drums, or a click) on the tracks available.

**Recurs:** Frequent · 8 users · 9 threads · Skiff, Felucca, Sloop.  **Skiff:** Open in Skiff: eight tracks shown four per page is noted but needs memory ([Skiff #151](https://github.com/illuminus5/skiff/issues/151)); Skiff has six tracks (README › Features).

- [Felucca D#207](https://github.com/hugelton/Felucca/discussions/207) · 2026-10-09 · Felucca 1.4-1.5 · Ranks eight sequencer tracks above every other feature, since three instruments and a drum track can't carry an arrangement. "You can't really do full arrangements with 3 instrument + 1 drum tracks." *no reply*
- [Sloop #159](https://github.com/isod89/sloop-fm1/issues/159), [Sloop #179](https://github.com/isod89/sloop-fm1/issues/179) · 2026-10-17 · Sloop 2.7.1 · Several users want two more tracks, and one wants a click output without giving up a track. *open in 2.x; Sloop 3 has five tracks*
- [Felucca D#229](https://github.com/hugelton/Felucca/discussions/229) · 2026-10-11 · Felucca 1.5.1 · Shares a workaround: packing four instruments into one sample slot, an octave each, to get past the track limit. "FOUR different sounds in ONE FM-1 Felucca track" *no reply*
- [Skiff #151](https://github.com/illuminus5/skiff/issues/151) · 2026-11-17 · Skiff 2.7 · Asked for eight tracks shown four per page, partly so labels get wider and easier to read. "The text of the page would be wider and more easily readable." *noted; needs memory*

### 1.2 More room for longer songs: sections, patterns and list entries

**Implied need:** Users can't fit a whole song with its variations into the sections, patterns or list entries the firmware offers.

**Recurs:** Frequent · 7 users · 19 threads · Skiff, Felucca, Sloop, Melodee, ChoralRoot, Optimist, Clipper, LOOM-8, h1.  **Skiff:** Partly addressed: since 2.0 chained entries play as one long pattern ([Skiff #44](https://github.com/illuminus5/skiff/issues/44)), but a pattern stays at 64 steps ([Skiff #45](https://github.com/illuminus5/skiff/issues/45)) and a track's list at 16 entries (README › Patterns, lists and the song); per-note conditions that would save entries are planned for 2.8 ([Skiff #92](https://github.com/illuminus5/skiff/issues/92)).

- [Melodee D#77](https://github.com/keremimo/melodee/discussions/77) · 2026-10-22 · Melodee 1.5 · Recreating real tracks with drum variations and bridges, the user ran out of song sections quickly and asked for more. "I find that I run out of sections pretty quickly" *maintainer: limited by song storage; planned for 1.6*
- [Sloop #40](https://github.com/isod89/sloop-fm1/issues/40) · 2026-10-07 · Sloop ~2.3 · Four sections were used up fast; the user asked for about eight chainable loops so whole songs become feasible. *declined for tracks only; the clarification about sections got no reply*
- [Sloop #85](https://github.com/isod89/sloop-fm1/issues/85), [Sloop #84](https://github.com/isod89/sloop-fm1/issues/84#issuecomment-6072869289) · 2026-10-09 · Sloop ~2.5 · Asked for as many patterns as possible and for longer ones; a commenter would rather have more patterns than longer ones. "I'd prefer more patterns instead of a single pattern with longer steps" *closed without comment*
- [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2) · 2026-10-22 · LOOM-8 ~0.6 · Eight patterns per track is called the main limit for linear, non-repetitive songs; the user would trade projects for patterns. "This is the most limiting factor for non-repetitive music genres on most grooveboxes." *declined: storage and RAM*
- [Felucca D#215](https://github.com/hugelton/Felucca/discussions/215) · 2026-10-10 · Felucca 1.5.1 · Asked for 128 steps and more patterns and tracks, as other firmwares offer. *no reply*
- [Skiff #45](https://github.com/illuminus5/skiff/issues/45) · 2026-10-24 · Skiff 1.4 · Wanted 128- or 256-step patterns for long phrases, because chaining uses up song entries. "would save precious entries in song mode" *2.0 answered with chains; patterns stay 64 steps*
- [Skiff #92](https://github.com/illuminus5/skiff/issues/92) · 2026-11-02 · Skiff 2.1.1 · Conditions are per step, so users alternate near-identical patterns in a list and use up entries; asked for per-note conditions. "significantly reduce list slot consumption of patterns" *planned for 2.8*

### 1.3 Several patterns per track instead of whole-project snapshots

**Implied need:** Where a section switches every track at once, a short part has to be copied into every section and tracks can't follow their own arrangement.

**Recurs:** Frequent · 7 users · 7 threads · Felucca, Sloop.  **Skiff:** Not raised in Skiff: each track plays its own list of entries drawn from a shared pool of 64 patterns (README › Patterns, lists and the song).

- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4-1.0.5 · Projects end up used just to get more steps; asked for several patterns per track, picked with SEQ plus a key, with chaining and repeats. "per-track chaining/multiple patterns per track would be huge" *no maintainer reply*
- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-10 · Felucca 1.5.1 · One user coded per-track pattern switching in a private branch; another warned that storage would then need a gauge of steps left. "how you’d let the user know when they're running out of steps" *no maintainer reply*
- [Sloop #40](https://github.com/isod89/sloop-fm1/issues/40#issuecomment-6040835138) · 2026-10-07 · Sloop ~2.3 · A Sloop section is every track's pattern at once; the user wants per-track patterns, chaining and scenes, or at least more section slots. "section IS the pattern (with more params) for each tracks" *no reply; Sloop 3 later added per-track patterns*
- [Sloop #142](https://github.com/isod89/sloop-fm1/issues/142) · 2026-10-15 · Sloop ~2.6 · An 8-step drum loop must be copied into every section; asked for free-length per-track patterns, reused and ordered per track. "A section is a whole-project snapshot, so every track changes at once." *no reply; Sloop 3 moved to per-track patterns*

### 1.4 A song mode on firmwares that have none

**Implied need:** On firmwares without chaining, users can't turn loops or patterns into a song that plays the same way every time.

**Recurs:** Frequent · 7 users · 16 threads · Felucca, h1, ChoralRoot, Optimist, Melodee, DUB-1, stock, InfeKt.  **Skiff:** Not raised in Skiff: SONG plays each track down its list, with CHAIN, SONG ONCE and scenes (README › Patterns, lists and the song).

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Asked for a chain that stores only the play order of existing patterns, so whole songs can be arranged cheaply. "make it possible to arrange complete songs or longer sequences" *added about 1.0.2*
- [h1 #65](https://github.com/jakehandy/h1/issues/65) · 2026-11-23 · h1 0.3.x · Listed pattern chaining among the user's wishes. *0.4.0 added a first song mode of up to 16 parts*
- [h1 #57](https://github.com/jakehandy/h1/issues/57) · 2026-11-21 · h1 0.3.0 · Asked for several step or loop scenes switched with SEQ and an octave key, and knob moves recorded into steps. *0.4.0 song mode as a light version of scenes; automation not added*
- [ChoralRoot #52](https://github.com/Quixotic7/ChoralRootFM1/issues/52) · 2026-11-12 · ChoralRoot 0.41 · Each loop slot is queued by hand; asked for a short stored list of slots with repeats, switching on the cycle, with a status line. "Today each slot has to be queued by hand." *open*
- [M-VAVE forum topic 43](https://forum.m-vave.com/topic/43) · 2026-10-27 · stock · Asks M-VAVE for a companion with pattern chaining, song mode and scene launch, because FM-1 sounds can't become finished tracks. "no affordable way to turn those sounds into complete tracks" *only reply points to third-party hardware*
- [fm1-dub #10](https://github.com/sbegueria/fm1-dub/issues/10) · 2026-11-05 · DUB-1 1.4.x · Wanted to sequence the presets instead of the generative engine; the answer was a repeatable arrangement of cues placed at chosen bars. *declined; 1.5.0 announced sets with cues*
- [InfeKt #9](https://github.com/j0kerpack/InfeKt-FM1/issues/9) · 2026-11-26 · InfeKt 1.19.8 · Asks to store songs with their patterns and recall them, and for a fourth part, since drums, bass, pad and lead are the minimum for a song. "Pattern sequencer is nice, but I see no Song mode." *open*

### 1.5 One view of the song across all tracks, or scenes as its unit

**Implied need:** Users who think in sections (verse, chorus) can't see or build the song as one timeline across tracks; per-track lists feel indirect to them.

**Recurs:** Recurring · 4 users · 8 threads · Skiff, Felucca, Optimist, ChoralRoot, Melodee, Sillage.  **Skiff:** Open in Skiff: a song timeline is noted as a bigger change and not planned ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)); the 16 PERFORM scenes exist, but one user asking for scenes didn't know ([Skiff #162](https://github.com/illuminus5/skiff/issues/162)).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · One list per track felt unintuitive; the user wants one timeline that switches from verse to chorus, with each instrument's pattern chosen per section. "I feel that having an overall song timeline would be easier" *noted as a bigger change; not planned*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-10-31 · Optimist 0.2 · Proposes a tracker-like grid of tracks by song steps with a repeat row, and says Skiff's song mode is similar. "This is somehow similar to how Skiff song mode works." *0.3 took the clone-or-empty prompt; the grid was not built*
- [Skiff #162](https://github.com/illuminus5/skiff/issues/162) · 2026-11-22 · Skiff 2.7 · Asked for scenes to build songs as on LOOM-8, not knowing that PERFORM already has 16. "Scenes are easier to construct a song. Like in Loom-8." *pointed to Learn › PERFORM; closed*
- [Felucca D#326](https://github.com/hugelton/Felucca/discussions/326) · 2026-11-11 · Sillage (Skiff fork) · A fork author built on Skiff's scenes and keyboard pattern launch, aiming at a path from a sound to an idea to a song, and asked for feedback. *show-and-tell, no replies*

### Shaping sections

### 1.6 Let tracks drop out or come in, section by section

**Implied need:** Users can't easily rest a track, or a single drum voice, for part of a song to make build-ups, drops and breakdowns.

**Recurs:** Frequent · 7 users · 10 threads · Skiff, Felucca, Sloop, Optimist, LOOM-8.  **Skiff:** Addressed: since 1.2.1 an empty entry between patterns plays as a rest ([Skiff #12](https://github.com/illuminus5/skiff/issues/12)), and since 1.4 a REST can go on any entry with its own REPS ([Skiff #28](https://github.com/illuminus5/skiff/issues/28)).

- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Asked for song rows that choose a pattern, which channels play and repeats, so tracks can enter one by one. "Add the option to play channels, so we can build up a song progressively." *added in 1.4: sections set a slot or a rest per track*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4-1.5 · Asked for sections that keep drums but drop bass or lead, or silence everything for a bar. *no reply*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Keys A-D pick a track's slot on SONG; asked for a key that picks an empty slot directly. *no reply*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · Wants an explicit empty pattern per track on the song page so instruments can be added progressively. "This makes building up a song with progressive addition of instruments easy" *unknown*
- [Skiff #12](https://github.com/illuminus5/skiff/issues/12) · 2026-10-16 · Skiff 1.2 · Blank entries between a track's patterns were skipped, so a track couldn't sit out part of the song. "add some mute phases of each of the tracks to the song" *fixed in 1.2.1: an empty entry plays as a rest*
- [Skiff #28](https://github.com/illuminus5/skiff/issues/28) · 2026-10-20 · Skiff 1.3.3 · Making a track start late or end early needed dummy empty patterns; asked for REST as a pickable entry with its own repeats. "without the need of making empty patterns for that purpose" *fixed in 1.4: REST on any entry*
- [Sloop3 #50](https://github.com/isod89/sloop3-fm1/issues/50) · 2026-12-01 · Sloop 3.4.4 · Muting a pattern in a song line worked in the web UI but not on the device, and the docs didn't say how. "My current workaounrd is to use an empty pattern" *open; community PR*
- [LOOM-8 #1](https://github.com/charlesvestal/fm1-loom/issues/1) · 2026-10-21 · LOOM-8 ~0.6 · Wanted per-drum-voice mutes stored with the sequence, so each build-up doesn't use up a scene. "So it is possible to do buildups without wasting Scenes." *changed: scenes can now mute single drum voices*

### 1.7 Change level, effects, sound or tempo per section without copying patterns

**Implied need:** Users can't give a section its own level, effect moves, instrument or tempo without duplicating and editing patterns.

**Recurs:** Recurring · 5 users · 9 threads · Skiff, Felucca, Sloop, LOOM-8.  **Skiff:** Partly addressed: an entry can carry its own sound since 2.0 ([Skiff #30](https://github.com/illuminus5/skiff/issues/30)); a per-entry level or fade has only the workaround of recording LEVEL moves into a copied pattern ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · To bring a track in quietly the user set every velocity of a copied pattern to 1, because a REST broke chord follow; asked for a level or fade per entry. "I wasn't able to find a pattern-level volume override" *workaround in 2.5: record LEVEL moves into the copy*
- [LOOM-8 #41](https://github.com/charlesvestal/fm1-loom/issues/41) · 2026-11-23 · LOOM-8 0.18 · A filter sweep over an 8-bar intro scene meant copying many patterns and editing each one's effects; asked for scene-level automation. "using the scene as the basic unit of song building feels intuitive" *fixed in 0.19: a MOD track per scene*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Would rather record effect moves across the song timeline than inside patterns. "even more useful than automating inside the patterns" *no reply*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Asked for per-section cut points so each track plays only part of its pattern in a section. *no reply*
- [Skiff #30](https://github.com/illuminus5/skiff/issues/30) · 2026-10-21 · Skiff 1.4 · Wanted engine or preset changes stored as song events, so instruments swap between verse and chorus. "This way we could have instruments swap between verse and chorus for example." *fixed in 2.0: SOUND on a song entry*
- [Sloop3 #19](https://github.com/isod89/sloop3-fm1/issues/19) · 2026-11-18 · Sloop 3.4.0 · Sloop 2.8 kept a tempo per section, allowing tempo changes in a song and four separate sketches; asks for the same in 3.x. "a doodle pad that can save 4 ideas, tempo and all" *no reply*

### Editing the arrangement

### 1.8 Create or copy a pattern straight from the song list

**Implied need:** While building a song, users can't put a fresh or copied pattern into the list where they are without detours that overwrite or dead-end.

**Recurs:** Recurring · 3 users · 3 threads · Skiff, Optimist.  **Skiff:** Addressed: SONG's KNOB 2 offers NEW ([Skiff #32](https://github.com/illuminus5/skiff/issues/32)) and COPY+, which puts the copy in the next empty entry ([Skiff #33](https://github.com/illuminus5/skiff/issues/33)), both since 2.0.

- [Skiff #32](https://github.com/illuminus5/skiff/issues/32) · 2026-10-21 · Skiff 1.4 · Getting a fresh pattern onto an entry wasn't possible from SONG; asked for NEW on KNOB 2. *fixed in 2.0: NEW*
- [Skiff #33](https://github.com/illuminus5/skiff/issues/33) · 2026-10-21 · Skiff 1.4 · COPY overwrote the selected entry, while songs nearly always need the copy placed after the original. "I very rarely, if ever, need to replace an existing pattern with its copy." *fixed in 2.0: COPY+*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · Turning a knob on an unused scene only said EMPTY SCENE; asked that it create the scene, and that a new pattern number offer clone or empty. *fixed in 0.3*

### 1.9 Restructure an arrangement after it is built

**Implied need:** Users can't insert or delete a measure, copy a whole track, or start the next section from a copy without dragging unwanted details along.

**Recurs:** Occasional · 2 users · 4 threads · Skiff, Sloop.  **Skiff:** Open in Skiff: copying a track and inserting or deleting a measure are open ([Skiff #79](https://github.com/illuminus5/skiff/issues/79)); the other jobs exist but are spread over several gestures.

- [Skiff #79](https://github.com/illuminus5/skiff/issues/79) · 2026-10-29 · Skiff 2.0.3 · Asked for one job menu with copy and clear of patterns and tracks, transpose, and insert or delete a measure. "a job menu like the ones in classic Yamaha sequencers" *partly existing; copy track and insert/delete measure open*
- [Sloop #260](https://github.com/isod89/sloop-fm1/issues/260) · 2026-11-14 · Sloop 2.8.5 · Copying a section to start the next one carried every note's nudge, which then had to be reset note by note. "I was copying scenes to help build the next section" *no reply*

### 1.10 Repeat counts and chains in the song list

**Implied need:** Users can't repeat a bar or join patterns into a longer block without entering the same thing many times.

**Recurs:** Occasional · 2 users · 3 threads · Skiff, X0X.  **Skiff:** Addressed: every entry has REPS (1x-16x), and since 2.0 CHAIN joins entries into one pattern ([Skiff #44](https://github.com/illuminus5/skiff/issues/44)).

- [X0X #7](https://github.com/charlesvestal/fm1-x0x/issues/7) · 2026-10-09 · X0X pre-1.0 · Playing a bar four times meant entering it four times in the song menu; asked for a repeat count per entry. "rather than having to enter x bars repeatedly" *planned for 1.0*
- [Skiff #44](https://github.com/illuminus5/skiff/issues/44) · 2026-10-24 · Skiff 1.4 · Asked to chain entries into one longer loop with a visible border, the last entry's repeats repeating the whole block. "build pattern chains in the song sequencer for longer loops" *fixed in 2.0: CHAIN*

### 1.11 Arrange a song in the web editor

**Implied need:** Users building a song in the browser had no page to order sections and repeats.

**Recurs:** Single · 1 user · 2 threads · Sloop.  **Skiff:** Not raised in Skiff: the editor's Song tab shows the lists, scenes and pattern pool (README › The web editor).

- [Sloop #63](https://github.com/isod89/sloop-fm1/issues/63) · 2026-10-08 · Sloop ~2.4 · There was no browser page for ordering sections and repeats, so the user contributed one, plus a piano roll. "there was no browser arrangement page for organizing sections and repetitions" *maintainer: real gaps; contribution welcomed*

### Position and overview

### 1.12 See the song's structure and position at a glance

**Implied need:** Users can't tell where playback is in the whole song, how long each part lasts, or what each section is for.

**Recurs:** Recurring · 3 users · 7 threads · Skiff, Felucca.  **Skiff:** Partly addressed: since 2.5 SONG shows BAR n OF m and each entry's bars ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)); a knob that moves through song time is noted, not built ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)).

- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · HOME's counter restarts every four bars; asked for a running bar count for the song and each block's starting bar. "It would be nice if there were a song-level continuous bar counter" *fixed in 2.5: BAR n OF m*
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · PRESETS and KNOB 1 both step through entries on SONG; asked for one of them to move through song time, since odd pattern lengths make columns misleading. "PRESETS and KNOB1 knobs seem to do the same thing on the SONG page" *noted as a bigger change*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4-1.5 · Asked for sections named by musical role (INTRO, MAIN A, ENDING) instead of slot letters. "Allow sections to have musical roles, not just project-slot names." *no reply*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4-1.5 · Asked for an optional compact list of song events next to the timeline, with tempo changes later. "Keep the current timeline, but optionally provide a compact list of song events" *no reply*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Suggested the SONG screen take the look of the four-track HOME overview. *no reply*

### Playback and auditioning

### 1.13 Start the song from the top, or from the part being worked on

**Implied need:** Users can't quickly restart the whole song, play it once, or hear a change from the line they are editing.

**Recurs:** Recurring · 4 users · 6 threads · Skiff, Sloop.  **Skiff:** Partly addressed: SONG ONCE (2.0, [Skiff #47](https://github.com/illuminus5/skiff/issues/47)), GLO + PLAY restarts every track ([Skiff #88](https://github.com/illuminus5/skiff/issues/88)), and since 2.5 SHIFT + PLAY plays from any entry (README › Patterns, lists and the song); START ALL in the FX layer is noted ([Skiff #143](https://github.com/illuminus5/skiff/issues/143)).

- [Skiff #47](https://github.com/illuminus5/skiff/issues/47) · 2026-10-24 · Skiff 1.4 · SONG only looped each list; asked for a mode that plays the song once from every track's first entry and stops. "let all the tracks stop at each's last entry" *fixed in 2.0: SONG ONCE*
- [Skiff #88](https://github.com/illuminus5/skiff/issues/88) · 2026-11-01 · Skiff 2.1.1 · Wanted one way to put every track back on its first entry; the existing GLO + PLAY was unknown even to this heavy user. "without the need of selecting them individually" *already existed: GLO + PLAY*
- [Sloop3 #27](https://github.com/isod89/sloop3-fm1/issues/27) · 2026-11-22 · Sloop 3.4.1 · Song playback always starts at line 1 and loops, so checking a change on line 11 means waiting through the lines before it. "you have to wait for lines 1-9 to play before you can audition" *no reply*
- [Skiff #143](https://github.com/illuminus5/skiff/issues/143) · 2026-11-16 · Skiff 2.6 · Bringing every track back to its first entry means leaving the FX layer for GLO; asked for START ALL next to FX's mute keys. "today that means leaving FX for GLO" *noted for a later version*

### 1.14 Loop one section or region of the song

**Implied need:** Users can't loop part of a song while working on it, or keep loop points to jump between.

**Recurs:** Single · 1 user · 2 threads · Felucca.  **Skiff:** Not raised in Skiff: with SONG OFF each track loops the entry it is on (README › Patterns, lists and the song).

- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Asked for a LOOP function with an on-screen bar, keys to loop the current section or the whole song, and stored loop points. *no reply*

### Transitions, scenes and live switching

### 1.15 Queue the next pattern or section live, landing on the bar

**Implied need:** Performers can't switch patterns or sections during playback so that the change lands on the bar or phrase.

**Recurs:** Recurring · 5 users · 6 threads · Felucca, Hortator.  **Skiff:** Not raised in Skiff: PERFORM (hold ARP) launches any track's entries from the white keys at the next LOOP, BAR, BEAT or NOW (README › Features).

- [Felucca D#140](https://github.com/hugelton/Felucca/discussions/140) · 2026-10-07 · Felucca 1.0.4-1.0.5 · Wants to jump between sequences during playback, switching at the end of the phrase with no load gap, ideally per track. "hopefully without loading between them and switching at the end of the phrase" *no maintainer reply*
- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4-1.5 · Pressing a section during playback should queue it for the next bar or the end of the current section. "more reliable live transitions without interrupting the groove" *no reply*
- [Felucca D#150](https://github.com/hugelton/Felucca/discussions/150) · 2026-10-07 · Felucca 1.0.4-1.0.5 · Asked for a performance mode where white keys select patterns and black keys mute single drums. "change patterns/mute individual drums live using the keys" *no reply*
- [Felucca D#331](https://github.com/hugelton/Felucca/discussions/331) · 2026-11-17 · Felucca 1.8.x · Wants live pattern switching quantized to bars; the community pointed to SONG, which only covers pre-programmed changes. "switch patterns live synced to bars/beats would be brilliant" *no maintainer reply*
- [Hortator #30](https://github.com/DeadActive/hortator/issues/30) · 2026-11-14 · Hortator ~0.26 · The closest thing to live variation offered was preparing pattern variations and flipping between them. *open*

### 1.16 Switch sections from external MIDI: pedals, Program Change, another box

**Implied need:** Performers with their hands busy can't switch sections or follow another device's set from incoming MIDI.

**Recurs:** Recurring · 3 users · 4 threads · Sloop, X0X.  **Skiff:** Not raised in Skiff: Program Change loads a preset, and REMOTE CCs 102-115 press the panel's buttons (README › MIDI implementation).

- [Sloop #44](https://github.com/isod89/sloop-fm1/issues/44#issuecomment-6046047896) · 2026-10-07 · Sloop ~2.3 · Proposed Program Change 0-3 to pick sections A-D from a pad controller, as explicit commands rather than emulated presses. *open in practice: PC/CC work was unstable*
- [Sloop #235](https://github.com/isod89/sloop-fm1/issues/235) · 2026-11-01 · Sloop ~2.8.4 · A singing guitarist needs foot pedals to switch sections and mute tracks, quantized to the bar. "hand's free operation via foot pedals is crucial" *no reply*
- [X0X #56](https://github.com/charlesvestal/fm1-x0x/issues/56) · 2026-11-27 · X0X 1.3 · Playing next to a TR-8S, wanted X0X to follow its Program Changes so a set needs no hand on HOME. "With a map, X0X could follow a set with no hand on HOME." *accepted in a simpler form*

### 1.17 Recall a whole state at once: scenes of patterns, mutes or knob values

**Implied need:** Performers can't change several tracks' patterns, or several parameters, in one gesture for a transition or build.

**Recurs:** Occasional · 2 users · 8 threads · Felucca, Melodee, Optimist, FMini-1, ChoralRoot.  **Skiff:** Partly addressed: 16 scenes recall every track's entry and mutes, staged to land together (README › Patterns, lists and the song); a scene keeps entries and mutes only, not knob values.

- [Melodee D#124](https://github.com/keremimo/melodee/discussions/124) · 2026-11-07 · Melodee 1.6.x · Each knob moves one track's pattern, so changing the arrangement live goes track by track; asked for launching a whole column of patterns. "launching a column would be a more direct gesture" *no reply*
- [Felucca D#73](https://github.com/hugelton/Felucca/discussions/73) · 2026-10-05 · Felucca 1.0.x · Asked for one macro over several parameters, with macro states saved as scenes for transitions and builds. "possibly save different macro states as scenes" *partly: 1.4 MOMENTARY; scenes open*
- [Felucca #55](https://github.com/hugelton/Felucca/issues/55) · 2026-10-05 · Felucca 1.0.x · The same request filed as an issue: macros and scenes to switch between in a live set. *promised for a later version; nothing in the thread*

### 1.18 Pattern changes that restart cleanly and show they are queued

**Implied need:** Users can't trust a pattern change to start every track on the one, or see that a change is waiting.

**Recurs:** Occasional · 2 users · 3 threads · ELECTRO DRUM.  **Skiff:** Not raised in Skiff.

- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3156912) · 2026-11-22 · ELECTRO DRUM / ELECTRO SIX · Answering the developer, a user says a chained or switched pattern should always start every track at step 1. *fixed: all voices restart on the one*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3155838) · 2026-11-18 · ELECTRO DRUM 0.13 · OCT+ confirms a queued pattern change but gives no cue; it should blink. *fixed: OCT+ blinks and the position is shown*

### 1.19 Fills and transitions that play without manual pattern changes

**Implied need:** Users can't get a fill or transition between sections, or a pattern that evolves, without switching patterns by hand at the right moment.

**Recurs:** Single · 1 user · 3 threads · Felucca.  **Skiff:** Not raised in Skiff: FEEL sets trig conditions per step, and FILL is on the GLO layer (README › Features).

- [Felucca D#200](https://github.com/hugelton/Felucca/discussions/200) · 2026-10-09 · Felucca 1.4-1.5 · Asked for transition sections that play once and move on, so a verse-to-chorus change doesn't rely on switching at the right moment. "creates natural verse-to-chorus transitions without manually changing patterns at the right moment" *no reply*
- [Felucca D#209](https://github.com/hugelton/Felucca/discussions/209) · 2026-10-09 · Felucca 1.4-1.5 · Asked for Elektron-style 1:2, FILL and NOT FILL conditions so patterns evolve without switching patterns. "creating evolving patterns without manually switching patterns" *fixed in 1.6: conditions counted per song section*

### Recording an arrangement

### 1.20 Turn a played performance into an arrangement

**Implied need:** Users can't capture what they did live (launches, section changes, punch-ins) as a song or as MIDI they can keep.

**Recurs:** Recurring · 3 users · 6 threads · Sloop, Melodee, ChoralRoot, Optimist.  **Skiff:** Not raised in Skiff.

- [Melodee D#124](https://github.com/keremimo/melodee/discussions/124) · 2026-11-07 · Melodee 1.6.x · Wants scene launches logged like jam sections, so a live performance becomes a song arrangement with no extra steps. "Take jam would turn a live performance into an arrangement with no extra work" *open*
- [Optimist #142](https://github.com/w0ts/optimist/issues/142) · 2026-11-01 · Optimist 0.2 · REC during song playback should record into whichever pattern is playing. "that's a way to go beyond the 4 bars limit" *not addressed in the reply*
- [Sloop #267](https://github.com/isod89/sloop-fm1/issues/267) · 2026-11-19 · Sloop 2.8.5 · Notes go out over MIDI but section switches, punch-ins and CCs don't, so a performed set is lost when recording in a DAW. *no reply*

### Song storage, export and sets

### 1.21 Export a song as stems

**Implied need:** Users can't get each track of a song out as separate audio without recording one soloed pass per track.

**Recurs:** Frequent · 9 users · 12 threads · Felucca, Sloop, LOOM-8, X0X, FM1 Open, h1.  **Skiff:** Not raised in Skiff: USB audio is one stereo input that records the master on a computer (README › Features).

- [Sloop #222](https://github.com/isod89/sloop-fm1/issues/222), [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121), [Sloop #125](https://github.com/isod89/sloop-fm1/issues/125), [Sloop3 #37](https://github.com/isod89/sloop3-fm1/issues/37) · 2026-10-12 · Sloop 2.6-3.4 · Users want each track on its own USB channel to record stems; today they solo one track per pass. *on the idea list*
- [Felucca D#331](https://github.com/hugelton/Felucca/discussions/331) · 2026-11-17 · Felucca 1.8.x · Wants easy stem export over 4-channel USB; the community workaround is one soloed pass per track. "export stems easily by 4ch usb interface" *no maintainer reply*
- [LOOM-8 #42](https://github.com/charlesvestal/fm1-loom/issues/42) · 2026-11-24 · LOOM-8 0.18 · Asked for stem export; the browser export page gained a zip of the master plus eight dry tracks. *fixed in the web export page*
- [Sloop #237](https://github.com/isod89/sloop-fm1/issues/237) · 2026-11-02 · Sloop ~2.8.4 · Wants one-click rendering of every track of every section as named loops, since a DAW session is slow. "which is fine, but also time consuming" *no reply*
- [X0X #16](https://github.com/charlesvestal/fm1-x0x/issues/16) · 2026-10-11 · X0X 1.0.x · Wanted each part on its own USB channel for mixing in a DAW. *declined: bandwidth; record a pass per part*
- [fm1_open #6](https://github.com/m-vave/fm1_open/issues/6) · 2026-10-19 · FM1 Open V13/V14 · Asked for eight USB input channels for a final mix on the computer. *declined: USB bandwidth*

### 1.22 Hold several songs for a set and move between them

**Implied need:** Players can't keep several finished songs on the device and step through them in a set without rebuilding or reloading.

**Recurs:** Frequent · 9 users · 17 threads · Felucca, Sloop, X0X, h1, LOOM-8, Clipper.  **Skiff:** Declined in Skiff: four projects and one shared pattern pool stay, for flash space ([Skiff #104](https://github.com/illuminus5/skiff/issues/104)).

- [Sloop #175](https://github.com/isod89/sloop-fm1/issues/175) · 2026-10-18 · Sloop 2.7.1 · Using Sloop as a backing band, the user rebuilds or reloads before each song; wants numbered song slots and a set list on the device. "rebuild or reload a song before I can play the next one" *declined on the device; editor playlist workaround*
- [Sloop #271](https://github.com/isod89/sloop-fm1/issues/271) · 2026-11-22 · Sloop 2.8.5 · Asks for a bank of 5-10 songs; a second user would give up sample memory for it. "I would gladly sacrifice any number of samples for this if necessary." *no reply*
- [Sloop3 #38](https://github.com/isod89/sloop3-fm1/issues/38) · 2026-11-26 · Sloop 3.4.x · One-line request for more than one song in Sloop 3. *open*
- [Elektronauts #516](https://www.elektronauts.com/t/m-vave-fm-1/252170/516) · 2026-10-23 · Sloop, Felucca, X0X · An add-on box is presented that keeps a song library, because the FM-1 holds one song and a firmware change erases it. *third-party hardware workaround*
- [h1 #84](https://github.com/jakehandy/h1/issues/84) · 2026-12-01 · h1 0.4.0 · Asked for at least 16 slots to save and switch patterns or songs on the device. "save and switch between multiple independent patterns or songs directly on the device" *open*
- [Sloop #154](https://github.com/isod89/sloop-fm1/issues/154) · 2026-10-16 · Sloop 2.7 · Four save slots can't carry a live set; asks for at least 64. "it is not possible to do a live set with 4 save slots" *no reply*
- [Clipper #68](https://github.com/isod89/clipper-fm1/issues/68) · 2026-11-30 · Clipper 1.3 · Says 32 or 64 sequences are the minimum for a live set. *open*
- [LOOM-8 #2](https://github.com/charlesvestal/fm1-loom/issues/2) · 2026-10-21 · LOOM-8 ~0.6 · Asked for 32 sequences so a live act could hold several four-part songs; the maintainer explained the existing patterns and scenes. "it would be possible to do live acts like tracks" *declined: storage and RAM*
- [fm1buddy #84](https://github.com/konsumer/fm1buddy/issues/84) · 2026-11-09 · Sloop · Asks a touchscreen companion box to store and load exported Sloop songs on its SD card, a song library outside the FM-1. *added*

### 1.23 Keep each song's sounds and setup with it

**Implied need:** Live players can't recall a song's sounds, effects and settings together, so they re-dial everything between songs.

**Recurs:** Recurring · 5 users · 7 threads · ChoralRoot, stock.  **Skiff:** Not raised in Skiff.

- [ChoralRoot #12](https://github.com/Quixotic7/ChoralRootFM1/issues/12) · 2026-10-13 · ChoralRoot 0.18-0.19 · Live singers want a song slot that recalls patches, effects, arp and scale settings and loops, instead of re-dialling between songs. "Is the musician expected to dial everything in each time?" *maintainer: settings recall exists; loops per project may not fit*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3144345) · 2026-10-24 · stock V16 · Stock V16 stores only one global multitimbral setup, so each song's voice assignment must be redone by hand. *open*
- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) · 2026-10-26 · stock V16 · Asks for storable Performances, each a set of voices and effects. "Each Performance is combination of voices and FX." *open*
- [M-VAVE forum topic 39](https://forum.m-vave.com/topic/39) · 2026-10-26 · stock V16 · Asks whether edited sounds can be recalled by Program Change from a master keyboard, to play live without touching the FM-1 between songs. "without operating the FM-1 between songs" *unknown*

### 1.24 Move one song on or off the device

**Implied need:** Users can't export or import a single song without restoring or overwriting a whole backup.

**Recurs:** Recurring · 4 users · 11 threads · Skiff, Felucca, LOOM-8, X0X, Hortator.  **Skiff:** Open in Skiff: no song or project export yet, kept as a request ([Skiff #48](https://github.com/illuminus5/skiff/issues/48)); only a full backup exists.

- [Felucca D#70](https://github.com/hugelton/Felucca/discussions/70) · 2026-10-06 · Felucca 1.0.2 · Wants to bring back one song from a file instead of re-importing a backup that overwrites everything. "bring back a song instead of having to reimport (and overwrite) everything else" *fixed in 1.6: per-slot export and import in the editor*
- [Felucca #34](https://github.com/hugelton/Felucca/issues/34#issuecomment-6000150167) · 2026-10-05 · Felucca 1.0 · The same request filed as an issue after the user needed one song back. *fixed in 1.6, editor only*
- [Skiff #48](https://github.com/illuminus5/skiff/issues/48) · 2026-10-24 · Skiff 1.4/2.0 · Wanted to export one song from an FM-1 and import it on an SMK-37 to keep working on a sketch. "sketch an idea when out and about, and work on it on the SMK" *kept as a request*
- [LOOM-8 #32](https://github.com/charlesvestal/fm1-loom/issues/32) · 2026-11-14 · LOOM-8 ~0.16 · Asked for an offline phone app to load and save songs, then built one. *closed after the user built an app*
- [Hortator #17](https://github.com/DeadActive/hortator/issues/17) · 2026-11-02 · Hortator ~0.26 · Asked whether projects can be exported to and imported from a computer. *closed without reply*

### 1.25 More project slots, kept apart from song sections

**Implied need:** Users can't keep several sketches or songs side by side, and some can't tell projects from song sections.

**Recurs:** Recurring · 4 users · 10 threads · Skiff, Felucca, Sloop, FoMni-1.  **Skiff:** Declined in Skiff: four projects and a shared 64-pattern pool are a flash limit; the maintainer suggests entry sounds and scenes for several sketches per project ([Skiff #104](https://github.com/illuminus5/skiff/issues/104)).

- [Skiff #104](https://github.com/illuminus5/skiff/issues/104) · 2026-11-04 · Skiff 2.2 · For a songwriting sketchbook, asked for 8-16 projects, a pattern pool per project, and import and export of single projects. "4 projects and shared patterns is the main workflow limitation" *declined: flash space*
- [Sloop #16](https://github.com/isod89/sloop-fm1/issues/16) · 2026-10-05 · Sloop ~2.2 · Projects 1-4 turned out to be song sections A-D, so each new song wipes the last; the manual was unclear about it. "every song requires you to wipe them basically, unless I'm missing something" *closed without comment*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3138447) · 2026-10-08 · Felucca · Asks whether Felucca can keep several projects side by side, which suggests the slots weren't discoverable. *no reply found*
- [FoMni #7](https://github.com/charlesvestal/fm1-fomni/issues/7) · 2026-11-13 · FoMni-1 · Asks for a list of saved sessions on the device, because one stored state made the user afraid to change anything. "inhibited me from changing things" *open*

### 1.26 Start a new song from a clean slate

**Implied need:** Users can't wipe the current song and its sounds, or delete a project slot, in one deliberate step.

**Recurs:** Recurring · 3 users · 3 threads · Skiff, Felucca.  **Skiff:** Addressed: since 1.2.1 SAVE › PROJECT has DELETE and NEW ([Skiff #6](https://github.com/illuminus5/skiff/issues/6)); 2.5 adds CLEAR SONG and CLEAR TRACKS, both undoable (README › Features).

- [Felucca #266](https://github.com/hugelton/Felucca/issues/266) · 2026-10-15 · Felucca 1.6.1 · There was no single step to reset steps, sounds, song and automation for a fresh start. "There is no way of clearing everything in one step" *fixed in 1.8.0: CLEAR ALL*
- [Skiff #6](https://github.com/illuminus5/skiff/issues/6) · 2026-10-16 · Skiff 1.2 · SAVE's project page had no way to erase a slot. "there is no way to completely erase a project slot" *fixed in 1.2.1: DELETE and NEW*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · Asked for a confirmed delete on SAVE › PROJECT as the project list fills up. *fixed in 1.6: ERASE*

### 1.27 Export a song as MIDI or into a DAW project

**Implied need:** Users who sketch on the FM-1 can't carry a song's parts into a DAW as MIDI.

**Recurs:** Occasional · 2 users · 5 threads · Skiff, Felucca.  **Skiff:** Open in Skiff: a MIDI file export from the editor, one track per Skiff track, is noted ([Skiff #63](https://github.com/illuminus5/skiff/issues/63)).

- [Skiff #63](https://github.com/illuminus5/skiff/issues/63) · 2026-10-26 · Skiff 2.0.1 · Uses Skiff as a sketchbook and wants the editor to export a song as MIDI. "I use Skiff as a sketchbook for rough ideas." *noted*
- [Virtual-FM-1 #1](https://github.com/jbschooley/Virtual-FM-1/issues/1) · 2026-10-11 · Felucca-based firmwares · A developer is building an export of Felucca-family projects to Ableton as per-track MIDI plus project data. *unknown*

### Pattern management for songs

### 1.28 Store several patterns and switch between them

**Implied need:** On some firmwares users can't keep more than one pattern or loop, or can't find how to save one.

**Recurs:** Recurring · 5 users · 7 threads · FMini-1, Melodee, Hortator, h1, Clipper.  **Skiff:** Not raised in Skiff: 64 patterns are shared by every project and kept without a save (README › Patterns, lists and the song).

- [FMini D#35](https://github.com/ruppert/fmini-1/discussions/35) · 2026-11-21 · FMini-1 2.6.x · FMini-1 has one sequence per preset; asks for several patterns switched on the fly at the end of the current one. "Switch between patterns on the fly without stopping playback or changing presets." *no reply*
- [FMini #1](https://github.com/ruppert/fmini-1/issues/1) · 2026-11-03 · FMini-1 2.x · Two users ask to save several sequences in a bank. *open*
- [sequencer.de](https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/post-3145258) · 2026-10-25 · Hortator · Likes the drum firmware but wants several patterns per bank to switch between. *unknown*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 · Notes the looper firmware can't duplicate or save a loop. "No way to duplicate the loop ? No loop save ?" *H1 0.4.0 added song parts; saving not shown*
- [Clipper #49](https://github.com/isod89/clipper-fm1/issues/49) · 2026-11-02 · Clipper 1.3 · Wants to save a sequence together with its patch, or any sequence at all, and isn't sure the feature exists. "Or am I blind and I just couldn't find it?" *open*

### 1.29 Keep track of patterns in the pool

**Implied need:** Users building songs can't tell which pattern is which: copies get far-off numbers, tiles don't show their track, and bulk clean-up is missing.

**Recurs:** Recurring · 4 users · 4 threads · Skiff.  **Skiff:** Partly addressed: since 2.0 a copy takes the first free number after its original ([Skiff #34](https://github.com/illuminus5/skiff/issues/34)) and the pool has CLEAR, EMPTY and UNUSED ([Skiff #46](https://github.com/illuminus5/skiff/issues/46)); there is no group select or clear-all, and tiles carry no track colour ([Skiff #164](https://github.com/illuminus5/skiff/issues/164), no reply).

- [Skiff #34](https://github.com/illuminus5/skiff/issues/34) · 2026-10-21 · Skiff 1.4 · A copied pattern got a far-off number, so copies were hard to remember; asked for numbering next to the original. "way more natural to remember pattern 06 as a copy of pattern 05" *changed in 2.0: first free number after the original*
- [Skiff #46](https://github.com/illuminus5/skiff/issues/46) · 2026-10-24 · Skiff 1.4 · Asked for pool actions shown only where they apply: purge, new, group select and a confirmed clear-all. "CLR ALL - sometimes you just need to wipe it all." *partly in 2.0: CLEAR, EMPTY, UNUSED*
- [Skiff #164](https://github.com/illuminus5/skiff/issues/164) · 2026-11-25 · Skiff 2.7 · Pool tiles on the unit and in the editor have no track colour, so you can't tell whose pattern is whose. "making it impossible to tell visually which ones correspond to which tracks" *no reply*

## 2. Pattern management (outside songs)

### 2.1 Whole-pattern transforms: duplicate, shift, rotate, insert a step

**Implied need:** Users can't reshape a whole pattern (duplicate into a longer one, move the downbeat, shift the rest) without editing step by step.

**Recurs:** Frequent · 6 users · 9 threads · Felucca, Sloop, X0X, Hortator.  **Skiff:** Not raised in Skiff: SEQ TOOLS (hold SEQ) has REVERSE, SHIFT, DOUBLE and HALF, and NOTES copies and pastes a selection (README › Features).

- [Felucca D#85](https://github.com/hugelton/Felucca/discussions/85) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Wants one-press operations on a whole pattern: reverse, shift, duplicate, copy to another pattern, halve, double, clear. "transform, duplicate or reset an entire pattern without having to edit every step manually" *mostly fixed in 1.6 SEQ TOOLS*
- [Sloop #252](https://github.com/isod89/sloop-fm1/issues/252) · 2026-11-08 · Sloop 2.8.5 · Lengthening a 16-step part to build a variation leaves the new steps empty; wants them filled with a copy. "This is absolutely something that's needed." *no reply*
- [X0X #42](https://github.com/charlesvestal/fm1-x0x/issues/42) · 2026-11-03 · X0X 1.1/1.2 · Wanted to rotate a 303 pattern against the drums. *done in a fork; PR welcome*
- [Sloop3 #29](https://github.com/isod89/sloop3-fm1/issues/29) · 2026-11-23 · Sloop 3.4.0 · After a free jam the downbeat often sits mid-pattern; asks to set a new 1 or rotate by step or bar. *open*
- [Sloop #231](https://github.com/isod89/sloop-fm1/issues/231) · 2026-10-30 · Sloop ~2.8.4 · Plays the right notes at the wrong time; wants to insert or delete a step and shift the rest of the sequence. "i'm ok at playing the right notes, but not necessarily at the right time" *open*

### 2.2 Clear a track, pattern or automation quickly

**Implied need:** Users trying ideas can't wipe a track, a pattern or its automation in one quick, undoable action.

**Recurs:** Frequent · 6 users · 9 threads · Skiff, Felucca, Hortator, X0X, Melodee.  **Skiff:** Open in Skiff: one-press clears ([Skiff #144](https://github.com/illuminus5/skiff/issues/144)) and holding REC to erase ([Skiff #153](https://github.com/illuminus5/skiff/issues/153)) are noted for a later version; today SHIFT + REC, then F3 held, clears the track (README › Controls).

- [Felucca D#108](https://github.com/hugelton/Felucca/discussions/108) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Misses a quick way to clear the sequence when trying ideas. "a quick way to clear a sequence can be useful" *fixed in 1.0.4*
- [Hortator #21](https://github.com/DeadActive/hortator/issues/21) · 2026-11-03 · Hortator ~0.26 · Asked to clear one track or the whole sequence, and to shift either in time after recording without a click. *open*
- [Skiff #144](https://github.com/illuminus5/skiff/issues/144) · 2026-11-16 · Skiff 2.6 · Clearing automation or a pattern takes several pages and confirmations, only while stopped; asked for single presses under SEQ, undoable. "Clearing today is clunky and asks for a lot of confirmation." *noted for a later version*
- [Skiff #153](https://github.com/illuminus5/skiff/issues/153) · 2026-11-17 · Skiff 2.7 · Asked for holding REC to erase a recording, as in Sloop, instead of a two-key combination. "easy and quick recording erase" *noted for a later version*
- [Melodee #25](https://github.com/keremimo/melodee/issues/25) · 2026-10-10 · Melodee 1.1 · Asked for Sloop's hold-to-erase of a track's sequence; it already existed under another gesture. *exists: hold EDIT with REC on*

## 3. Saving, projects and undo

### 3.1 Pick up where you left off after power-off

**Implied need:** Users can't switch off and come back to the same session without saving by hand.

**Recurs:** Recurring · 3 users · 4 threads · Felucca, ChoralRoot, InfeKt.  **Skiff:** Addressed: RESTORE LAST is on by default (DESIGN.md rule 8, citing [Felucca D#130](https://github.com/hugelton/Felucca/discussions/130)), and since 2.0 the session is saved 2 s after the last change ([Skiff #51](https://github.com/illuminus5/skiff/issues/51)).

- [Felucca D#130](https://github.com/hugelton/Felucca/discussions/130) · 2026-10-07 · Felucca 1.0.5 · Wants to power on and continue where he left off without saving or loading, as Sloop does. "continue exactly where I left off, without having to manually save/load anything" *fixed in 1.1.5: autosave and RESTORE LAST*
- [ChoralRoot #80](https://github.com/Quixotic7/ChoralRootFM1/issues/80) · 2026-11-30 · ChoralRoot 0.46 · A fork adds autosave once playing stops, plus a restore point to revert to. "Autosave and a restore point." *offered upstream as opt-in*
- [InfeKt #6](https://github.com/j0kerpack/InfeKt-FM1/issues/6) · 2026-11-24 · InfeKt 1.19.8 · After power-on the last session had to be loaded by hand from a menu; asks for an option to restore it. *added in 1.19.12*

### 3.2 A safer confirmation before resetting sounds

**Implied need:** Users can reset sounds too easily by accident.

**Recurs:** Single · 1 user · 2 threads · h1.  **Skiff:** Not raised in Skiff: destructive actions ask first with CANCEL as the default, with undo where possible (DESIGN.md rule 7).

- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Asked for a safer way to reset sounds, such as pressing SAVE again to confirm. *open*

### 3.3 Bring work from an older version

**Implied need:** Users upgrading to a new major version can't get their old songs across.

**Recurs:** Single · 1 user · 1 thread · Sloop.  **Skiff:** Not raised in Skiff: the installer takes a backup first, and the editor's Restore converts older backups (README › Install).

- [Sloop3 #20](https://github.com/isod89/sloop3-fm1/issues/20) · 2026-11-19 · Sloop 3.4.0 · Needs tracks from Sloop 2.8 backups in Sloop 3 and asks for an import path. "I need some tracks from my old backups" *open*

## 4. Navigation and control mapping

### 4.1 Give the SELECT encoder a better job than tempo

**Implied need:** Users find a whole encoder spent on tempo, which rarely changes, while paging takes repeated button presses.

**Recurs:** Frequent · 9 users · 12 threads · Skiff, Felucca.  **Skiff:** Partly addressed: SELECT turns pages and tempo changes only with GLO held (DESIGN.md rule 3, citing [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) and [Felucca D#128](https://github.com/hugelton/Felucca/discussions/128)); a job for SELECT on HOME with BPM locked is noted ([Skiff #157](https://github.com/illuminus5/skiff/issues/157)).

- [Felucca D#79](https://github.com/hugelton/Felucca/discussions/79) · 2026-10-05 · Felucca 1.0.1 · Wants SELECT to step through pages again, as on the stock firmware, with tempo left on the global page. *shipped as an option in 1.6*
- [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Tempo rarely changes, so SELECT should become a general navigation and editing control. "maybe SELECT could become a more general navigation/editing control" *fixed in 1.6: SELECT = BPM, PAGE, MODW or VEL*
- [Felucca D#188](https://github.com/hugelton/Felucca/discussions/188) · 2026-10-09 · Felucca 1.4-1.5 · Paging with SELECT would beat pressing buttons repeatedly; one user objected to the bloat. "this would be a faster way than clicking the buttons multiple times" *fixed in 1.6*
- [Felucca D#263](https://github.com/hugelton/Felucca/discussions/263) · 2026-10-14 · Felucca 1.6 · Asked again for SELECT paging; the setting already existed and the user had missed it. "I hadn't noticed the instructions for doing that." *already in 1.6*
- [Felucca #44](https://github.com/hugelton/Felucca/issues/44) · 2026-10-05 · Felucca 1.0.1 · SEQ had grown to six pages; wanted SELECT to travel pages and a double-click to keep a layer open. "sequencer has gotten quite lengthy now with 6 pages" *partly: FX LATCH in 1.0.2; SELECT option later*
- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · Use SELECT to pick the modulation slot so KNOB 1 is freed. *open*
- [Skiff #157](https://github.com/illuminus5/skiff/issues/157) · 2026-11-18 · Skiff 2.7 · With BPM locked, SELECT has no job on HOME; suggests it scroll the selected track's sound pages. *noted for a later version*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Suggests SELECT for ratchet and tempo behind GLO, since tempo rarely changes in a project. *changed in 1.4: BPM LOCK*
- [Felucca D#84](https://github.com/hugelton/Felucca/discussions/84) · 2026-10-10 · Felucca 1.5.1 · Wants SELECT as an expressive control for velocity or mod wheel. *fixed in 1.6: MODW and VEL*

### 4.2 Reach sound parameters with less paging and scrolling

**Implied need:** Users spend presses and scrolling to reach a parameter, an FM operator or a drum lane's settings, or can't find settings that are on an unexpected page.

**Recurs:** Frequent · 8 users · 16 threads · Skiff, Felucca, Sloop, Melodee, Optimist, InfeKt.  **Skiff:** Open in Skiff: picking drum lanes from the keys is noted ([Skiff #87](https://github.com/illuminus5/skiff/issues/87)); FM6 patches are edited in full on the unit (README › FM6 from scratch).

- [Melodee D#23](https://github.com/keremimo/melodee/discussions/23) · 2026-10-10 · Melodee 1.0 · LFO and ENV need too much scrolling; suggests two rows of settings switched by a selector. "reduce the amount of scrolling through submenus" *unknown*
- [Felucca D#76](https://github.com/hugelton/Felucca/discussions/76) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Wants to jump straight to an FM6 operator and its pages rather than cycling every screen. "without having to click cycle through all the screens" *fixed in 1.4*
- [Felucca #49](https://github.com/hugelton/Felucca/issues/49) · 2026-10-05 · Felucca 1.0.x · FM6 operators could only be edited in the web editor; liked the stock firmware's operator row. "a pretty cool and fast solution to this" *by 1.8 KNOB 1 picks the operator*
- [Skiff #87](https://github.com/illuminus5/skiff/issues/87) · 2026-11-01 · Skiff 2.1.1 · If the drum lane were picked from the keys, LEVEL, TUNE, DECAY and PAN would fit on one page. "So it would fit into one page instead of two." *noted*
- [Sloop #86](https://github.com/isod89/sloop-fm1/issues/86) · 2026-10-09 · Sloop ~2.5 · EDIT pages show every parameter twice; proposes a 4x4 overview, with the large view only while a knob turns. "they now show every parameter twice" *closed without comment*
- [Sloop #295](https://github.com/isod89/sloop-fm1/issues/295) · 2026-12-01 · Sloop 2.8.5 · FX settings pages don't follow the slider order, and chorus settings sit on the reverb page, so they seemed missing. "This made me think the chorus settings were missing." *open*
- [Optimist #129](https://github.com/w0ts/optimist/issues/129) · 2026-10-30 · Optimist 0.2 · Six LFO parameters don't fit four knobs; asks how to expose them all. "LFO deal with 6 parameters but we only have 4 knobs" *fixed: two pages*
- [Felucca D#223](https://github.com/hugelton/Felucca/discussions/223) · 2026-10-10 · Felucca 1.5.1 · Picking a parameter from a long list is hard; a grouped full-screen list would also show full names. "would be easier to find what youre looking for" *no reply*
- [InfeKt #8](https://github.com/j0kerpack/InfeKt-FM1/issues/8) · 2026-12-01 · InfeKt 1.19.43 · A tester asks for K4 to scroll or toggle a menu's options while SELECT picks the item, so both hands share the navigation. *open*

### 4.3 Faster knob travel and a quick reset to default

**Implied need:** Users can't sweep a wide value quickly or snap a parameter back to its default while playing.

**Recurs:** Recurring · 5 users · 5 threads · Felucca, Sloop, X0X.  **Skiff:** Not raised in Skiff: KNOB ACCEL moves 2 to 8 steps a click on wide values (README › Menu).

- [Felucca #52](https://github.com/hugelton/Felucca/issues/52) · 2026-10-05 · Felucca 1.0 · Turning faster didn't move values faster, so wide sweeps were slow. "the values don’t changed faster when the turning of the knob is sped up" *changed in 1.0.2: KNOB ACCEL*
- [Felucca #126](https://github.com/hugelton/Felucca/issues/126#issuecomment-6054035666) · 2026-10-08 · Felucca 1.1.5.02 · Acceleration still felt too slow for cutoff and envelopes; suggested selectable speeds. "the acceraleration is still not enough for some parameters" *no reply*
- [Felucca D#205](https://github.com/hugelton/Felucca/discussions/205) · 2026-10-09 · Felucca 1.4-1.5 · Hold OCT- and turn an encoder to reset its value. *built, then removed: it clashed with the octave key*
- [X0X #19](https://github.com/charlesvestal/fm1-x0x/issues/19) · 2026-10-13 · X0X 1.0.7 · Asked for a way to snap a parameter back to its default. *fixed in 1.0.8: hold ENV and turn*
- [Sloop #77](https://github.com/isod89/sloop-fm1/issues/77) · 2026-10-08 · Sloop ~2.4 · When performing with the filter, wants a shortcut to snap a value back to default. "it would be helpful to have a shortcut to quickly reset the value." *maintainer: in 2.8*

### 4.4 The same knob for the same job on every screen

**Implied need:** Users have to relearn which knob moves the cursor or the selection on each screen, and some knobs duplicate each other.

**Recurs:** Recurring · 4 users · 11 threads · Skiff, Felucca.  **Skiff:** Partly addressed: each encoder has one job everywhere (DESIGN.md rule 3, citing [Felucca D#128](https://github.com/hugelton/Felucca/discussions/128)), yet a user still finds the navigation knobs change by screen ([Skiff #152](https://github.com/illuminus5/skiff/issues/152), noted).

- [Felucca D#128](https://github.com/hugelton/Felucca/discussions/128) · 2026-10-07 · Felucca 1.0.5 · PRESETS and KNOB 1 both move the step cursor on SEQ; proposes one SEQ editor where SELECT picks a parameter bank. "There is also some duplicated navigation in the current SEQ UI" *folded into the 1.4 page reduction*
- [Felucca D#92](https://github.com/hugelton/Felucca/discussions/92) · 2026-10-06 · Felucca 1.0.2-1.0.3 · PRESETS did nothing on SEQ; wants it to move the step cursor with the left hand. "Presets dont do anything in seq" *fixed in 1.0.4*
- [Skiff #152](https://github.com/illuminus5/skiff/issues/152) · 2026-11-17 · Skiff 2.7 · Moving around uses SELECT, PRESETS, ALGORITHM or KNOB 1 depending on the screen; asks for the same two knobs everywhere. "up / down & left / right should always be the same two knobs" *noted*
- [Elektronauts #473](https://www.elektronauts.com/t/m-vave-fm-1/252170/473) · 2026-10-21 · several firmwares · Hopes developers unify button and knob roles across firmwares and make the tiny screen readable. "many look gorgeous and slick but are unreadable"

### 4.5 Guard against knob bumps that change tempo or throw away a sound

**Implied need:** A stray turn of SELECT or PRESETS changes the tempo or replaces an edited sound, and users don't always know how to get it back.

**Recurs:** Recurring · 4 users · 4 threads · Skiff, Felucca.  **Skiff:** Partly addressed: tempo changes only with GLO held (DESIGN.md rule 3, citing [Felucca #58](https://github.com/hugelton/Felucca/issues/58)); a PRESETS lock is noted ([Skiff #152](https://github.com/illuminus5/skiff/issues/152)), and SAVE held undoes a sound change ([Skiff #62](https://github.com/illuminus5/skiff/issues/62)).

- [Felucca #58](https://github.com/hugelton/Felucca/issues/58) · 2026-10-05 · Felucca 1.0.x · SELECT changed tempo on normal pages, so it got bumped by accident; suggested a modifier. "It’s quite easy to accidentally turn the SELECT knob and change the tempo" *fixed in 1.0.2: BPM LOCK*
- [Skiff #62](https://github.com/illuminus5/skiff/issues/62) · 2026-10-26 · Skiff 2.0.1 · PRESETS picks the operator on FM6 pages but changes the preset elsewhere, discarding an edited sound. "can accidentally change the preset and discard the currently edited sound" *noted; tip: hold SAVE to undo*
- [Skiff #152](https://github.com/illuminus5/skiff/issues/152) · 2026-11-17 · Skiff 2.7 · While working on a song, PRESETS changes the sound too easily; wants a lock or a second press. "when I work on a song, changing instruments is too easy." *noted*

### 4.6 Press a page button again to reach its next page

**Implied need:** Users playing one-handed can't step through a module's pages with the button they just pressed.

**Recurs:** Recurring · 3 users · 4 threads · LOOM-8, h1, ChoralRoot.  **Skiff:** Not raised in Skiff: tapping a page button again, or turning SELECT, gives the next page (README › Controls).

- [LOOM-8 #44](https://github.com/charlesvestal/fm1-loom/issues/44) · 2026-11-25 · LOOM-8 0.18 · Wanted repeated presses of FX, ENV, LFO or EDIT to step pages; another user preferred the current behaviour. "filter is 2 clicks of env away rather than click and turn" *declined: a press returns to the first page*
- [LOOM-8 #50](https://github.com/charlesvestal/fm1-loom/issues/50) · 2026-12-01 · LOOM-8 0.20 · Reaching the filter page takes ENV, then SELECT, then the knobs, which is fiddly one-handed while playing. "It's just a bit fiddly playing with one hand" *open*
- [ChoralRoot #5](https://github.com/Quixotic7/ChoralRootFM1/issues/5) · 2026-10-13 · ChoralRoot 0.18 · A second EDIT press exits to HOME; asks that it step through the EDIT pages instead. "Please change it so Edit steps through the different Edit pages." *open: might consider*

### 4.7 Set time values in musical note lengths

**Implied need:** Users turn a knob many times to land on a time that fits the tempo.

**Recurs:** Occasional · 2 users · 5 threads · Felucca, Sloop, LOOM-8.  **Skiff:** Not raised in Skiff: envelopes take milliseconds or note values (ENV SYNC), and LFO 2 syncs to the tempo (README › Features).

- [Felucca D#175](https://github.com/hugelton/Felucca/discussions/175) · 2026-10-08 · Felucca 1.1.5 · Envelope, delay and reverb times should step through note values, not milliseconds. *fixed for envelopes in 1.5*
- [Sloop #75](https://github.com/isod89/sloop-fm1/issues/75) · 2026-10-08 · Sloop ~2.4 · The same request: time values take too many turns to land on a useful timing. *closed without comment*
- [LOOM-8 #10](https://github.com/charlesvestal/fm1-loom/issues/10) · 2026-10-28 · LOOM-8 ~0.8 · Asked for delay time shown as note values, with dotted values too. "rather than just raw numbers or milliseconds" *fixed in 0.16*

## 5. Modifiers and shortcuts

### 5.1 Latch a hold-only layer so both hands are free

**Implied need:** Holding a layer button ties up a hand while the other turns knobs or plays keys.

**Recurs:** Frequent · 8 users · 11 threads · Skiff, Felucca, Sloop.  **Skiff:** Partly addressed: SHIFT + a layer button, or the button held and then HOME, locks a layer (1.2.1, [Skiff #13](https://github.com/illuminus5/skiff/issues/13); DESIGN.md rule 4 cites [Felucca D#83](https://github.com/hugelton/Felucca/discussions/83) and [Sloop #1](https://github.com/isod89/sloop-fm1/issues/1)); keeping FX open after a hold is noted ([Skiff #143](https://github.com/illuminus5/skiff/issues/143)).

- [Felucca D#83](https://github.com/hugelton/Felucca/discussions/83) · 2026-10-06 · Felucca 1.0.2 · Holding FX, SCL, ENV or LFO is tiring in long sessions; proposes a double-press to lock a layer. "a layer could be latched/locked instead" *fixed in 1.0.3*
- [Sloop #1](https://github.com/isod89/sloop-fm1/issues/1) · 2026-10-05 · Sloop ~2.2 · Holding an overlay button while turning knobs or playing keys is hard; proposes tapping HOME to lock it. "difficult to hold down the key and then also try and use the knobs" *accepted for the next update*
- [YouTube](https://www.youtube.com/watch?v=wkTwWGTxmf4) · 2026-10-04 · Sloop 2.2 · A tour of Sloop 2.2 shows the new hold-and-tap-HOME lock, credited to viewer comments. "both hands free (it came from your comments)" *changed in Sloop 2.2*
- [Skiff #13](https://github.com/illuminus5/skiff/issues/13) · 2026-10-16 · Skiff 1.2 · Locking needed HOME and then the layer button; holding the layer first and then pressing HOME felt more natural. "Seems more intuitive that way." *fixed in 1.2.1*
- [Skiff #42](https://github.com/illuminus5/skiff/issues/42) · 2026-10-23 · Skiff 1.4 · Asked for a double-tap latch, not knowing HOME + button already locks; another user asked to keep it optional. "didn't know there was already a way to hold the layer" *closed by the reporter*
- [Skiff #143](https://github.com/illuminus5/skiff/issues/143) · 2026-11-16 · Skiff 2.6 · Performing on FX ties up a finger holding it; asked for FX to stay open after a hold, closed with HOME. "today one finger is busy holding FX the whole time" *noted for a later version*

### 5.2 One consistent SHIFT, and a map of the shortcuts

**Implied need:** Second functions are reached in different ways on different buttons, and users can't see which shortcuts a page offers.

**Recurs:** Recurring · 3 users · 10 threads · Felucca, Jiant.  **Skiff:** Addressed: HOME held is SHIFT, and its map shows what every control does on the page (DESIGN.md rule 4; README › Controls).

- [Felucca D#71](https://github.com/hugelton/Felucca/discussions/71) · 2026-10-05 · Felucca 1.0.x · Holding HOME plus a button could open that button's second layer, one consistent route to second functions. "instead of accidentally switching screens or pages" *open: HOME-hold already opens the menu*
- [Felucca #59](https://github.com/hugelton/Felucca/issues/59) · 2026-10-05 · Felucca 1.0.x · The same proposal filed as an issue. *looked at for 1.1; closed*
- [Felucca D#156](https://github.com/hugelton/Felucca/discussions/156) · 2026-10-08 · Felucca 1.1.5 · Wants to hold a button to see all shortcuts on a page, plus a master SHIFT with a lock. "it would be nice to hold a button to see all the shortcuts" *changed: layer maps and HELP hints; SHIFT declined*
- [Elektronauts #984](https://www.elektronauts.com/t/m-vave-fm-1/252170/984) · 2026-11-11 · Jiant · Praises a firmware where holding a button shows options picked from the keys, as a way around menu diving.
- [Elektronauts #651](https://www.elektronauts.com/t/m-vave-fm-1/252170/651) · 2026-10-29 · Jiant · Finds some button choices odd and wants dedicated Shift, Duplicate and Clear. "Some of the button choices don't make that much sense"

### 5.3 Layers that wait before they pop up

**Implied need:** Hold layers appear on presses meant as taps.

**Recurs:** Single · 1 user · 3 threads · Sloop.  **Skiff:** Addressed: MENU › CONTROL › HOLD sets the hold time, and a tap never flashes a layer (DESIGN.md rule 4, citing [Sloop #46](https://github.com/isod89/sloop-fm1/issues/46)).

- [Sloop #94](https://github.com/isod89/sloop-fm1/issues/94) · 2026-10-10 · Sloop ~2.5 · FX, SEL, EDIT and GLO hold layers appear too quickly; asks for a hold-time setting. "FX, SEL, EDIT, GLO hold layer show to quickly." *closed without comment*

## 6. Sequencer editing

### 6.1 Note lengths, ties and overlapping notes

**Implied need:** Users can't enter or keep long notes, ties and overlapping notes without placing ties step by step.

**Recurs:** Frequent · 9 users · 10 threads · Skiff, Felucca, FMini-1, X0X, FM1 Open.  **Skiff:** Addressed: since 2.0 every note has its own length and notes can overlap ([Skiff #25](https://github.com/illuminus5/skiff/issues/25)), set while entering by holding keys and turning PRESETS ([Skiff #31](https://github.com/illuminus5/skiff/issues/31)).

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Wants a per-step gate for longer or shorter notes without changing timing. *not mentioned in the reply*
- [Felucca D#178](https://github.com/hugelton/Felucca/discussions/178) · 2026-10-08 · Felucca 1.1.5 · Wants to stretch a note across a bar without adding TIE steps by hand. "without having to manually add TIE steps" *fixed in 1.5: K3 LEN*
- [Skiff #25](https://github.com/illuminus5/skiff/issues/25) · 2026-10-19 · Skiff 1.3.3 · Two notes couldn't sustain while a third retriggered, and splitting them across tracks loses the shared sound. *fixed in 2.0: per-note lengths*
- [Skiff #31](https://github.com/illuminus5/skiff/issues/31) · 2026-10-21 · Skiff 1.4 · Long notes in the piano roll meant placing ties step by step; proposed holding keys and turning PRESETS. "quick entry of long notes in the piano roll" *fixed in 2.0*
- [FMini D#16](https://github.com/ruppert/fmini-1/discussions/16) · 2026-11-02 · FMini-1 1.8-2.6 · Users couldn't enter rests and ask for ties, glide and some way to make longer notes. "some other way of making longer notes in the sequencer" *rests fixed in 2.1; ties open*
- [X0X #39](https://github.com/charlesvestal/fm1-x0x/issues/39) · 2026-11-01 · X0X 1.2.0 · Live recording wrote every note one step long and dropped slides. *fixed for the next release*

### 6.2 Count-in, metronome and beat indicator

**Implied need:** Users can't record in time without a click, a count-in or a visible beat.

**Recurs:** Frequent · 6 users · 7 threads · Felucca, Sloop.  **Skiff:** Not raised in Skiff: CLICK and a COUNT-IN of 1 or 2 bars are in MENU › AUDIO (README › Menu).

- [Felucca D#131](https://github.com/hugelton/Felucca/discussions/131) · 2026-10-07 · Felucca 1.0.5 · The maintainer's own wish: a click while recording and a one- or two-bar count-in. "much easier with a click to play along to" *fixed in 1.1.5*
- [Felucca D#136](https://github.com/hugelton/Felucca/discussions/136) · 2026-10-07 · Felucca 1.0.5 · Asks for a count-in from stop and a metronome. *see D#131*
- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Wants PLAY to pulse with the beat and a simple metronome. *changed: beat LED, then a metronome in 1.1.5*
- [Sloop #22](https://github.com/isod89/sloop-fm1/issues/22), [Sloop #25](https://github.com/isod89/sloop-fm1/issues/25) · 2026-10-06 · Sloop ~2.3 · Two users asked for a count-in metronome, more tracks and per-sound drum controls. *closed without comment*
- [Sloop #191](https://github.com/isod89/sloop-fm1/issues/191) · 2026-10-21 · Sloop 2.8 · Wants the click in other time signatures. "I need more metronome time sig options." *open*

### 6.3 Record knob moves and lock parameters per step

**Implied need:** Users can't store parameter changes per step or capture knob moves into the sequence.

**Recurs:** Recurring · 5 users · 9 threads · Felucca, Sloop, Hortator, FMini-1.  **Skiff:** Not raised in Skiff: knob moves and parameter locks (hold a step, turn a knob), 64 records, edited on SEQ › AUTOMATION (README › At a glance).

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Asked for per-step parameter values and a mode that records knob turns while playing. *motion recording by 1.0.2; locks later*
- [Felucca D#75](https://github.com/hugelton/Felucca/discussions/75) · 2026-10-05 · Felucca 1.0.x · Wants per-step changes to filter, pitch and effects, built on motion recording. *fixed in 1.1.5*
- [Felucca #53](https://github.com/hugelton/Felucca/issues/53) · 2026-10-05 · Felucca 1.0.x · The same request filed as an issue. "store parameter changes per step" *planned for 1.1; closed*
- [Hortator #4](https://github.com/DeadActive/hortator/issues/4) · 2026-10-15 · Hortator ~0.22 · Asked for per-step parameter locks. *fixed in 0.24.0*
- [Sloop #47](https://github.com/isod89/sloop-fm1/issues/47), [Sloop #104](https://github.com/isod89/sloop-fm1/issues/104) · 2026-10-07 · Sloop ~2.3 / 2.6 · Both users want filter, effect and sound changes recorded into the sequence. *one closed, one open*
- [Felucca D#306](https://github.com/hugelton/Felucca/discussions/306) · 2026-10-30 · Felucca 1.6.1+ · Wants knob turns on any screen, such as LFO mode over a held chord, saved into the sequence. "hold one chord, twist the LFO mode, and save that as a sequence" *no reply*
- [FMini D#10](https://github.com/ruppert/fmini-1/discussions/10) · 2026-10-31 · FMini-1 1.8 · The same wish on FMini-1. *declined*

### 6.4 Ratchets, nudges, chance and slower steps

**Implied need:** Users can't add per-step variation such as ratchets, timing nudges or chance, or slow steps down for drones.

**Recurs:** Recurring · 5 users · 9 threads · Felucca, Sloop.  **Skiff:** Not raised in Skiff: FEEL sets CHANCE (with trig conditions), RATCHET and NUDGE per step, and a step can last up to 4 bars (README › At a glance).

- [Felucca D#77](https://github.com/hugelton/Felucca/discussions/77) · 2026-10-05 · Felucca 1.0.x · Wants ratchets and a way to move notes in time. *ratchets in 1.0.5; nudge in 1.4*
- [Felucca #47](https://github.com/hugelton/Felucca/issues/47) · 2026-10-05 · Felucca 1.0.x · The same request filed as an issue. "ability to ratchet the notes as well as move them around in the sequencer" *on the list for 1.1*
- [Sloop #30](https://github.com/isod89/sloop-fm1/issues/30), [Sloop #225](https://github.com/isod89/sloop-fm1/issues/225) · 2026-10-06 · Sloop ~2.3 / 2.8.1 · Two users want per-step chance so loops vary. "it lacks probablity that would make each pattern alive instantly" *open*
- [Sloop #59](https://github.com/isod89/sloop-fm1/issues/59), [Sloop #67](https://github.com/isod89/sloop-fm1/issues/67) · 2026-10-07 · Sloop ~2.3-2.4 · Asked for note nudging and a piano roll in the editor. *piano roll contributed in #63*
- [Felucca #21](https://github.com/hugelton/Felucca/issues/21) · 2026-10-04 · Felucca 0.9 · DIV stopped at 1/4, too fast for drones; asked for slower values. *fixed in 1.0*

### 6.5 Record freely: unquantized takes and found tempo

**Implied need:** Users can't play freely and keep their timing, or have the unit find the loop's tempo and length afterwards.

**Recurs:** Recurring · 5 users · 8 threads · Skiff, Felucca, Sloop, h1, Melodee.  **Skiff:** Addressed: 2.5 FREE TAKE finds the tempo, the length and the first beat (README › Features; not linked to [Skiff #26](https://github.com/illuminus5/skiff/issues/26)), and FEEL keeps where you played (README › At a glance).

- [Felucca D#162](https://github.com/hugelton/Felucca/discussions/162) · 2026-10-08 · Felucca 1.1.5 then 1.4 · Asked for unquantized recording; after nudge arrived, fast strums still land on one step. "its notes will most likely fall all on the same step" *fixed in 1.4; per-note nudge open*
- [Skiff #26](https://github.com/illuminus5/skiff/issues/26) · 2026-10-19 · Skiff 1.3.3 · Wanted to play without a click and have the unit find tempo and loop length. "play freely without a click" *no reply; 2.5 added FREE TAKE*
- [Sloop #7](https://github.com/isod89/sloop-fm1/issues/7) · 2026-10-05 · Sloop ~2.2 · Press record, play freely with exact timing, stop and save, without setting up a sequence first. "capture everything they play in realtime" *partly exists; a capture is planned*
- [Sloop #121](https://github.com/isod89/sloop-fm1/issues/121) · 2026-10-12 · Sloop 2.6 · Everything snaps to the grid, so natural swing can't be recorded. *QUANT off planned*
- [Elektronauts #1127](https://www.elektronauts.com/t/m-vave-fm-1/252170/1127) · 2026-11-19 · h1 · The looper firmware applies its grid to every note; would like a quantize setting. "Would be nice to have a quantize setting."
- [Melodee #65](https://github.com/keremimo/melodee/issues/65) · 2026-10-17 · Melodee 1.4 · MIDI capture needs the loop length and tempo guessed from free playing. "Midi capture is not particularly of use without it." *changed in nightly*

### 6.6 Drum lanes in more detail

**Implied need:** Users can't sequence a drum track's lanes, variant hits or slices with the detail they need.

**Recurs:** Recurring · 5 users · 8 threads · Skiff, Felucca, LOOM-8, h1, X0X.  **Skiff:** Open in Skiff: placing alternative drum hits by hand is kept as a request ([Skiff #56](https://github.com/illuminus5/skiff/issues/56)).

- [LOOM-8 #34](https://github.com/charlesvestal/fm1-loom/issues/34) · 2026-11-16 · LOOM-8 0.16 · Wanted each drum lane to have its own length; a jump trick moved all lanes together. "all lanes are jumped at the same step regardless of drum track" *declined: use another track*
- [Skiff #56](https://github.com/illuminus5/skiff/issues/56) · 2026-10-25 · Skiff 2.0.1 · The grid's keys place only each lane's main hit, so variant hits can only be recorded. "The only way to have them in is by recording them." *kept as a request*
- [Felucca D#225](https://github.com/hugelton/Felucca/discussions/225) · 2026-10-10 · Felucca 1.5.1 · Wants a user sample set sequenced on the drum grid, as a cheap route to custom kits. *no reply*
- [X0X #36](https://github.com/charlesvestal/fm1-x0x/issues/36) · 2026-10-25 · X0X 1.1 · After hours with the manual, couldn't make the break track play chosen slices at chosen steps. "I can play it live, but can’t find the way to record it." *declined*
- [h1 #49](https://github.com/jakehandy/h1/issues/49) · 2026-11-20 · h1 0.2.2 · Asked for a drum grid, chance per note, chords, more scales and a wider range. *not addressed*

### 6.7 Generators and controlled variation

**Implied need:** Users who find entering notes hard, or want variations, can't generate material that stays editable.

**Recurs:** Recurring · 4 users · 8 threads · Felucca, LOOM-8, Hortator.  **Skiff:** Not raised in Skiff: SEQ TOOLS has RANDOM, COOK and EUCLID (README › Features).

- [Felucca #54](https://github.com/hugelton/Felucca/issues/54) · 2026-10-05 · Felucca 1.0.x · Asked for quick musical variations of a pattern within set ranges rather than pure randomness. "mutate this pattern" *on the list for 1.1; closed*
- [Felucca D#74](https://github.com/hugelton/Felucca/discussions/74) · 2026-10-05 · Felucca 1.0.x · The same request as a Discussion. *RANDOM and COOK shipped in 1.1.5*
- [Felucca D#129](https://github.com/hugelton/Felucca/discussions/129) · 2026-10-07 · Felucca 1.0.5 · Finds entering notes hard and points to another firmware's generator. "write notes is hard for me" *fixed in 1.1.5*
- [Felucca D#186](https://github.com/hugelton/Felucca/discussions/186) · 2026-10-09 · Felucca 1.4-1.5 · Wants Euclidean and other generators whose results stay ordinary editable steps. *partly: Euclid in 1.6*
- [LOOM-8 #11](https://github.com/charlesvestal/fm1-loom/issues/11) · 2026-10-29 · LOOM-8 ~0.9 · Wanted generators whose steps can be seen and edited. *declined: no space*
- [Hortator #15](https://github.com/DeadActive/hortator/issues/15) · 2026-10-29 · Hortator ~0.24 · Asked for random patterns per track as a starting point. *open*

### 6.8 Hear what you are editing without waiting for the loop

**Implied need:** Users can't hear a step or a drum sound while placing it, or start playback at the edit point.

**Recurs:** Recurring · 4 users · 7 threads · Felucca, Sloop, ChoralRoot, Melodee.  **Skiff:** Not raised in Skiff: STEP PREVIEW sounds the step the cursor lands on (README › Menu).

- [Felucca D#169](https://github.com/hugelton/Felucca/discussions/169) · 2026-10-08 · Felucca 1.1.5 · Hearing each step as the cursor lands on it would make a pattern easier to understand. "much easier to understand the pattern just by watching the sequencer" *fixed in 1.4: STEP PREVIEW*
- [ChoralRoot #8](https://github.com/Quixotic7/ChoralRootFM1/issues/8) · 2026-10-13 · ChoralRoot 0.18 · Loop editing would be better if moving to a step played it. *fixed in 0.22*
- [Sloop #293](https://github.com/isod89/sloop-fm1/issues/293) · 2026-12-01 · Sloop 3.4.4 · Sloop 3's drum grid gives no sound while stopped, unlike 2.x. "there is currently no sound in the DRUMS grid editor unless Play is running" *open*
- [Sloop #259](https://github.com/isod89/sloop-fm1/issues/259) · 2026-11-14 · Sloop 2.8.5 · Editing a 64-step pattern means waiting for the loop to come round; wants playback from the edit point or a short loop. "wait for the whole 64 step loop to come back around" *open*

### 6.9 Velocity and other values per note inside a step

**Implied need:** Users can't set velocity, conditions or retriggers for one drum or note without affecting the whole step.

**Recurs:** Recurring · 3 users · 9 threads · Skiff, Felucca.  **Skiff:** Open in Skiff: per-note conditions are planned for 2.8 ([Skiff #92](https://github.com/illuminus5/skiff/issues/92), pointed to from [Skiff #175](https://github.com/illuminus5/skiff/issues/175)); per-hit velocity needs a new pattern format ([Skiff #99](https://github.com/illuminus5/skiff/issues/99)).

- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Wants velocity per note and per drum sound, and to extend a held note by turning a knob. "it's only possible when playing live with REC, or by going step by step" *fixed in 1.5; drums one velocity per step*
- [Felucca D#138](https://github.com/hugelton/Felucca/discussions/138) · 2026-10-07 · Felucca 1.0.5 · Drum steps have only normal and accent; wants soft and ghost levels. "Currently there are only two levels: Normal and accent." *per-step velocity came in 1.5*
- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · Step values apply to the whole step, so lowering one drum's velocity lowers every hit. "lowers everything in it, not just the instrument I need" *no reply*
- [Skiff #175](https://github.com/illuminus5/skiff/issues/175) · 2026-11-30 · Skiff 2.7.2 · A retrigger or condition on a drum step hits every sound on it; wants them per note. "affects all sounds happening on the step" *pointed to #92, planned for 2.8*

### 6.10 Copy, paste and edit a selection of steps

**Implied need:** Users can't copy steps or change several notes at once.

**Recurs:** Recurring · 3 users · 5 threads · Skiff, Melodee, stock.  **Skiff:** Partly addressed: since 2.0 NOTES copies and pastes a selection (SHIFT + OCT- / OCT+) and edits it as a unit; pasting locks and automation is not offered ([Skiff #55](https://github.com/illuminus5/skiff/issues/55)).

- [Skiff #55](https://github.com/illuminus5/skiff/issues/55) · 2026-10-25 · Skiff 2.0.1 · Asked for step copy and paste, with PASTE unlit when nothing is copied, and a choice of pasting with motion. "Paste not highlighted when nothing copied before." *partly existed in 2.0*
- [Melodee #107](https://github.com/keremimo/melodee/issues/107) · 2026-10-31 · Melodee 1.6 RC · With notes selected, wants length and velocity changed relatively for all of them. *fixed in nightly*
- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) · 2026-10-25 · stock V16 · Asks for real-time recording and a copy or repeat function on the stock firmware.

### 6.11 Automation that is easier to set up and reaches more controls

**Implied need:** Users find automation hard to set up and can't automate some controls at all.

**Recurs:** Recurring · 3 users · 5 threads · Skiff, Felucca.  **Skiff:** Open in Skiff: the synced LFO rate ([Skiff #115](https://github.com/illuminus5/skiff/issues/115)) and grain position ([Skiff #127](https://github.com/illuminus5/skiff/issues/127)) have no reply.

- [Felucca D#199](https://github.com/hugelton/Felucca/discussions/199) · 2026-10-09 · Felucca 1.5 · Setting up automation is confusing; proposes keyframes with a sweep between two points. "how to set them up is quite confusing" *noted*
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Wants FX keys and mixer mutes recordable like knob automation. *noted*
- [Skiff #115](https://github.com/illuminus5/skiff/issues/115) · 2026-11-10 · Skiff 2.5.1 · With LFO SYNC on, automation and locks offer only the Hz rate. "you can't edit the LFO rate inside the automation/param lock parameters" *no reply*
- [Skiff #127](https://github.com/illuminus5/skiff/issues/127) · 2026-11-11 · Skiff 2.5.1 · Sequencing grain position needs a lock on every step, and live it's impossible. "doing it live is impossible" *no reply*

### 6.12 Follow and scroll long patterns on the piano roll

**Implied need:** On patterns longer than one screen, users can't see what is playing or notes outside the visible range.

**Recurs:** Recurring · 3 users · 4 threads · Felucca.  **Skiff:** Not raised in Skiff: while playing, the step pages follow the playhead past step 16 (README › Features).

- [Felucca D#217](https://github.com/hugelton/Felucca/discussions/217) · 2026-10-10 · Felucca 1.5.1 · Notes outside the visible octave are only hinted; wants an encoder to scroll the piano roll. *no reply*
- [Felucca D#238](https://github.com/hugelton/Felucca/discussions/238) · 2026-10-11 · Felucca 1.5.1 · On long patterns the piano roll should follow playback, pausing while the cursor is turned. "it will automatically follow the song position" *no reply*
- [Felucca #242](https://github.com/hugelton/Felucca/issues/242) · 2026-10-13 · Felucca 1.5.x · The same follow request filed as an issue. *fixed in 1.6*

### 6.13 Enter chords and notes step by step

**Implied need:** Step entry of chords needs every note held at once, and the cursor moves on after each try.

**Recurs:** Recurring · 3 users · 4 threads · Felucca, Sloop, stock.  **Skiff:** Not raised in Skiff: step entry takes keys held together as a chord (DESIGN.md › NOTES).

- [Felucca D#133](https://github.com/hugelton/Felucca/discussions/133) · 2026-10-08 · Felucca 1.1.5 · Chords can't be recorded on mono voices and need all notes pressed together; keeping the cursor in place would help. "Recording chords is hard with one hand" *CHORD ENTRY ADD later shipped*
- [Felucca #155](https://github.com/hugelton/Felucca/issues/155) · 2026-10-08 · Felucca 1.1.5 · Asked to build a step's chord one note at a time and remove a note by pressing it again. "you can only record chord by holding several notes - hard with one hand" *fixed in 1.4: CHORD ENTRY ADD*
- [Sloop #146](https://github.com/isod89/sloop-fm1/issues/146) · 2026-10-16 · Sloop 2.7 · Small keys make chords easy to mis-press, and each try moves the cursor on; asks for an advance setting. "each attempt sends the cursor on to the next step" *fixed in 2.7.1*
- [Elektronauts #30](https://www.elektronauts.com/t/m-vave-fm-1/252170/30) · 2026-06-25 · stock · Stock step recording couldn't skip steps. *fixed within days of launch*

### 6.14 Edit a step's notes from the keys while it plays

**Implied need:** Users can't fix or change a step's notes during playback, or erase a wrong note without undoing the whole take.

**Recurs:** Occasional · 2 users · 7 threads · Skiff, stock.  **Skiff:** Open in Skiff: live erase and lit-key editing are under consideration ([Skiff #39](https://github.com/illuminus5/skiff/issues/39)), a step focus mode is noted ([Skiff #55](https://github.com/illuminus5/skiff/issues/55)), and pad editing is on the list ([Skiff #161](https://github.com/illuminus5/skiff/issues/161)).

- [Skiff #39](https://github.com/illuminus5/skiff/issues/39) · 2026-10-23 · Skiff 1.4 · Needs to erase one wrong note, or one note of a chord, while it plays; undoing the take isn't enough. "So undo is not enough :)" *partly: NOTES deletes picked notes; live erase not confirmed*
- [Skiff #39](https://github.com/illuminus5/skiff/issues/39) · 2026-10-23 · Skiff 1.4 · Wants to add and remove the selected step's notes from the keys while it plays, with those keys lit. "Not only when stopped, without lights." *open*
- [Skiff #55](https://github.com/illuminus5/skiff/issues/55) · 2026-10-25 · Skiff 2.0.1 · Proposed a step focus mode for editing a step from lit keys during playback without REC. "edit steps by the keys when playing" *noted; nothing promised*
- [Skiff #161](https://github.com/illuminus5/skiff/issues/161) · 2026-11-20 · Skiff 2.7 · Wants Push-style editing on the SMK-37 pads: hold a pad to add notes, set length, copy. "Ableton Push and many others use this method." *on the list*
- [M-VAVE forum topic 23](https://forum.m-vave.com/topic/23) · 2026-10-22 · stock V16 · Wants a held erase key that removes notes at the playhead while recording continues. "abusive edit orgies on tiny displays"

### 6.15 An event-list editor

**Implied need:** Users can't see and edit a track's events as a list.

**Recurs:** Single · 1 user · 2 threads · Skiff.  **Skiff:** Open in Skiff: an event list is noted for the web editor ([Skiff #80](https://github.com/illuminus5/skiff/issues/80)).

- [Skiff #80](https://github.com/illuminus5/skiff/issues/80) · 2026-10-29 · Skiff 2.0.3 · Wants a list editor to change, delete and insert events per track. "a simple list editor where one could manually modify events" *noted for the web editor*

### 6.16 A sequencer designed for the small screen

**Implied need:** A user finds the sequencer model a poor fit for the small screen.

**Recurs:** Single · 1 user · 1 thread · Melodee.  **Skiff:** Not raised in Skiff.

- [Melodee D#77](https://github.com/keremimo/melodee/discussions/77) · 2026-10-29 · Melodee 1.5 · Proposes a nanoloop-style sequencer as suited to a small screen. *declined*

## 7. Performance

### 7.1 A mixer that stays on screen while playing

**Implied need:** Performers can't change several track levels at once without holding a button, or reach drum and layer levels from one page.

**Recurs:** Frequent · 6 users · 11 threads · Sloop, Optimist, FM1 Open, LOOM-8, h1.  **Skiff:** Not raised in Skiff: the GLO layer has levels, solos and mutes, and SHIFT + GLO keeps it open (README › Features).

- [Sloop #35](https://github.com/isod89/sloop-fm1/issues/35) · 2026-10-06 · Sloop ~2.3 · Wanted four knobs on four track levels to perform an arrangement; missed the existing Mix layer because it shows only while held. "it's hard to turn the knobs while holding the button" *closed without comment*
- [Sloop #286](https://github.com/isod89/sloop-fm1/issues/286) · 2026-11-27 · Sloop 2.8.5 · Quick level changes need GLO held while turning; couldn't keep the mixer on screen. "I need to two-hand it by pressing the GLO button simultaneously" *open*
- [Optimist #97](https://github.com/w0ts/optimist/issues/97) · 2026-10-28 · Optimist 0.2 · Wanted all four track levels on one page; once it was added, the combo to reach it was hard to get right. "I didn't know if this is already available, I couldn't find it." *fixed*
- [M-VAVE forum topic 4](https://forum.m-vave.com/topic/4) · 2026-10-24 · FM1 Open V14 · Track levels on the mixer are awkward; proposes black keys to switch the knob banks.
- [LOOM-8 #48](https://github.com/charlesvestal/fm1-loom/issues/48) · 2026-11-28 · LOOM-8 0.19 · Drum voice levels sit in the kit's EDIT pages, not the mixer, which is awkward live. "it's a bit cumbersome to switch to the drum tracks EDIT view" *declined: no flash*
- [h1 #63](https://github.com/jakehandy/h1/issues/63) · 2026-11-22 · h1 0.3.0 · Wanted a list of layers as tracks with volume, pan and mute, and a MIDI channel per layer. *changed in 0.3.1*

### 7.2 Play chords, strums and arps more freely from the keys

**Implied need:** Performers can't change chord types, strum direction, octaves or key zones on the fly without stopping to edit.

**Recurs:** Frequent · 6 users · 8 threads · Skiff, Sloop, LOOM-8, ChoralRoot, FMini-1, Melodee.  **Skiff:** Open in Skiff: live chord changes ([Skiff #169](https://github.com/illuminus5/skiff/issues/169)) and a separate SOLO octave ([Skiff #173](https://github.com/illuminus5/skiff/issues/173)) have no reply.

- [Sloop #137](https://github.com/isod89/sloop-fm1/issues/137) · 2026-10-14 · Sloop 2.6 · Strum is one signed range; wants separate time and direction and a live flip. *no reply*
- [Skiff #169](https://github.com/illuminus5/skiff/issues/169) · 2026-11-28 · Skiff 2.7.2 · Trying chord types by ear means stopping and turning a knob on CHORD; proposed black keys that change the held chord. "means stopping, going to the page and turning a knob" *no reply*
- [Skiff #173](https://github.com/illuminus5/skiff/issues/173) · 2026-11-29 · Skiff 2.7.2 · Under QUANTIZE SOLO the black-key notes move octave with the chords; wants them on their own octave. "without stepping on the range of the triggered chord keys" *no reply*
- [LOOM-8 #50](https://github.com/charlesvestal/fm1-loom/issues/50) · 2026-12-01 · LOOM-8 0.20 · Wanted a finely adjustable arp gate, and strum's chord entry combined with the arp. *open*
- [ChoralRoot #10](https://github.com/Quixotic7/ChoralRootFM1/issues/10) · 2026-10-13 · ChoralRoot 0.18 · Wants to press the next chord early and have it switch on the next beat or bar. "you could press the next chord slightly ahead of time" *open: a good idea*
- [Melodee D#126](https://github.com/keremimo/melodee/discussions/126) · 2026-11-09 · Melodee 1.6.x · Wants key zones for two tracks and two tracks armed at once, Omnichord-style. "two tracks would have to be armed at once" *open*

### 7.3 Mute and unmute tracks quickly, several at once, momentary or latched

**Implied need:** Performers can't mute several tracks, or switch between momentary and latched mutes, without a page that closes on release.

**Recurs:** Recurring · 4 users · 6 threads · Felucca, Hortator, h1.  **Skiff:** Not raised in Skiff: the black keys are the six tracks' mutes in GLO, FX and PERFORM; a tap toggles and a hold cuts while held (README › Features).

- [Felucca D#261](https://github.com/hugelton/Felucca/discussions/261) · 2026-10-14 · Felucca 1.6 · GLO mutes latch; wants holding FX to mute momentarily and briefly unmute a muted track. *no reply*
- [Hortator #11](https://github.com/DeadActive/hortator/issues/11) · 2026-10-27 · Hortator ~0.24 · The mute screen closes on release, which is hard live; asks for a latch or keys as mute toggles. "otherwise it is very hard to use" *open*
- [h1 #55](https://github.com/jakehandy/h1/issues/55) · 2026-11-21 · h1 0.3.0 · Proposed hold PLAY and white keys to mute layers, for live variation and stems. *fixed in 0.3.1*
- [h1 #79](https://github.com/jakehandy/h1/issues/79) · 2026-11-27 · h1 0.4.0 · Asked to mute several tracks at a time. *open*

### 7.4 Punch-in effects: target, latch and timing

**Implied need:** Performers can't choose which track a punch-in effect hits, latch it on the fly, or set its speed.

**Recurs:** Recurring · 4 users · 4 threads · Felucca, Sloop, Elixir, FM1 Open.  **Skiff:** Not raised in Skiff: a locked FX layer latches its effects, and PERFORM's throws glide back over a bar or stay with OCT+ (README › Controls, Features).

- [Elektronauts #858](https://www.elektronauts.com/t/m-vave-fm-1/252170/858) · 2026-11-06 · Elixir · Latching is a global setting; wants effects momentary but latchable on the fly with OCT-. "how to momentarily latch punch-in FX?"
- [Felucca D#173](https://github.com/hugelton/Felucca/discussions/173) · 2026-10-08 · Felucca 1.1.5 · Use spare keys in the FX layer to pick which track punch effects hit, with quantized triggering. *partly: any key holds any effect*
- [Sloop #173](https://github.com/isod89/sloop-fm1/issues/173) · 2026-10-18 · Sloop 2.7.1 · Asks for an adjustable speed for the FADE punch-in. "any way to change the fade key speed?" *maintainer working on it*
- [M-VAVE forum topic 21](https://forum.m-vave.com/topic/21) · 2026-10-23 · FM1 Open · Asks for punch-in effects like Sloop's.

### 7.5 Mute or solo single drum sounds live

**Implied need:** Performers can't drop and restore single drum sounds quickly without deleting steps or hitting the wrong key.

**Recurs:** Recurring · 3 users · 4 threads · Skiff, Sloop.  **Skiff:** Addressed: drum lanes toggle in the EDIT layer, and since 2.0.1 OCT+ turns them all back on ([Skiff #54](https://github.com/illuminus5/skiff/issues/54)).

- [Sloop #102](https://github.com/isod89/sloop-fm1/issues/102) · 2026-10-10 · Sloop 2.5 · Wants to mute kick, snare or hats for a while without deleting their steps. *fixed in 2.6*
- [Sloop #126](https://github.com/isod89/sloop-fm1/issues/126) · 2026-10-13 · Sloop 2.6 · Drum-sound mutes need EDIT plus a black key, awkward live; suggests putting them on the hold of EDIT. "make it difficult to use in perfomance setting" *no reply*
- [Skiff #54](https://github.com/illuminus5/skiff/issues/54) · 2026-10-24 · Skiff 1.4 · Turning removed drum lanes back on one by one is clumsy and can hit a key that changes the engine. "Trying to press all individual drum part toggles fast is clumsy" *fixed in 2.0.1*

### 7.6 Hold notes without the arpeggiator

**Implied need:** Players can't sustain pads and drones after letting go unless the arp is on, or the hold is buried in pages.

**Recurs:** Recurring · 3 users · 3 threads · Skiff, Sloop.  **Skiff:** Addressed: 2.0.3 KBD HOLD, HOLD ON with ARP MODE OFF ([Skiff #72](https://github.com/illuminus5/skiff/issues/72)).

- [Skiff #72](https://github.com/illuminus5/skiff/issues/72) · 2026-10-27 · Skiff 2.0.2 · Asked for Sloop's keyboard hold so pads and drones sound after letting go, without the arp. *fixed in 2.0.3: KBD HOLD*
- [Sloop #103](https://github.com/isod89/sloop-fm1/issues/103) · 2026-10-11 · Sloop 2.5 · Note hold is buried in the ARP pages; wants OCT- and OCT+ together to toggle it. "ARP → change page → turn KNOB 3" *no reply; KBD Hold by 2.7.1*

### 7.7 Hold-to-change moves that snap back, and macro resets

**Implied need:** Performers can't make a temporary move that returns on release, or reset a macro in one press.

**Recurs:** Occasional · 2 users · 7 threads · Felucca.  **Skiff:** Not raised in Skiff: LFO held + a knob is a momentary change, and the FX macros and PERFORM throws come back the same way (DESIGN.md › One way back).

- [Felucca D#72](https://github.com/hugelton/Felucca/discussions/72) · 2026-10-05 · Felucca 1.0.x · Hold a modifier, turn a knob, release to restore, with an optional latch. *fixed in 1.4: MOMENTARY*
- [Felucca #56](https://github.com/hugelton/Felucca/issues/56) · 2026-10-05 · Felucca 1.0.x · The same request filed as an issue. "release the modifier and have the original value restored" *partly; by 1.4 hold LFO*
- [Felucca D#221](https://github.com/hugelton/Felucca/discussions/221) · 2026-10-10 · Felucca 1.5.1 · Use spare FX-layer keys to reset a macro in one press and to mute kick, snare and hats. "Reset individual macros to their default values with a single key press." *no reply*

### 7.8 Transpose all tracks together while playing

**Implied need:** Players can't change the key of every melodic track at once during a performance.

**Recurs:** Occasional · 2 users · 2 threads · Skiff, Sloop.  **Skiff:** Unknown: [Skiff #123](https://github.com/illuminus5/skiff/issues/123) was closed after pointing to TUNE (cents only); the semitone follow-up got no reply.

- [Skiff #123](https://github.com/illuminus5/skiff/issues/123#issuecomment-6944016812) · 2026-11-17 · Skiff 2.7 · Asked for a live global tune and was pointed to cents; meant transposing every non-drum track in semitones. "to change the key of all the traks on the fly" *closed after the TUNE answer*
- [Sloop #192](https://github.com/isod89/sloop-fm1/issues/192) · 2026-10-22 · Sloop 2.8 · Wants all synth tracks transposed together while running. "Transposing just a single track doesn't make much sense." *open*

### 7.9 Track-level probability for live play

**Implied need:** Performers can't add randomness to a whole track live without editing steps.

**Recurs:** Single · 1 user · 2 threads · Hortator.  **Skiff:** Not raised in Skiff.

- [Hortator #30](https://github.com/DeadActive/hortator/issues/30) · 2026-11-13 · Hortator ~0.26 · Found per-step chance already existed but wants a quicker track-level probability for live play. "I totally missed that feature!" *open*

## 8. Display and feedback

### 8.1 Show the scale and the played notes on the key LEDs

**Implied need:** Users can't see the scale, a chord or what the sequencer plays on the keys, or find the scale lights too dim.

**Recurs:** Frequent · 16 users · 16 threads · Skiff, Felucca, Sloop, ChoralRoot, Hortator.  **Skiff:** Addressed: SCALE LEDS shows the scale all the time, made brighter with the root fully lit in 2.7.1 ([Skiff #108](https://github.com/illuminus5/skiff/issues/108)).

- [Felucca D#3](https://github.com/hugelton/Felucca/discussions/3) · 2026-10-03 · Felucca 1.0.x · Light pressed keys, and keep chord notes lit while entering a step. *fixed by 1.0.2*
- [Felucca D#127](https://github.com/hugelton/Felucca/discussions/127) · 2026-10-07 · Felucca 1.0.5 · The scale was shown only while holding SCL; a constant display helps composing. "it helps a lot if you're composing or playing along" *fixed in 1.1.5: SCALE LEDS*
- [Felucca D#89](https://github.com/hugelton/Felucca/discussions/89) · 2026-10-06 · Felucca 1.0.2-1.0.3 · The keys of a step's stored notes should light while moving through steps. *fixed in 1.0.4*
- [Felucca D#81](https://github.com/hugelton/Felucca/discussions/81) · 2026-10-06 · Felucca 1.0.2 · Wants keys lit for incoming MIDI notes, as the stock firmware did. *fixed in 1.0.3*
- [Felucca #38](https://github.com/hugelton/Felucca/issues/38) · 2026-10-05 · Felucca 1.0 · Wants the key LEDs to show what the sequencer plays. "display the keys thats being played while the sequencer is playing" *fixed in 1.0.1*
- [Sloop #139](https://github.com/isod89/sloop-fm1/issues/139), [Sloop #181](https://github.com/isod89/sloop-fm1/issues/181), [Sloop #253](https://github.com/isod89/sloop-fm1/issues/253) · 2026-10-15 · Sloop 2.6-2.8.5 · Users want the scale lit on the keys while playing, not only while SEL is held. *no reply*
- [ChoralRoot #61](https://github.com/Quixotic7/ChoralRootFM1/issues/61) · 2026-11-12 · ChoralRoot 0.41-0.46 · A played chord showed only its last note; others want in-key keys lit and a dim guide after release. "the screen simply reflects the last note played" *#61 fixed in 0.44; others open*
- [Skiff #108](https://github.com/illuminus5/skiff/issues/108) · 2026-11-07 · Skiff 2.2, then 2.7 · Asked for scale highlighting without snapping; the option existed, but the user didn't know and found it too dim. "I didn’t know about SCALE LEDS." *fixed in 2.7.1: brighter, root lit*
- [Hortator #5](https://github.com/DeadActive/hortator/issues/5) · 2026-10-15 · Hortator ~0.22 · Asked for a setting that keeps inactive keys dimly lit. *fixed*

### 8.2 Mirror the screen on a phone or computer

**Implied need:** Users who find the 240x240 screen too small, too low or unreadable can't see it larger.

**Recurs:** Frequent · 9 users · 13 threads · Skiff, Felucca, Sloop, DUB-1, FM1 Open, X0X.  **Skiff:** Addressed: since 2.6 the editor's Screen tab draws the screen large, and 2.7 adds clickable Controls ([Skiff #103](https://github.com/illuminus5/skiff/issues/103)).

- [Felucca D#220](https://github.com/hugelton/Felucca/discussions/220) · 2026-10-10 · Felucca 1.5.1 · Asks whether a phone over USB could act as a larger display. *open; scaffolding only*
- [Felucca D#288](https://github.com/hugelton/Felucca/discussions/288) · 2026-10-22 · Felucca 1.6.1+ · The panel is hard to read or sits low in a setup; proposes streaming the screen to a companion app. "anyone who finds the 240×240 panel hard to read" *no reply*
- [fm1-dub #18](https://github.com/sbegueria/fm1-dub/issues/18) · 2026-11-22 · DUB-1 1.4.4 · Asked for a large screen mirror, especially for live use. *open*
- [fm1_open #18](https://github.com/m-vave/fm1_open/issues/18) · 2026-11-04 · stock V16 · Offered a mirror module for low-vision users and wrote an unofficial guide, since there is no manual. "since there's no manual yet" *open*
- [Skiff #103](https://github.com/illuminus5/skiff/issues/103) · 2026-11-04 · Skiff 2.2 · Asked to see the tiny screen on an Android device. "It would help greatly given the FM1's screen is so tiny." *fixed in 2.6: editor Screen tab*
- [Sloop #37](https://github.com/isod89/sloop-fm1/issues/37), [Sloop #117](https://github.com/isod89/sloop-fm1/issues/117#issuecomment-6134381051) · 2026-10-07 · Sloop ~2.3 / 2.6 · Three users want the screen shown live on a phone; the editor also lacks the record screens. "puts FM-1's small screen on the larger screen of an Android phone" *on the list*

### 8.3 Readable button lights and LED states

**Implied need:** On the black unit users can't read unlit button labels, and LEDs don't show octave, transport or power state clearly.

**Recurs:** Frequent · 9 users · 11 threads · Skiff, Sloop, FM1 Open, Clipper, Melodee.  **Skiff:** Partly addressed: idle buttons glow (MENU › LEDS) so the black unit's labels stay readable (DESIGN.md rule 6, citing [Sloop #10](https://github.com/isod89/sloop-fm1/issues/10)); a standby LED is on the list ([Skiff #98](https://github.com/illuminus5/skiff/issues/98)).

- [fm1_open #30](https://github.com/m-vave/fm1_open/issues/30) · 2026-12-02 · FM1 Open V14 · The dark function buttons are hard to find on the black unit; proposes a soft pulse when inactive. "the dark function buttons are quite difficult to see and identify" *open*
- [Sloop #10](https://github.com/isod89/sloop-fm1/issues/10) · 2026-10-05 · Sloop ~2.2 · Button lights were off by default, so labels on black units can't be read. "they're not readable without lights enabled" *a light setting arrived; still dim for some*
- [Sloop #32](https://github.com/isod89/sloop-fm1/issues/32) · 2026-10-06 · Sloop ~2.3 · Asks for all 12 buttons lit, as on the stock firmware. *closed without comment*
- [Sloop #78](https://github.com/isod89/sloop-fm1/issues/78) · 2026-10-08 · Sloop ~2.4 · Inactive buttons should glow slightly so they can be found in a dark room. "When using FM1 in darker rooms, its hard to see which button is which." *changed; still too dim for one user*
- [Sloop #163](https://github.com/isod89/sloop-fm1/issues/163) · 2026-10-17 · Sloop 2.7 · Even on High, unpressed button text is hard to read. *open*
- [Sloop #134](https://github.com/isod89/sloop-fm1/issues/134) · 2026-10-14 · Sloop 2.6 · The stock firmware blinks OCT to show the octave offset; Sloop shows it only on some pages. "the blinking makes it easy to keep track" *open*
- [Melodee D#71](https://github.com/keremimo/melodee/discussions/71) · 2026-10-19 · Melodee 1.4 · PLAY shows both colours; proposes green when stopped and red while running. "green when stopped (as the button is then play)" *open*
- [Skiff #98](https://github.com/illuminus5/skiff/issues/98) · 2026-11-03 · Skiff 2.1.1 · With the screen off, nothing showed the unit was on and the battery drained overnight; asked for a breathing standby LED. "I had accidentally left the FM1 switched on overnight" *breathing LED on the list*

### 8.4 Battery level on screen

**Implied need:** Users can't see how much battery is left, or mistake another icon for a gauge.

**Recurs:** Frequent · 7 users · 6 threads · Sloop, Melodee, ChoralRoot, AMB-1, FM1 Open.  **Skiff:** Addressed: since 1.2.1 the battery is shown at every level ([Skiff #5](https://github.com/illuminus5/skiff/issues/5)).

- [Melodee #49](https://github.com/keremimo/melodee/issues/49) · 2026-10-11 · Melodee 1.3.5-1.5.1 · Users can't find a battery level, and one mistook an icon for a gauge. "I can't seem to find a battery level indicator on the screens" *waiting for calibration*
- [AMB-1 #9](https://github.com/charlesvestal/fm1-amb/issues/9) · 2026-10-30 · AMB-1 1.3 · Couldn't find a battery level. *fixed in 1.3.1*
- [Sloop #54](https://github.com/isod89/sloop-fm1/issues/54), [Sloop3 #5](https://github.com/isod89/sloop3-fm1/issues/5) · 2026-10-07 · Sloop ~2.3 / 3.3.7 · Wants the battery level somewhere unobtrusive; 3.3.7 dropped it from the bottom line. "I don't want it to take up any screen real estate"
- [M-VAVE forum topic 4](https://forum.m-vave.com/topic/4) · 2026-10-27 · FM1 Open · Asks for a battery indicator and an FX page with independent sends.

### 8.5 Easier-to-read text and contrast

**Implied need:** Users with tired eyes, poor light or presbyopia can't read the screen comfortably.

**Recurs:** Recurring · 4 users · 8 threads · Sloop, LOOM-8, Hortator.  **Skiff:** Open in Skiff: for hard-to-read screens the maintainer pointed to HI-CON, LARGE and custom colours and asked which screens remain ([Skiff #113](https://github.com/illuminus5/skiff/issues/113)).

- [LOOM-8 #3](https://github.com/charlesvestal/fm1-loom/issues/3) · 2026-10-21 · LOOM-8 ~0.6 · The two themes are flat and hard to read; asked for high-contrast themes. "The two themes are a little flat an hard to read." *promised; not confirmed*
- [Hortator #35](https://github.com/DeadActive/hortator/issues/35) · 2026-11-29 · Hortator ~0.26 · Contrast is poor; asked for white on black. "the contrast is poor in general" *open*
- [Sloop #213](https://github.com/isod89/sloop-fm1/issues/213), [Sloop #246](https://github.com/isod89/sloop-fm1/issues/246) · 2026-10-26 · Sloop ~2.8.1 / 2.8.4 · Text is too small and causes eye strain; asks for larger or bolder fonts. "After 10 min Im done with my eyes" *on the list*
- [Elektronauts #734](https://www.elektronauts.com/t/m-vave-fm-1/252170/734) · 2026-11-02 · any firmware · Above all wants readability, and looks for a simple firmware for a friend with presbyopia.

### 8.6 Custom colours and theme details

**Implied need:** Users want the look of the screen to suit them: true black, their own colours, no moving cursor or italics.

**Recurs:** Recurring · 4 users · 7 threads · Skiff, Felucca.  **Skiff:** Partly addressed: 1.4 THEME CUSTOM and PLAYHEAD LINE ([Skiff #27](https://github.com/illuminus5/skiff/issues/27)); an option for NEON's italics is kept open ([Skiff #132](https://github.com/illuminus5/skiff/issues/132)).

- [Felucca #50](https://github.com/hugelton/Felucca/issues/50) · 2026-10-05 · Felucca 1.0.x · Users missed 0.9's black look; theme and tint options were suggested. "I really miss the old aesthetic" *changed in 1.0.2: NIGHT and MONO*
- [Felucca #244](https://github.com/hugelton/Felucca/issues/244) · 2026-10-13 · Felucca 1.5.x · Asked to set a personal UI palette in the web editor. *fixed in 1.6*
- [Skiff #27](https://github.com/illuminus5/skiff/issues/27) · 2026-10-20 · Skiff 1.3.3 · Asked for custom theme colours and a way to turn off the moving cursor. "it's a bit distracting for the vaporwave and quark schemes" *fixed in 1.4*
- [Skiff #132](https://github.com/illuminus5/skiff/issues/132) · 2026-11-13 · Skiff 2.6 · Likes NEON but not its slanted numbers. "I don't really like that all the numbers are italicized" *kept open; flash tight*

### 8.7 Pictures instead of plain text pages

**Implied need:** Users read FM algorithms, envelopes and effect pages as text and want them drawn.

**Recurs:** Recurring · 4 users · 6 threads · Felucca, h1.  **Skiff:** Not raised in Skiff: every page draws a graph of what its knobs do (README › At a glance).

- [Felucca D#184](https://github.com/hugelton/Felucca/discussions/184) · 2026-10-09 · Felucca 1.4-1.5 · Asks for FX icons, visualisers and a livelier interface. *no reply*
- [Felucca D#196](https://github.com/hugelton/Felucca/discussions/196) · 2026-10-09 · Felucca 1.4 · Use page titles to show the FM algorithm and the envelope shape. *no reply*
- [Felucca #6](https://github.com/hugelton/Felucca/issues/6#issuecomment-5982063644) · 2026-10-04 · Felucca 0.8/0.9 beta · Asked for an on-screen visualiser for FM algorithms. "please do also add the visualizer for algorithms, would be really useful!" *not answered*
- [h1 #26](https://github.com/jakehandy/h1/issues/26) · 2026-11-19 · h1 0.2.1 · Pictures stop at the home screens; FX, ENV, LFO and tempo are plain text. "That stops at the edge of the home screen" *maintainer may take some*

### 8.8 Name what is under the cursor: notes, chords, sounds

**Implied need:** Users can't see which note a step holds, what a chord is called, or which preset they are on.

**Recurs:** Recurring · 4 users · 5 threads · Skiff, Sloop, LOOM-8.  **Skiff:** Partly addressed: HOME's footer names the sound (1.3.3, [Skiff #20](https://github.com/illuminus5/skiff/issues/20)); showing notes on FEEL before a knob is turned is noted ([Skiff #66](https://github.com/illuminus5/skiff/issues/66)).

- [Skiff #66](https://github.com/illuminus5/skiff/issues/66) · 2026-10-26 · Skiff 2.0.1 · FEEL shows the last-turned knob's values, so you can't see which step holds which note. "show the pitch/note on each step when initially opening the page" *noted*
- [Skiff #20](https://github.com/illuminus5/skiff/issues/20) · 2026-10-17 · Skiff 1.3.1 · Wanted preset names shown while changing sound on HOME. "see the presets names when you change them on home screen" *partly fixed in 1.3.3 and 2.0*
- [LOOM-8 #24](https://github.com/charlesvestal/fm1-loom/issues/24) · 2026-11-09 · LOOM-8 0.14 · Wanted recorded chords named, plus a circle of fifths. *names fixed in 0.15*
- [Sloop #140](https://github.com/isod89/sloop-fm1/issues/140) · 2026-10-15 · Sloop 2.6 · Note names come only as C-D-E; asks for fixed-do notation and a score view. "Not every country in the world uses C D E ..." *open*

### 8.9 Screen-reader support for blind users

**Implied need:** Blind musicians can't use a firmware whose screen text isn't sent to a screen reader, including song screens.

**Recurs:** Recurring · 4 users · 20 threads · Skiff, Felucca, Sloop, X0X, Hortator, DUB-1, FM1 Open, Melodee, FMini-1, zp12, KARMA, RemoteFM1, rhythmer, CoralFlower.  **Skiff:** Open in Skiff: on the list; it needs about 2 KB of flash and text for every page ([Skiff #105](https://github.com/illuminus5/skiff/issues/105)).

- [Felucca D#323](https://github.com/hugelton/Felucca/discussions/323) · 2026-11-05 · Felucca 1.8.x · Asks firmwares to support the community FM-1 screen reader. "making as many firmwares as possible accessible to blind people" *no reply*
- [X0X #9](https://github.com/charlesvestal/fm1-x0x/issues/9) · 2026-10-10 · X0X 1.0.x · Asked for an on-board screen reader or text output over USB. *changed: tethered web app*
- [Hortator #23](https://github.com/DeadActive/hortator/issues/23) · 2026-11-05 · Hortator ~0.26 · The same request for Hortator. *open*
- [Melodee D#121](https://github.com/keremimo/melodee/discussions/121) · 2026-11-05 · several firmwares · The same request across several firmwares. *open; done in KARMA*
- [Skiff #105](https://github.com/illuminus5/skiff/issues/105) · 2026-11-04 · Skiff 2.2 · Asked Skiff to send the screen's text over USB MIDI for the screen reader. *on the list*
- [Sloop #254](https://github.com/isod89/sloop-fm1/issues/254) · 2026-11-09 · Sloop 2.8.5 · The same request for Sloop. *open*
- [KARMA #2](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues/2) · 2026-11-13 · KARMA 3.1.1 · Blind testers found the song screen and the saved-songs list were not read out. "The ability to read the name within the song and songs menu is missing" *fixed in KARMA 3.1.3*
- [M-VAVE forum topic 129](https://forum.m-vave.com/topic/129) · 2026-11-29 · any firmware · A blind musician asks for a UI that works by counting presses and detents, with sounds or speech. "Such as not being able to save a patch."
- [RemoteFM1 #6](https://github.com/Quixotic7/RemoteFM1/issues/6) · 2026-11-02 · host app, any firmware · A visually impaired firmware developer asks the remote app to pass control names, values, menus and state changes to screen readers. *per-firmware work, per the maintainer*
- [rhythmer #1](https://github.com/jazzyrhythmer/rhythmer/issues/1), [CoralFlower #9](https://github.com/FicusFicusov/CoralFlower/issues/9) · 2026-11-09/10 · other firmwares · The same screen-reader request posted to further firmwares. *open*

### 8.10 Show the master volume, and keep visuals independent of it

**Implied need:** Users can't see the master level when turning MASTER, and the scope shrinks with it.

**Recurs:** Occasional · 2 users · 3 threads · Felucca, Sloop, Melodee.  **Skiff:** Not raised in Skiff.

- [Sloop #19](https://github.com/isod89/sloop-fm1/issues/19) · 2026-10-06 · Sloop ~2.3 · Asks for a volume overlay that shows only while MASTER turns. "A master volume section in the screen that appears just when you change volume" *closed without comment*
- [Melodee #25](https://github.com/keremimo/melodee/issues/25) · 2026-10-10 · Melodee 1.1 · Wants a brief master level display to see it in the dark, and a job for SELECT on HOME. "the Select button while youre on home screen doesnt do nothing" *configurable SELECT accepted*
- [Felucca D#165](https://github.com/hugelton/Felucca/discussions/165) · 2026-10-08 · Felucca 1.1.5 · Wants the oscilloscope independent of the output volume. *fixed in 1.4: SCOPE = MIX*

### 8.11 On-screen key layouts that match the physical keys

**Implied need:** Users can't map a 16-choice grid on screen to the keys quickly.

**Recurs:** Occasional · 2 users · 2 threads · Sloop.  **Skiff:** Not raised in Skiff for FX; GLO's keys follow the screen's order since 1.2.1 ([Skiff #11](https://github.com/illuminus5/skiff/issues/11)).

- [Sloop #152](https://github.com/isod89/sloop-fm1/issues/152) · 2026-10-16 · Sloop 2.7 · The FX layer's on-screen grid should follow the black and white key groups. *open*
- [Sloop #50](https://github.com/isod89/sloop-fm1/issues/50) · 2026-10-07 · Sloop ~2.3 · Lighting landmark keys on 16-choice pages would make effects quicker to find. "That way it would be quicker to find the effect you are looking for." *closed*

## 9. Documentation and learning

### 9.1 Manuals, translations and visual guides

**Implied need:** Users can't learn a firmware from a quick start alone; they ask for complete, current, offline or translated manuals and hands-on guides.

**Recurs:** Frequent · 9 users · 11 threads · Sloop, DUB-1, Clipper, FM1 Open, RemoteFM1.  **Skiff:** Not raised in Skiff: the README is the manual, and Learn Skiff gives each chapter a video of every press (README).

- [fm1-dub #16](https://github.com/sbegueria/fm1-dub/issues/16) · 2026-11-13 · DUB-1 1.4.x · Praised the visual cheat sheets and asked for Spanish versions. *on the to-do list*
- [Sloop #133](https://github.com/isod89/sloop-fm1/issues/133), [Sloop #144](https://github.com/isod89/sloop-fm1/issues/144), [Sloop #190](https://github.com/isod89/sloop-fm1/issues/190) · 2026-10-14 · Sloop 2.6-2.8 · Two manuals duplicate each other and drift apart; wants one manual and an offline PDF. "When duplicates have to be synced, they fall out of sync very quickly." *maintainer +1*
- [Sloop #285](https://github.com/isod89/sloop-fm1/issues/285), [Sloop #287](https://github.com/isod89/sloop-fm1/issues/287), [Sloop #291](https://github.com/isod89/sloop-fm1/issues/291) · 2026-11-27 · Sloop 2.8.5 · Community members are building visual guides, exercises and a beginners' book, since the guide needed a hands-on layer. *offers of contributions*
- [Clipper #57](https://github.com/isod89/clipper-fm1/issues/57) · 2026-11-10 · Clipper 1.3 · Without synthesis knowledge the features are hard to explore; asks for a manual and engine tutorials. "it can be difficult to explore and utilize its features" *open*
- [M-VAVE forum topic 4](https://forum.m-vave.com/topic/4) · 2026-10-18 · FM1 Open V13/V14 · Asks for a manual for the open firmware, saying others don't understand it either. "I'm not the only one who doesn't understand how it works."
- [RemoteFM1 #17](https://github.com/Quixotic7/RemoteFM1/issues/17) · 2026-11-14 · host app · Asks for each firmware's manual inside the remote app. *welcomed, not yet done*

### 9.2 Features that exist but users didn't find

**Implied need:** Users ask for features that already exist because nothing on the device or in the docs led them there.

**Recurs:** Recurring · 4 users · 5 threads · Skiff, Optimist, FMini-1, h1, DUB-1.  **Skiff:** Open in Skiff: the thread was answered by explaining that FOLLOW already follows a held chord ([Skiff #93](https://github.com/illuminus5/skiff/issues/93)).

- [Optimist #134](https://github.com/w0ts/optimist/issues/134) · 2026-10-30 · Optimist 0.2 · Couldn't find per-note velocity in the manual, and wanted live keyboard velocity as Felucca's remapped SELECT gives. "On Felucca, one can remap the Select knob to alter Velocity in real time." *fixed*
- [h1 #23](https://github.com/jakehandy/h1/issues/23) · 2026-11-20 · h1 0.2.2 · Wished loop recording were not quantized; the FREE setting already existed, unnoticed. "Oh wow, I did not notice! Perfect!" *already in 0.2.2*
- [Skiff #93](https://github.com/illuminus5/skiff/issues/93) · 2026-11-02 · Skiff 2.1.1 · Asked for tracks to follow chords played live, not knowing FOLLOW already does. "without needing a chord in the sequencer, so it can be played live" *already existed*
- [fm1-dub #11](https://github.com/sbegueria/fm1-dub/issues/11) · 2026-11-07 · DUB-1 1.4.x · Wanted to route notes to a main sequencer; MIDI out already worked but wasn't documented. "we haven't documented it well" *manual to be updated*

### 9.3 Simpler modes for children and beginners

**Implied need:** Children and beginners get lost in the full interface.

**Recurs:** Recurring · 3 users · 3 threads · Felucca, Optimist.  **Skiff:** Not raised in Skiff.

- [Felucca D#286](https://github.com/hugelton/Felucca/discussions/286) · 2026-10-21 · Gnomad (Felucca fork) · A parent built an easy mode with sounds picked by picture and named knobs, because his kids couldn't use the full interface. "I wanted something they could actually play" *show-and-tell*
- [Optimist #118](https://github.com/w0ts/optimist/issues/118) · 2026-10-29 · Optimist 0.2 · Parents ask for stripped-down firmware so children don't dig through options. "so he can have fun without too much digging around"

### 9.4 Help in context on the device

**Implied need:** Users can't find out on the device what the selected item or screen does.

**Recurs:** Occasional · 2 users · 4 threads · Felucca, Sloop.  **Skiff:** Addressed: one line of hint says what to do next (DESIGN.md rule 11, citing [Felucca D#88](https://github.com/hugelton/Felucca/discussions/88)), and SHIFT's map shows every control's job (DESIGN.md rule 4).

- [Felucca D#88](https://github.com/hugelton/Felucca/discussions/88) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Help text for the selected item would demystify the engines and speed up learning. "context-specific help on each menu item would be fantastic" *footer hints shipped in 1.5*
- [Sloop #4](https://github.com/isod89/sloop-fm1/issues/4) · 2026-10-05 · Sloop ~2.2 · Learning with an assistant means repeatedly asking what the screen shows; asks for a read-only status command. "Currently it must repeatedly ask what the hardware screen shows." *accepted for protocol v6*

### 9.5 Try the firmware before installing it

**Implied need:** Users can't tell whether a firmware's workflow suits them before flashing it.

**Recurs:** Occasional · 2 users · 1 thread · Skiff.  **Skiff:** Addressed: Try Skiff runs the firmware in the browser ([Skiff #18](https://github.com/illuminus5/skiff/issues/18)).

- [Skiff #18](https://github.com/illuminus5/skiff/issues/18) · 2026-10-17 · Skiff 1.3.1 · Asked for a browser emulator to see whether the workflow clicks before flashing. "it is quite useful to mess around with it prior to installing it" *done: Try Skiff*

## 10. Sounds and presets

### 10.1 Build, name and store your own drum kits

**Implied need:** Users can't assemble, name and recall their own kits, or play slices comfortably from the keys.

**Recurs:** Frequent · 6 users · 8 threads · Felucca, Sloop, Hortator.  **Skiff:** Not raised in Skiff here: since 2.0 a DRUM kit can play a user sample slot, a sample per lane (README › Engines).

- [Felucca D#99](https://github.com/hugelton/Felucca/discussions/99) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Wants to import a kit as one WAV of hits; the workaround is the SLICE engine. *declined for DRUM; SLICE workaround*
- [Hortator #29](https://github.com/DeadActive/hortator/issues/29) · 2026-11-11 · Hortator ~0.26 · Only single sounds and whole projects save; wants several kits inside one project. "Sorry if I'm missing something obvious" *open*
- [Sloop #178](https://github.com/isod89/sloop-fm1/issues/178), [Sloop #220](https://github.com/isod89/sloop-fm1/issues/220), [Sloop #251](https://github.com/isod89/sloop-fm1/issues/251) · 2026-10-19 · Sloop 2.7.1-2.8.5 · Custom kit pads keep factory names, empty pads don't look empty, and pad roles are fixed. "a kit made of my own samples hard to navigate" *open*
- [Sloop #58](https://github.com/isod89/sloop-fm1/issues/58) · 2026-10-07 · Sloop ~2.3 · Keys are too close together to finger-drum slices; wants to choose each slice's key. "my fingers are way too fat to hit keys that close" *closed without comment*

### 10.2 Find the right sound faster

**Implied need:** Users cycle through the whole preset list, or have to go back to HOME, to find a sound.

**Recurs:** Recurring · 5 users · 8 threads · Felucca, Sloop, Clipper, h1.  **Skiff:** Not raised in Skiff: SAVE › PRESETS LIST filters by type across engines, and FAV lists favourites (README › Find a sound by type).

- [Felucca D#90](https://github.com/hugelton/Felucca/discussions/90) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Wants preset categories rather than cycling the whole library. "instead of cycling through the entire library" *fixed in 1.4*
- [Sloop #95](https://github.com/isod89/sloop-fm1/issues/95), [Sloop #136](https://github.com/isod89/sloop-fm1/issues/136), [Clipper #2](https://github.com/isod89/clipper-fm1/issues/2) · 2026-10-10 · Sloop 2.5-2.6, Clipper 1.1 · The engine knob only jumps through a type-sorted list; users want sort, filter, a per-track type lock and favourites. "as the list is sorted by type it doesnt really help" *Clipper fixed in 1.3; Sloop: stay tuned*
- [h1 #70](https://github.com/jakehandy/h1/issues/70) · 2026-11-24 · h1 0.3.x · Drum instruments are spread across the instrument list. "Sometimes I am juggling between the three looking for just drum sounds" *open*
- [Felucca D#94](https://github.com/hugelton/Felucca/discussions/94) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Presets could only be changed on HOME; wants to switch sound from SEQ and other pages. "presets can only be changed from HOME" *fixed in 1.0.4*

### 10.3 Balance and route single drum sounds

**Implied need:** Users can't set each drum sound's level and sends without editing velocity step by step or turning everything else down.

**Recurs:** Recurring · 3 users · 7 threads · Skiff, Felucca.  **Skiff:** Partly addressed: since 1.4 EDIT › SAMPLES sets level and sends per sample ([Skiff #21](https://github.com/illuminus5/skiff/issues/21)); lane LEVEL past 100 % is noted ([Skiff #86](https://github.com/illuminus5/skiff/issues/86)).

- [Felucca D#97](https://github.com/hugelton/Felucca/discussions/97) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Only the whole drum track's volume could be set. "balance the kick, snare, hi-hats, etc. within the kit" *fixed in 1.1.5*
- [Felucca D#149](https://github.com/hugelton/Felucca/discussions/149) · 2026-10-07 · Felucca 1.0.5 · Reverb on everything but the kick needs per-sound sends. "Usualy you do not want to have reverb on a kick" *no reply*
- [Skiff #21](https://github.com/illuminus5/skiff/issues/21) · 2026-10-18 · Skiff 1.3.2 · Every sample at 100 % meant fixing levels by velocity step by step. "needs to be edited via Velocity step by step" *fixed in 1.4: EDIT › SAMPLES*
- [Skiff #86](https://github.com/illuminus5/skiff/issues/86) · 2026-11-01 · Skiff 2.1.1 · Making a clap louder means turning up to seven other lanes down; proposed levels past 100 %. "Its a lot to get a louder clap." *noted*

### 10.4 More room and freedom to store your own sounds

**Implied need:** Users run out of user preset slots, can't save where they want, or can't start a sound from scratch.

**Recurs:** Recurring · 3 users · 4 threads · Felucca, Sloop, Melodee.  **Skiff:** Not raised in Skiff: 32 user sounds (README › At a glance); FM6 has INIT from a bare sine (README › FM6 from scratch).

- [Felucca D#164](https://github.com/hugelton/Felucca/discussions/164) · 2026-10-08 · Felucca 1.1.5 · Uses the FM-1 as an expander and wants more than 32 user presets. *flash full*
- [Melodee D#73](https://github.com/keremimo/melodee/discussions/73) · 2026-10-24 · Melodee 1.5 · Wants to save over preset locations as on stock, with Program Change across engines. "save sounds on/over the preset location, like in the original fm1 fw" *open*
- [Sloop #17](https://github.com/isod89/sloop-fm1/issues/17) · 2026-10-05 · Sloop ~2.2 · A new user sound must start from a factory preset of that engine; asks for INIT and an engine choice. "to create a new user preset, you have to find a system preset" *closed without comment*

### 10.5 Load samples without a computer

**Implied need:** Users can't bring samples onto the unit without a computer.

**Recurs:** Recurring · 3 users · 1 thread · Felucca.  **Skiff:** Not raised in Skiff; USB host is on the wish list ([Skiff #128](https://github.com/illuminus5/skiff/issues/128)).

- [Felucca #117](https://github.com/hugelton/Felucca/issues/117) · 2026-10-07 · Felucca · Wants to browse and import samples from a USB drive on the device. "without requiring a computer or separate transfer process" *declined: one USB port*

### 10.6 Effects as inserts, with more control

**Implied need:** Users can't switch effects between send and insert or reorder them.

**Recurs:** Single · 1 user · 2 threads · Felucca.  **Skiff:** Not raised in Skiff: FX › INSERT adds a second effect per track (README › Features).

- [Felucca #45](https://github.com/hugelton/Felucca/issues/45) · 2026-10-05 · Felucca 1.0.1 · Wanted effects switchable between send and insert, more types, free delay time and a reorderable FX view. "would be really sick for sound design purposes" *a 1.1 topic; closed*

## 11. MIDI and external gear

### 11.1 Map controllers: CCs, MIDI learn and performance messages

**Implied need:** Users can't map their controller to every parameter they need, or keep it in step with the unit.

**Recurs:** Frequent · 10 users · 11 threads · Skiff, Felucca, X0X, LOOM-8, Melodee, h1.  **Skiff:** Open in Skiff: MIDI LEARN holds 10 mappings, and more need new settings storage ([Skiff #129](https://github.com/illuminus5/skiff/issues/129)).

- [Felucca D#103](https://github.com/hugelton/Felucca/discussions/103) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Respond to standard CCs, Program Change and MMC, then allow free assignment. *fixed in 1.1.5; learn later*
- [Felucca D#170](https://github.com/hugelton/Felucca/discussions/170) · 2026-10-08 · Felucca 1.1.5 · Controllers that can't remap their CCs need learn-style mapping. *fixed in 1.5: MIDI LEARN*
- [X0X #15](https://github.com/charlesvestal/fm1-x0x/issues/15) · 2026-10-11 · X0X 1.0.x · Wanted controllers to reach parameters from any screen, and CC out to drive other synths. *fixed in 1.2.0*
- [LOOM-8 #37](https://github.com/charlesvestal/fm1-loom/issues/37) · 2026-11-21 · LOOM-8 0.18 · Asked for CCs for the insert mixes and LFO speed. *fixed*
- [LOOM-8 #31](https://github.com/charlesvestal/fm1-loom/issues/31) · 2026-11-14 · LOOM-8 ~0.17 · A controller's mute pads went out of step when mutes changed on the unit. *fixed in 0.18*
- [Melodee #105](https://github.com/keremimo/melodee/issues/105) · 2026-10-30 · Melodee 1.5.1 · Misses Sloop's per-parameter MIDI learn. "the only thing I miss after coming from Sloop" *changed in nightly*
- [Skiff #129](https://github.com/illuminus5/skiff/issues/129) · 2026-11-11 · Skiff 2.5.1 · Ten learn slots aren't enough to map a controller. "I can´t map everything I want to my controller" *needs new settings storage*
- [Felucca D#198](https://github.com/hugelton/Felucca/discussions/198) · 2026-10-09 · Felucca 1.4-1.5 · Use the FM-1 as a controller, with CC banks on the knobs and DAW transport. *no reply*
- [h1 #47](https://github.com/jakehandy/h1/issues/47) · 2026-11-20 · h1 0.2.2 · Asked for pitch bend, mod wheel, sustain and a velocity limit. *fixed in 0.3.1 and 0.4.0*

### 11.2 Recall sounds over MIDI: Program Change and engine

**Implied need:** Users can't fully recall a track's sound, engine included, from a DAW or a controller.

**Recurs:** Frequent · 7 users · 7 threads · Skiff, Felucca, h1, FMini-1, stock.  **Skiff:** Open in Skiff: choosing the engine over MIDI has no reply ([Skiff #166](https://github.com/illuminus5/skiff/issues/166)); Program Change loads the nth preset of the track's engine (README › MIDI implementation).

- [Felucca D#204](https://github.com/hugelton/Felucca/discussions/204) · 2026-10-09 · Felucca 1.4-1.5 · Wants Program Change per channel; one user called it the only thing keeping the firmware off stage. "This is the only missing feature preventing me from using Felucca live on stage." *works per channel*
- [Felucca D#337](https://github.com/hugelton/Felucca/discussions/337) · 2026-11-26 · Felucca 1.8.x · Program Change picks a preset within the current engine only, so full recall from a DAW is impossible. "This makes full recall of a sound over MIDI impossible." *no reply*
- [Skiff #166](https://github.com/illuminus5/skiff/issues/166) · 2026-11-26 · Skiff 2.7.2 · The same gap filed for Skiff; proposes Bank Select for the engine. *no reply*
- [Synthtopia](https://www.synthtopia.com/content/2026/07/13/m-vave-introduces-fm-1-fm-pocket-synthesizer/) · 2026-07 · stock · Asks for Program Change on the stock firmware. *V13 later added PC*
- [h1 #59](https://github.com/jakehandy/h1/issues/59) · 2026-11-21 · h1 0.3.0 · Instrument and algorithm changes aren't sent over MIDI, so software can't follow which sound the knobs belong to. *open*
- [FMini D#20](https://github.com/ruppert/fmini-1/discussions/20) · 2026-11-04 · FMini-1 2.x · Wants a live mode with 16 presets on MIDI channels for quick switching. "easily switch presets during a live session" *maintainer suggests Program Change and Bank Select*

### 11.3 Send what the sequencer plays out over MIDI

**Implied need:** Users can't record what the FM-1 plays into a DAW as MIDI, or sequence external gear from it.

**Recurs:** Frequent · 7 users · 7 threads · Skiff, Felucca, Hortator, ChoralRoot, fm1-chord.  **Skiff:** Addressed: since 2.2 everything the tracks play goes out on their channels, and an EXT track is MIDI-only ([Skiff #82](https://github.com/illuminus5/skiff/issues/82)).

- [Felucca D#279](https://github.com/hugelton/Felucca/discussions/279) · 2026-10-19 · Felucca 1.6.1 · MIDI out sent only the panel keys, so what the FM-1 plays can't be recorded in a DAW. "So I can't record what the FM-1 plays into a DAW as MIDI" *no maintainer reply*
- [Felucca D#105](https://github.com/hugelton/Felucca/discussions/105) · 2026-10-06 · Felucca 1.0.2-1.0.3 · Wants a track or two that only sequence external gear. *noted for later*
- [Skiff #82](https://github.com/illuminus5/skiff/issues/82) · 2026-10-30 · Skiff 2.0.3 · Wanted sequenced notes out on each track's channel, to record in a DAW or drive other synths. "compose something sitting on a couch in the evening" *fixed in 2.2*
- [Hortator #7](https://github.com/DeadActive/hortator/issues/7) · 2026-10-22 · Hortator ~0.23 · Asked whether drum hits can go out as MIDI notes. *open*
- [ChoralRoot #37](https://github.com/Quixotic7/ChoralRootFM1/issues/37) · 2026-10-31 · ChoralRoot 0.29, fm1-chord · Chord, bass and strum all go out on one channel, which spoils DAW recording. "This makes midi recording for the strum plate practically unusable" *open*

### 11.4 Drive the panel from an external controller

**Implied need:** Users with a bigger controller, or the FM-1 out of reach, can't press its buttons or turn its encoders remotely.

**Recurs:** Frequent · 6 users · 9 threads · Skiff, Sloop.  **Skiff:** Addressed: since 2.2 REMOTE CCs press the 14 buttons, and 2.5 adds relative CCs for the knobs and encoders ([Skiff #90](https://github.com/illuminus5/skiff/issues/90)).

- [fm1-emu #148](https://github.com/joakimeriksson/fm1-emu/issues/148) · 2026-11-05 · various firmwares · Want MPK Mini or SMK-37 keys, pads and knobs mapped to the panel for a roomier FM-1 workflow. "with the same workflow as a real FM-1" *mapping in a PR*
- [Skiff #90](https://github.com/illuminus5/skiff/issues/90) · 2026-11-02 · Skiff 2.1.1 · With the FM-1 across the room, nothing could press REC or any button from a controller. "nothing can press REC — or any panel button — from a controller" *fixed in 2.2 and 2.5: REMOTE*
- [Sloop #118](https://github.com/isod89/sloop-fm1/issues/118), [Sloop #223](https://github.com/isod89/sloop-fm1/issues/223) · 2026-10-11 · Sloop 2.6 / 2.8.1 · Wants all buttons and encoders mapped to CCs because the panel's controls are cramped. "instead of using the little cramped knobs on the device itself" *buttons in 2.7; knobs open*
- [Sloop3 #35](https://github.com/isod89/sloop3-fm1/issues/35) · 2026-11-25 · Sloop 3.4.x · External knobs should act as the seven encoders, keeping their meaning on each page. "a synthesizer with an expandable, context-aware external control surface" *open*
- [Sloop3 #48](https://github.com/isod89/sloop3-fm1/issues/48) · 2026-11-30 · Sloop 3.4.4 · Wants pads to select tracks directly through a remote CC. *open*

### 11.5 Bluetooth MIDI and wireless controllers

**Implied need:** Users can't connect wireless keyboards, phones or M-VAVE's own controllers without extra hardware.

**Recurs:** Frequent · 6 users · 5 threads · Skiff, Felucca, X0X, LOOM-8.  **Skiff:** Declined in Skiff (no promise): Skiff has no Bluetooth, and the flash left is too small ([Skiff #138](https://github.com/illuminus5/skiff/issues/138)).

- [Felucca #17](https://github.com/hugelton/Felucca/issues/17) · 2026-10-04 · Felucca 0.9/1.0 · The stock firmware's Bluetooth MIDI was gone; users wanted it for keyboards and iOS. "would make for great iOS integration" *declined for now: flash and RAM*
- [X0X #52](https://github.com/charlesvestal/fm1-x0x/issues/52) · 2026-11-14 · X0X 1.2.x · Wanted M-VAVE's SMC-Mixer to work out of the box over Bluetooth. *declined*
- [LOOM-8 #29](https://github.com/charlesvestal/fm1-loom/issues/29) · 2026-11-14 · LOOM-8 ~0.17 · The same request for LOOM-8. *declined: flash full*
- [Skiff #138](https://github.com/illuminus5/skiff/issues/138) · 2026-11-14 · Skiff 2.6 · Pairing the SMC-Mixer needs a phone or host box and manual mapping; asked for BLE and a Mackie profile. "requires a phone or external MIDI host box in the middle" *no promise: no Bluetooth*

### 11.6 A MIDI channel per track

**Implied need:** Users can't fit the FM-1's tracks into an existing rig's channel plan.

**Recurs:** Recurring · 4 users · 9 threads · Felucca, Sloop, X0X.  **Skiff:** Not raised in Skiff: MENU › MIDI sets a channel per track, or SEL for the selected track (README › Menu).

- [Felucca D#143](https://github.com/hugelton/Felucca/discussions/143) · 2026-10-07 · Felucca 1.0.5 · Only fixed channel blocks existed; wants each track on any channel. "blocks of contiguous channels is of no help in a DAWless hardware setup" *fixed in 1.6*
- [X0X #8](https://github.com/charlesvestal/fm1-x0x/issues/8) · 2026-10-09 · X0X pre-1.0 · Fixed channels clashed with a live hardware setup. *fixed in 1.0*
- [Sloop #90](https://github.com/isod89/sloop-fm1/issues/90), [Sloop #89](https://github.com/isod89/sloop-fm1/issues/89) · 2026-10-09 · Sloop ~2.5 · Users need drums on 10, bass on 2 and so on, and only the selected track listening. "there is no way to use it with external sequencer at the moment" *fixed in 2.6*
- [Felucca D#208](https://github.com/hugelton/Felucca/discussions/208) · 2026-10-09 · Felucca 1.4-1.5 · Playing on a track's channel should select that track so the knobs edit it. *fixed in 1.6: AUTO SELECT*
- [X0X #18](https://github.com/charlesvestal/fm1-x0x/issues/18) · 2026-10-13 · X0X 1.0.x · A one-channel drum source needs both kits on one channel by note range. *declined*

### 11.7 Clock that follows whatever source is present

**Implied need:** Users have to switch the clock source by hand, or get notes when they only wanted clock.

**Recurs:** Recurring · 3 users · 3 threads · Skiff, X0X.  **Skiff:** Open in Skiff: CLOCK AUTO is noted ([Skiff #159](https://github.com/illuminus5/skiff/issues/159)) and was asked again ([Skiff #176](https://github.com/illuminus5/skiff/issues/176)).

- [Skiff #159](https://github.com/illuminus5/skiff/issues/159) · 2026-11-18 · Skiff 2.7 · Wants CLOCK AUTO that follows USB or TRS when pulses arrive. *noted*
- [Skiff #176](https://github.com/illuminus5/skiff/issues/176) · 2026-11-30 · Skiff 2.7.2 · The clock source needs changing by hand; asks for AUTO. "this require manual changes" *no reply*
- [X0X #3](https://github.com/charlesvestal/fm1-x0x/issues/3) · 2026-10-06 · X0X 0.10.1-beta · The master's notes played X0X's parts; asked for a clock-only option. *fixed*

### 11.8 Incoming MIDI that follows the track's scale or chords

**Implied need:** External keyboards and MIDI guitars bypass the scale and chord tools.

**Recurs:** Occasional · 2 users · 2 threads · Skiff, DUB-1.  **Skiff:** Open in Skiff: [Skiff #182](https://github.com/illuminus5/skiff/issues/182), no reply.

- [Skiff #182](https://github.com/illuminus5/skiff/issues/182) · 2026-12-03 · Skiff 2.7.2 · A MIDI keyboard stays chromatic even with SNAP on; wants MIDI IN to follow the track's scale. "its notes stay chromatic even with SNAP enabled" *no reply*
- [fm1-dub #2](https://github.com/sbegueria/fm1-dub/issues/2) · 2026-10-19 · DUB-1 1.3/1.4 · Wanted the firmware to take chords played on a MIDI guitar as its chord. *planned*

## 12. Other

### 12.1 USB audio routing and levels

**Implied need:** Users recording or monitoring over USB can't set its level apart from MASTER, silence the speaker, or route audio the way they need.

**Recurs:** Recurring · 5 users · 6 threads · Skiff, Felucca, X0X, h1, stock.  **Skiff:** Partly addressed: USB LEVEL FIXED keeps USB at full level whatever MASTER does (README › Menu); playing computer audio through the FM-1 was declined ([Skiff #97](https://github.com/illuminus5/skiff/issues/97)).

- [Felucca #20](https://github.com/hugelton/Felucca/issues/20) · 2026-10-04 · Felucca 0.9 · The FM-1 showed up only as MIDI, so audio couldn't be recorded over USB. *fixed in 1.0*
- [X0X #12](https://github.com/charlesvestal/fm1-x0x/issues/12) · 2026-10-11 · X0X 1.0.x · Muting the speaker with MASTER also muted USB audio. *fixed in 1.0.6*
- [Elektronauts #106](https://www.elektronauts.com/t/m-vave-fm-1/252170/106) · 2026-07-27 · stock V13/V14 · The speaker stays on with USB audio, and no setting turns it off.
- [Skiff #97](https://github.com/illuminus5/skiff/issues/97) · 2026-11-03 · Skiff 2.1.1 · Following a video tutorial meant wearing two headphones, since the FM-1 isn't a USB audio output. *declined*
- [h1 #83](https://github.com/jakehandy/h1/issues/83) · 2026-11-30 · h1 0.4.0 · The multichannel output stopped a phone seeing the unit as a microphone; asks for a stereo/stems switch and USB level apart from MASTER. "Keep USB audio levels independent on master volume" *open*

### 12.2 Hardware wishes for a future model

**Implied need:** Users want physical step access and labelled encoders that the current panel lacks.

**Recurs:** Occasional · 2 users · 3 threads.  **Skiff:** Not raised in Skiff (hardware).

- [Elektronauts #655](https://www.elektronauts.com/t/m-vave-fm-1/252170/655) · 2026-10-29 · hardware wish · Wants 16 step buttons, more navigation buttons and larger keys on a future model. "16 dedicated sequencer buttons, so you can hold a step"
- [M-VAVE forum topic 11](https://forum.m-vave.com/topic/11) · 2026-10-23 · hardware wish · Wants small displays labelling each encoder's current job.

### 12.3 Switch firmware from the device

**Implied need:** Users who move between firmwares need a computer each time.

**Recurs:** Single · 1 user · 2 threads.  **Skiff:** Not raised in Skiff.

- [Synthtopia](https://www.synthtopia.com/content/2026/11/23/free-firmware-turns-m-vave-fm-1-into-an-elektron-monomachine-inspired-groovebox/) · 2026-11 · any firmware · Asks to switch firmware from the device instead of reflashing from a computer.
