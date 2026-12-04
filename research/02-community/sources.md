# Sources consulted

Phase 2 of the [research](../README.md), 2026-12-03: every source looked at for [pain-points.md](pain-points.md) and
[requests.md](requests.md), useful or not, so that the search is not repeated. GitHub issues (open and closed, with
comments) were downloaded with `gh issue list --state all`, Discussions (with comments and replies) with
`gh api graphql`; web pages were read with a fetch tool.

**In numbers:** 42 GitHub repositories with issues or Discussions read or triaged (about 1,660 issues and 246
Discussions; another 17 repositories checked and found empty), plus the forum and web sources in section 3
(the 1,299-post Elektronauts thread, the 871-post sequencer.de thread, 18 M-VAVE forum topics, the KVR and Hacker News
threads, 8 magazine articles with their comments, the titles of 192 YouTube videos and 28 of their descriptions).

## 1. Gaps: what was not reached, and how to continue

- **Web search ran out.** The web-search budget (shared by all research agents in the session) was used up after 4
  queries, so none of the planned searches ran: "FM-1 song mode", "Felucca song mode", "Felucca chain patterns",
  "Sloop FM-1 song", "Skiff firmware FM-1", "FM-1 menu diving", "FM-1 sequencer", "FM-1 confusing", subreddit searches,
  and the MusicRadar, Gearnews, CDM, Sonicstate and Bedroom Producers Blog reviews. A follow-up session can run them.
- **Reddit** (r/MVaveFM1, the main FM-1 community; r/synthesizers, r/groovebox, r/WeAreTheMusicMakers) could not be
  fetched: blocked by the fetch tool's policy, and not worked around. Known r/MVaveFM1 threads are listed under "Blocked, empty or not reached" in section 3.
- **lines (llllllll.co), ModWiggler and Gearspace** answered HTTP 403 (the Gearspace FM-1 thread
  https://gearspace.com/threads/m-vave-fm-1.1465371/ too).
- **YouTube comments** and **Discord servers** (FM-1 firmware Discords, Melodee's) were not reachable.
- **Felucca's later Discussions** often have no maintainer reply: the maintainer stepped back in mid-October
  ([Felucca D#230](https://github.com/hugelton/Felucca/discussions/230)).
- **The firmware ecosystem is larger than this sweep.** The catalogue at https://fm1-editor.com/firmware/ lists dozens
  of firmwares; those with song or arrangement features whose trackers were not located or read are listed in 2.5.

## 2. GitHub

### 2.1 Upstream and the main firmwares

| Repository | What it is | Read | Useful? |
|---|---|---|---|
| [illuminus5/skiff](https://github.com/illuminus5/skiff/issues) | Skiff, the firmware this fork comes from | 154 issues, 309 comments, all read; Discussions are off | Very: the main source, with the maintainer's replies for every Skiff status |
| [hugelton/Felucca](https://github.com/hugelton/Felucca) | Felucca, Skiff's parent | 101 issues (198 comments) and 193 Discussions (276 comments and their replies), all read | Very: Skiff's DESIGN.md cites many of them |
| [isod89/sloop-fm1](https://github.com/isod89/sloop-fm1/issues) | Sloop 2.x, four-track live groovebox with a song of four sections | 247 issues (225 comments), all read | Very: song/section save model, tap vs hold, legibility |
| [isod89/sloop3-fm1](https://github.com/isod89/sloop3-fm1/issues) | Sloop 3, per-track patterns arranged in song lines | 49 issues (28 comments), all read | Yes: song playback position, pattern mute, 3.x navigation |
| [isod89/clipper-fm1](https://github.com/isod89/clipper-fm1/issues) | Clipper, an experimental synth from Sloop | 66 issues (67 comments), skimmed, about 25 read | A little |
| [charlesvestal/fm1-x0x](https://github.com/charlesvestal/fm1-x0x/issues) | X0X, 909/808/303 groovebox (a Felucca fork) | 42 issues (94 comments), all read | Yes: sequencer, MIDI, one-song storage |
| [charlesvestal/fm1-loom](https://github.com/charlesvestal/fm1-loom/issues) | LOOM-8, eight-track groovebox after the OP-XY, scenes and songs | 40 issues (111 comments), all read | Very: the richest song threads outside Skiff and Sloop |
| [jakehandy/h1](https://github.com/jakehandy/h1/issues) | handy-1, layer-based groovebox with song parts | 37 issues (87 comments), all read | Very: dense UX feedback, song mode reactions |
| [DeadActive/hortator](https://github.com/DeadActive/hortator/issues) | Hortator, Felucca-based | 32 issues (35 comments), all read | Yes: discoverability, holds, mutes |
| [keremimo/melodee](https://github.com/keremimo/melodee) | Melodee (renamed Tessera), firmware with a sequencer and song sections | 92 issues (291 comments) and 25 Discussions (39 comments), all read | Yes: sequencer editing, legibility, song sections, jam log |
| [m-vave/fm1_open](https://github.com/m-vave/fm1_open/issues) | M-VAVE's open SDK and stock "FM1 Open" firmware | 23 issues (22 comments), all read | A little: mostly SDK and licensing |
| [sbegueria/fm1-dub](https://github.com/sbegueria/fm1-dub/issues) | DUB-1, generative dub firmware | 10 issues (20 comments), all read | A little |
| [w0ts/optimist](https://github.com/w0ts/optimist/issues) | Optimist, modular firmware from SLOOP/Felucca | 339 issues: the 284 by its author are cloud-build logs (skipped); the 55 by users were read | Some: #142 is a detailed song-mode critique |

### 2.2 Instruments, tools and smaller firmwares

| Repository | Read | Useful? |
|---|---|---|
| [Quixotic7/ChoralRootFM1](https://github.com/Quixotic7/ChoralRootFM1/issues) (chord machine) | 64 issues (148 comments) | Yes: song-chain request, save/project, knob consistency |
| [ruppert/fmini-1](https://github.com/ruppert/fmini-1) (Minimoog emulation) | 14 issues (39 comments), 24 Discussions (26 comments) | Some: pattern switching, presets |
| [charlesvestal/fm1-amb](https://github.com/charlesvestal/fm1-amb/issues) (generative ambient) | 12 issues (15 comments) | Little: battery level, save error |
| [eatyourgreensstudio-dotcom/karma-fm1](https://github.com/eatyourgreensstudio-dotcom/karma-fm1/issues) | 3 issues (17 comments) | Yes for #3 (patterns saved identical) |
| [ferluht/fm1-sampler](https://github.com/ferluht/fm1-sampler/issues) | 6 issues | Little |
| [math0ne/fm1-chord](https://github.com/math0ne/fm1-chord/issues) | 3 issues | One MIDI point |
| [zvenson/zp12](https://github.com/zvenson/zp12/issues) (SP-12 attempt) | 3 issues | Nothing |
| [joakimeriksson/fm1-emu](https://github.com/joakimeriksson/fm1-emu) (emulator) | 47 issues (98 comments), 4 Discussions; triaged | Little: song export (D#147), learning each firmware (#80) |
| [joakimeriksson/fm1-dock](https://github.com/joakimeriksson/fm1-dock/issues) | 39 issues; triaged | Little |
| [charlesvestal/fm1-base](https://github.com/charlesvestal/fm1-base/issues) | 20 issues; triaged | #41 (firmwares ignore panel labels) |
| [zvenson/dinghy](https://github.com/zvenson/dinghy/issues), [jbschooley/Virtual-FM-1](https://github.com/jbschooley/Virtual-FM-1/issues), [jahlib/sloop-fm1-go](https://github.com/jahlib/sloop-fm1-go/issues) | 5, 2 and 1 issues | Nothing, except Virtual-FM-1 #1 (Ableton export) |
| [aroum/fm1-custom-fw](https://github.com/aroum/fm1-custom-fw) (resource hub), [cicloid/awesome-fm-1](https://github.com/cicloid/awesome-fm-1) (curated list) | 14 and 1 issues; READMEs read for links | No UX evidence; useful directories of firmwares and venues |

### 2.3 Final sweep of further repositories (read by title, relevant threads in full)

| Repository | Issues | Used |
|---|---|---|
| [charlesvestal/fm1-fomni](https://github.com/charlesvestal/fm1-fomni/issues) (chord harp) | 7 | #7 (no saved sessions), #8 (auto-save vs SAVE) |
| [j0kerpack/InfeKt-FM1](https://github.com/j0kerpack/InfeKt-FM1/issues) (VA polysynth with patterns) | 18 | #3, #4, #6, #8, #9 (play mode, holds, session restore, no song mode, hidden features) |
| [Quixotic7/RemoteFM1](https://github.com/Quixotic7/RemoteFM1/issues) (remote app) | 12 | #6 (screen readers), #17 (manuals in the app) |
| [konsumer/fm1buddy](https://github.com/konsumer/fm1buddy/issues) (touchscreen companion) | 24 | #84 (song library on SD), #116 (saved states per firmware) |
| [benny-sparra/fm1-dx7-patch-importer](https://github.com/benny-sparra/fm1-dx7-patch-importer/issues) (editor and firmware catalogue) | 70 | #219 (finding firmwares), #583 (learning path); the rest are catalogue submissions and V16 editor work (#334, #510) |
| [FicusFicusov/CoralFlower](https://github.com/FicusFicusov/CoralFlower/issues), [jazzyrhythmer/rhythmer](https://github.com/jazzyrhythmer/rhythmer/issues) | 13, 1 | Screen-reader requests (#9, #1) |
| [RahelPuest/tonic-fm1](https://github.com/RahelPuest/tonic-fm1/issues), [ekhve/Doinua](https://github.com/ekhve/Doinua/issues), [charlesvestal/fm1-ctl](https://github.com/charlesvestal/fm1-ctl/issues), [FartyPants/fm1-nachtfahrt](https://github.com/FartyPants/fm1-nachtfahrt/issues), [ocean/FM-SWITCH](https://github.com/ocean/FM-SWITCH/issues), [kurogedelic/FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter/issues), [AL-255/FM-1-RE](https://github.com/AL-255/FM-1-RE/issues) | 1, 30, 3, 7, 1, 6, 2 | Nothing (maintainer notes, the author's own design stories, install and recovery) |

### 2.4 Checked and empty (no issues or Discussions)

juanjiant-bit/JIANT (JIANT FM, which has a song mode: evidence only from forums), mateusz-michalik/beatlab-fm1
(5 pull requests only), Jelipon542/sloop-fm1, ChanceTheMaker/sloop-fm1-sim, VYBN3D/VYBN-fm1, vandalismcode/grus,
tensor-programming/fm1-t1, emilystgeist/fiendbox, NorfolkHacker/braindancer, larkindom/Jigantic,
johnnyclem/neon-expander_fm1, aviron3/fm-1, chrisdiana/fm1-flip, Catnip233/sloop-editor-desktop,
vv7r/sloop-fm1-emulator, jandhshultz/AMBER, Dr-Saff/crescent.

### 2.5 Found but not opened

- Repositories: Quixotic7/MvaveFM1Unbricker, simonjohansson/fm1-emulator, genkigenki/fm1-to-smk37,
  chadthornton/outrigger, Ninjathune-Human/Fm1, jaak-stjaaques/whywhywhy, saulofilho/synth-firmware,
  kennx/sloop-fm1-tab5, boysclubcabo-prog/tour-sloop-fm1, boysclubcabo-prog/surf-sloop-fm1, weavejam/JIANT (a mirror),
  ehn96/Falua, charlesvestal/fm1-reader (the screen reader), isod89/openpocket and manuaguirre9/ultrarig (other devices).
- Firmwares named in forums or catalogues with song, scene or arrangement features whose trackers were not found or
  not read: Groove OS and Baud Girl's FM-1+VA (closed source), Polly, TONIC, Expander, ELECTRO DRUM/SIX, Sillage,
  Tonitor, Wanderer, PERF-1, MOONDAW, PIGEON, Ketch and Kawa Tracker (trackers), MC-1, Golana DZ, FM1-TRAX, Felucca 8
  Patterns, Compás, Big Beat Studio BB1/BB-37/BB-BOB, Rhythmer OS, RAVE FM 2, CHOPPAH, FIZZ, Vallée, KUBYZ BREAKER,
  Shrub, Elixir.
- Community docs not read: FM-1 Easy Guide https://pingywon.github.io/fm1-easy-guide/, the FM-1 learning handbook
  https://www.learnfm1.top, FM-1 Firmware Atlas https://wero1414.github.io/atlas-fm-1/, fm1-guide
  https://fuleo.github.io/fm1-guide/, the developers' wiki https://fm1-dev.github.io/wiki/, Program SLX
  https://programslx.app.

### 2.6 Per-repository detail: which threads were used and which had nothing

#### Skiff
- the downloaded dump: all 154 illuminus5/skiff issues read in full (open and closed, with comments). The primary source; very useful.
- the downloaded dump: same corpus, used for comment permalinks and authors.
- the downloaded dump: empty (Skiff has no Discussions).
- README.md and DESIGN.md (song, list, chain, scene and PERFORM sections): read only to interpret song complaints, not used as evidence.
- `gh release list` and `gh release view` for illuminus5/skiff v1.4, v2.0–v2.0.3, v2.1, v2.2, v2.5, v2.6, v2.7, v2.7.1, v2.7.2: used to confirm which release fixed what and to spot fixes not linked in threads (FREE TAKE and KEEP SENDS in 2.5; the 2.7 README notes for #124 and #128).
- Issues with no UX content (not used as entries): audio/DSP bugs (#19, #41, #94, #101, #106, #107, #110, #111, #118, #119), install/flash/hardware (#23, #59, #64, #83, #96 chip part, #102, #112, #156, #168), crashes and start-up (#126, #147, #149, #158, #160), pure feature or sound requests without a UX angle (#1, #2, #4, #14, #16, #17, #24, #35, #36, #38, #53, #74, #75, #78, #89, #100, #116, #120, #121, #122, #125, #146, #174, #177, #181), withdrawn (#91), and editor connection (#50).

#### Felucca issues
- the downloaded dump: all 101 hugelton/Felucca issues with comments, read in full. Main source.
- the downloaded dump: used only for comment permalinks and authors.
- Issues read with no UX content (install, flash, hardware, DSP, build or protocol): #1 (source release), #13 (return to stock via installer), #25 (GM kit zone mapping), #26 (ARP REPEAT feature, done 1.0), #32 (rollback tool not finding device), #33 (TRS MIDI disabled in 0.9; one comment kept, see #82), #61 (boot brick from 0.9 data), #64/#65/#66 (editor protocol and plugin architecture), #67 (macOS USB audio descriptors; folded into #20), #118 (48 kHz USB), #120/#318 (web installer serving old version), #180 (BASS+ distortion), #211 (crash, unreproduced), #224 (dotted delay values; user error after reinstall), #276-#278 (filed in wrong repo), #281/#282 (host tests), #293-#295 (usb.c, moved to felucca-bsp), #296 (installer error message misleading, installer-side only), #303 (wrong project), #304 (FM6 AMS math), #321 (TRIO click), #324/#329 (return to V15/V16), #339/#343 (newer-panel display and brick), #345 (crackle with external clock).
- Referenced but not in this corpus: Felucca GitHub Discussions #70, #113, #114, #238, #239 and the "Ideas" category, where the maintainer sent feature ideas from about 1.1.5 on (see the #155 reply). These likely hold more song and workflow requests than the issues.

#### Felucca Discussions
- the downloaded dump: all 193 hugelton/Felucca discussions, read in full (the only source used). Raw JSON the downloaded JSON checked for structure only (no comment permalinks available).
- Threads with entries above (useful): D#3, D#5, D#18, D#68, D#70, D#71, D#72, D#73, D#74, D#75, D#76, D#77, D#78, D#79, D#80, D#81, D#83, D#84, D#85, D#88, D#89, D#90, D#91, D#92, D#93, D#94, D#97, D#98, D#99, D#103, D#105, D#108, D#112, D#122, D#127, D#128, D#129, D#130, D#131, D#133, D#134, D#136, D#138, D#140, D#143, D#149, D#150, D#153, D#156, D#159, D#162, D#164, D#165, D#167, D#169, D#170, D#173, D#175, D#178, D#184, D#186, D#188, D#190, D#196, D#198, D#199, D#200, D#204, D#205, D#207, D#208, D#209, D#214, D#215, D#217, D#220, D#221, D#223, D#225, D#228, D#229, D#233, D#235, D#238, D#253, D#259, D#261, D#263, D#268, D#279, D#280, D#286, D#287, D#288, D#291, D#292, D#297, D#298, D#301, D#306, D#323, D#326, D#331, D#337.
- Counted as same-as only (duplicates of entries above): D#202, D#248 (per-track MIDI channels), D#257 (held-note param changes), D#206 (per-sample FX sends), D#332 (RudimentSeq fork; MIDI out of sequencer, same as D#279), D#239 (theme editor request; a "function over looks" counterpoint noted under D#184), D#187 (LFO tempo divisions, same as D#154), D#116 and D#107 (.syx import, editor already does it).
- DESIGN.md citations: D#80, D#83, D#84, D#88, D#91, D#112, D#128, D#130, D#134 all have entries above.
- Considered, nothing UX-relevant (one line each):
  - D#4 TRS MIDI Q (already supported); D#7 microtonal MIDI idea; D#9 sync sweep how-to (answered with an existing route); D#14 USB audio Q; D#19 hi-hat sound; D#24 SMK-37 port; D#30 Jangada fork show-and-tell (mentions Sloop layers/autosave); D#36 connection/install issue; D#43 606/808 drums; D#60 AI PR policy; D#62 demo videos (none planned; README); D#86 stable param IDs (architecture; old projects load); D#87 voice budget (DSP); D#95 more ARP modes (feature, shipped 1.1.5); D#96 thanks; D#101 web emulator (shipped 1.0.4); D#104 DSP extensions; D#106 samples over USB Q; D#109 changelog (release notes); D#110 Bluetooth host; D#113 48 kHz USB audio; D#114 USB-drive instruments (hardware); D#115 FM-1 speaker as PC output; D#125 CPU overclock; D#132 mod matrix routing (sound); D#135 LED idle animation (cosmetic); D#139 USB host for keyboards; D#141 second CPU core; D#142 MT-32; D#144 Bluetooth Q; D#145, D#146, D#147 synthesis ideas; D#151 reverb quality (DSP; HALL in 1.4); D#154 LFO sync/retrig/polarity (sound feature, shipped 1.4); D#161 kid show-and-tell; D#163 community promotion; D#166 AI announcement; D#168 DX7 bank import (sound feature; one user could not find SEND BANK, then resolved); D#171 firmware hub; D#174 SMK-37 flash log; D#176, D#177 reverb/lo-fi FX; D#185 generative control layer (idea, no reply); D#189 FM6 params (already done); D#201 SMK-37 port; D#203 editor sample-rate options; D#210 inter-track chord following (compositional idea, no reply); D#212 LED dimming (shipped 1.6); D#213 humanize (shipped 1.6); D#216 more drum kits; D#219 firmware chooser; D#222 slicer LFO destination; D#226 tape echo / delay timing (sound, overlaps D#175); D#227 FM drum kit; D#230 maintainer slows down (context: explains unanswered later threads); D#241 expose PLAY/REC to an editor; D#249 granular FX; D#250 resample idea; D#252 chord octave spread; D#260 MPE; D#270 aftertouch/velocity sources; D#272, D#273 SDK licensing; D#274 cannot revert to stock (install); D#275 scale request; D#283 CPU instruction timings; D#284 Modular One fork; D#285 off-topic ("Tuna" instruments); D#290 unclear release Q; D#299 mod wheel Q (unanswered); D#300 MIDI learn bug report; D#305 OPLBend Tracker fork (LSDJ-style SONG/CHAIN/PHRASE, a different song model; no UX feedback); D#307 VM concept; D#308 Galaxia SDK; D#327 MIDI CC out draft; D#333 empty pointer; D#340 developer wiki; D#341 Program SLX learning exercises (community learning tool); D#342 Jr-106 fork.

#### Sloop, Sloop 3, Clipper
- isod89/sloop-fm1 issues, the downloaded dump (247 issues, all read): the main source; rich on the song/section save model, tap-vs-hold, legibility and sequencer editing. About 40% of threads are install/USB-audio/flash-chip/crash reports, skipped per the brief.
- isod89/sloop3-fm1 issues, the downloaded dump (49 issues, all read): useful for Sloop 3's per-track song (song playback from the current line, pattern mute, tempo per section), 3.x navigation regressions (wrapping selectors, settings via hold, quantise split) and legibility. Many audio-level and install threads skipped.
- isod89/clipper-fm1 issues, the downloaded dump (66 issues, skimmed; ~25 read in full): little song content (#68, #49). Useful for the tap threshold fix (#24), button backlight (#34), preset filter fix (#2), MIDI mapping (#62) and docs (#57). Mostly sound/MIDI/install otherwise.
- the downloaded JSON, the downloaded JSON, the downloaded JSON: used only for comment permalinks and dates.
- README of isod89/sloop-fm1 and isod89/sloop3-fm1 (gh api .../readme): read ONLY to understand the song/section model (SAVE layer keys, quick chain, SONG screen, per-track patterns in 3.x); not used as evidence.
- DESIGN.md (grep for "Sloop"): to confirm which Sloop issues are cited (#1, #46 under "a tap never flashes a layer screen"; #10, #33, #62 under "nothing is shown only on an LED"; #20 under "never lose a jam"). All six have entries above.

#### X0X, LOOM-8, fm1_open, h1, Hortator, DUB-1, beatlab
- the downloaded dump: all 42 X0X issues, read in full. Useful for SEQ, MIDI and some SONG (#7, #11, #26, #56). Skipped as non-UX: #1 (303 engine), #2 (brightness freeze), #4 (USB audio), #6 (firmware hub), #10/#21 (dual-core misreads; only one LED note kept), #14 (break filter), #17 (save crash), #20 (crash loop), #22 (Juno engine), #31 (303 filter sound), #32 (serial MIDI hardware mod), #34/#35/#38/#41/#46/#55/#57 (install, rescue, flash chip), #44 (LFOs), #51 (delay jitter).
- the downloaded dump: all 40 LOOM-8 issues, read in full. Richest source for SONG (#1, #2, #28, #41, #42). Skipped: #6 (samples page detection), #7 (macOS USB audio), #9 (delay timing), #15 (knit stereo), #21/#27 (install), #33 (Bluetooth headphones), #36 (custom wavetables), #46/#47 (envelope features), #51 (resampling, declined for space), #52 (LFO destinations).
- the downloaded dump: all 23 fm1_open issues, read in full. Mostly SDK, licensing and updater threads. UX only in #8, #10, #13 (the only direct complaint about the stock/Open UI), #15, #18, #30. Skipped: #1, #3, #4, #9, #11, #12, #16, #19-#23, #25, #26, #28, #29.
- the downloaded dump: all 37 h1 issues, read in full. Very useful: dense UX feedback from a few heavy users, and song mode (#57, #65, #79, #84). Skipped: #25 (install report), #30 (user error), #31/#48 (echo bug), #46 (docs out of date), #54/#72 (USB host keyboard compatibility), #66 (CPU overload), #81 (power-on pop), #82 (velocity/pressure feature), #88 (SMK-37 port).
- the downloaded dump: all 32 Hortator issues, read in full. Useful for discoverability (#1, #16, #21, #28, #29, #30), modifiers (#2/#8, #3), live mutes (#11). Skipped: #12 (SMK-37), #13 (user samples), #14 (dotted delay), #18/#20/#26 (flash chip, rescue), #19 (panning), #22 (USB audio), #24 (LFO to maps), #25 (hardware knob crosstalk), #27 (SPP/continue sync), #32 (output level), #33 (newer screens).
- the downloaded dump: all 10 DUB-1 issues, read in full. Generative firmware, little UX: #9, #10, #11, #16, #18, #2. Skipped: #3 (tempo range, scales, filters; fixed 1.4.0), #12/#14 (flash chip, install), #19 (newer screens).
- mateusz-michalik/beatlab-fm1 (gh api): 0 issues; 5 pull requests only (translations, a lesson proposal). Nothing to extract.
- READMEs via gh api (interpretation only, not evidence): charlesvestal/fm1-loom (scenes and song exist), charlesvestal/fm1-x0x (patterns chained into a song, changes wait for end of bar), jakehandy/h1 (SONG parts via PLAY held + OCT+/OCT-/EDIT).

#### Melodee, Optimist and the smaller repositories
- keremimo/melodee issues (the downloaded dump, all 70+ threads read; crash/flash/build/DSP threads skimmed): rich UX source; main points on sequencer editing, readability, track setup, live controls; one song-page remark (#39).
- keremimo/melodee Discussions (the downloaded dump, all read): best song material (D#77 sections, D#124 scene launch/jam log), plus D#84 piano-roll complaints. Melodee Discord: https://discord.gg/x2CQ4tHvjQ (from #76); maintainer also points to the "mvave fans discord" (#8).
- w0ts/optimist user issues (the downloaded dump): most threads are cloud-build configs (no UX). Useful: #142 (detailed song-mode critique and proposal), #233/#234, #97/#123, #104, #129, #134, #265, #288. #295 points to the developers' wiki https://fm1-dev.github.io/wiki/ (profile of firmwares; Choosing-a-Base page).
- Quixotic7/ChoralRootFM1 issues (all read): song mode request #52, project/save #7/#12/#80, many feedback and knob-consistency items; comparisons with Orchid by one user. References Reddit threads on r/MVaveFM1 (#27, #30) and Discord feedback (#62).
- ruppert/fmini-1 issues + Discussions (all read): pattern switching request (D#35, #1), sequencer gaps, preset/save confusion; praise for simple navigation.
- charlesvestal/fm1-amb (all read): generative firmware; only battery indicator (#9) and save-error-on-new-flash (#10) relevant; requests to play/edit sounds declined by design.
- math0ne/fm1-chord (3 issues): one MIDI channel point (#2).
- eatyourgreensstudio-dotcom/karma-fm1 (3 issues, all read): #3 song pattern-save confusion; #2 screen-reader testing of song screens.
- zvenson/zp12 (3 issues): editor can't connect after USB name change; screen-reader request; nothing about the sequencer.
- ferluht/fm1-sampler (6 issues): #3 octave indication and loop-length controls; rest install/licence.
- joakimeriksson/fm1-emu issues + Discussions (triaged ~40 titles, read the UX-related ones): D#147 song export workflow, #148 controller mapping, #80 learning each firmware; rest emulator/plugin technical.
- joakimeriksson/fm1-dock (triaged all; read UX ones): #154 dropouts on menu change, #156 wrong knob mapping, #104 discoverability, #146 kids' firmwares list, #77/#149 SMK keys.
- charlesvestal/fm1-base (triaged): #41 (firmwares don't match panel labels); rest platform/BLE dev.
- zvenson/dinghy (5 issues): developer/hardware only, nothing useful.
- jbschooley/Virtual-FM-1 (2 issues): #1 Ableton export proposal.
- jahlib/sloop-fm1-go (1 issue): install docs only, nothing useful.
- aroum/fm1-custom-fw issues (triaged): directory additions, polyphony specs, Ableton Link feasibility; nothing on UX.
- cicloid/awesome-fm-1 issues (1 issue): catalogue entry, nothing useful.
- README of aroum/fm1-custom-fw (fetched via gh api): catalogue of firmwares in Felucca, SLOOP, FoMni families and independents; per-firmware Reddit announcement threads on r/MVaveFM1 (e.g. LOOM-8 https://www.reddit.com/r/MVaveFM1/comments/1xamjef/, Rhythmer OS https://www.reddit.com/r/MVaveFM1/comments/1xpi65w/, PERF-1 walkthrough https://www.reddit.com/r/MVaveFM1/comments/1y8jlpu/, RAVE FM https://www.reddit.com/r/MVaveFM1/comments/1y2bljc/), SMK-37 hub https://genkigenki.github.io/smk37/; links RESOURCES.md for community hubs (not fetched).
- README of cicloid/awesome-fm-1 (fetched): "Communities" section lists r/MVaveFM1 https://www.reddit.com/r/MVaveFM1/, Elektronauts thread https://www.elektronauts.com/t/m-vave-fm-1/252170 (workflow discussion), Gearspace https://gearspace.com/threads/m-vave-fm-1.1465371/, KVR https://www.kvraudio.com/forum/viewtopic.php?t=632127, Hacker News https://news.ycombinator.com/item?id=49994065, Plugg Supply forum post. Docs worth a look: FM-1 Easy Guide https://pingywon.github.io/fm1-easy-guide/, FM-1 learning handbook (Felucca/SLOOP) https://www.learnfm1.top, FM-1 Firmware Atlas https://wero1414.github.io/atlas-fm-1/, fm1-guide sequencer tutorial https://fuleo.github.io/fm1-guide/; YouTube "Can the FM-1 make a full song?" https://www.youtube.com/watch?v=a3yb4juRSuE. Firmwares it tags with song/scene/arrangement features (worth checking for song UX threads): SLOOP, Felucca, Skiff, Tessera, KARMA, LOOM-8, Polly, MC-1, JIANT FM, Big Beat Studio BB1/BB-37, Ketch and Kawa Tracker (trackers), MOONDAW, PERF-1, PIGEON, Golana DZ, FM1-TRAX, Felucca 8 Patterns, Compás, Rhythmer OS, RAVE FM 2, CHOPPAH.

## 3. Forums, magazines and video

#### Added in the final sweep
- https://www.kvraudio.com/forum/viewtopic.php?t=632127 (KVR, "M-VAVE FM-1 (Tiny Yamaha DX7 Clone)", 23 posts on 2 pages,
  July to November 2026): useful for the stock firmware (step scrolling not obvious, documentation, a gap between
  chained patterns).
- https://news.ycombinator.com/item?id=49994065 (Hacker News, on the FM-1 reverse-engineering write-up, 50 comments):
  one menu-diving remark; the rest about hardware and sampling.
- https://gearspace.com/threads/m-vave-fm-1.1465371/: HTTP 403.
- One further web search for song-mode threads: refused, budget used up.

#### Searches
- WebSearch "M-VAVE FM-1 Felucca firmware" — failed; search budget exhausted.
- WebSearch "llllllll.co FM-1 Felucca" — failed (budget).
- WebSearch "M-VAVE FM-1 review" — failed (budget).
- WebSearch "FM-1 custom firmware Sloop Skiff" — failed (budget).
- Not run because the budget was gone:
  - "FM-1 song mode", "Felucca song mode", "Felucca chain patterns", "Sloop FM-1 song", "Skiff firmware FM-1"
  - "FM-1 menu diving", "FM-1 sequencer", "FM-1 confusing"
  - subreddit searches
  - MusicRadar, Gearnews, CDM, Sonicstate, BPB review searches
  - To cover these, raise CLAUDE_CODE_MAX_WEB_SEARCHES_PER_SESSION or run them in a follow-up.

#### Elektronauts (very useful; main corpus)
- https://www.elektronauts.com/t/m-vave-fm-1/252170 — the whole thread, 1,299 posts, downloaded via /raw/252170?page=1..14. This is the richest source for legibility, menu diving, button labels, LOOM-8 song mode and the Jiant/Elixir/Shrub/H1 exchanges.
- https://www.elektronauts.com/raw/258024 — moderator policy topic on custom-firmware discussion. Not UX.
- https://www.elektronauts.com/categories — fine, used to find categories.
- https://www.elektronauts.com/c/the-lounge/other-gear/l/latest.json pages 0-5 — only the main FM-1 thread found.
- https://www.elektronauts.com/c/the-lounge/7/l/top.json?period=yearly — no FM-1 titles.
- https://www.elektronauts.com/tag/m-vave — 404.
- https://www.elektronauts.com/c/other-gear/ — 404.

#### sequencer.de (very useful; German)
- https://www.sequencer.de/synthesizer/threads/m-wave-fm-1.179253/ — pages 1-34, 871 posts. The old slug redirected (301); fetched with redirects followed. Rich on ergonomics, labels, stock sequencer, ELECTRO DRUM/SIX pattern design and performances.

#### M-VAVE official forum (useful; official V16/Open feedback)
- https://forum.m-vave.com/ — a JavaScript-only app, empty through WebFetch.
- Read through the API instead:
  - topic lists: /bbs/api/forum/topics?currentPage=1..2&pageSize=50
  - each topic: /bbs/api/forum/topics/{id}
  - replies: /bbs/api/forum/topics/{id}/replies
  - The `page` and `current` parameters are ignored; `currentPage` works.
- Topics used: 4, 11, 16, 17, 19, 21, 23, 30, 39, 43, 73, 80, 96, 107, 121, 123, 124, 129.
  - 16, 30, 73, 80, 96 and 107: not useful (hardware wishes, install/freeze, other).

#### Synthtopia (moderately useful; comments)
- https://www.synthtopia.com/content/2026/07/13/m-vave-introduces-fm-1-fm-pocket-synthesizer/ — stock launch comments (sequencer vs Volca, PC request, positive "dedicated button per category").
- https://www.synthtopia.com/content/2026/11/09/155951/ ("What's all the hype") — little UX; one bigger-screen wish.
- https://www.synthtopia.com/content/2026/11/23/free-firmware-turns-m-vave-fm-1-into-an-elektron-monomachine-inspired-groovebox/ — knobs criticism; on-device firmware switch request. No song talk.
- https://www.synthtopia.com/content/2026/10/20/m-vave-officially-opens-fm-1-firmware-to-developers-with-new-workbench-sdk/ — one "lost track of releases" comment.
- https://www.synthtopia.com/content/2026/11/03/how-to-vibe-code-your-own-firmware-for-the-m-vave-fm-1-synthesizer/ — "half-baked workflow", can't find tutorials, choice confusion.
- https://www.synthtopia.com/content/tag/m-vave/ and /page/2/ — article index only. These articles were not fetched individually: KickSide/SideKick, TrimUI, InfeKt, preview site, Shrub, S1Vave, 4 engines, SMK-37, Offworld.

#### Synth Anatomy (moderately useful)
- https://synthanatomy.com/2026/07/m-vave-fm-1-review-low-budget-pocket-fm-ynthesizer-with-iconic-sounds.html — stock review: sequencer basics, undocumented bank combo and CC map, cheap knobs. Comments cover persistence of sequences and lost simplicity.
- https://synthanatomy.com/2026/10/m-vave-fm-1-a-budget-friendly-dx-7-style-desktop-fm-polysynth.html — V16 8x8 arrangement description; no user pain.
- https://synthanatomy.com/2026/10/groove-os-turns-the-m-vave-fm-1-into-an-8-track-groovebox.html — Groove OS song features; one "doesn't save anything" comment.
- https://synthanatomy.com/tag/m-vave — index (FM-2 announcement, FM1 Open); not further useful.

#### YouTube (titles via oEmbed for 192 video IDs linked from the forum corpus; 28 watch-page descriptions read; comments not reachable)
Useful:
- h4fKogTJYTc — Skiff 2.2 song from scratch; song parts.
- lGI8oTQF5E8 — Skiff 2.1; "Arrange: the song list, a new pattern, the mutes"; black keys added on request #74.
- WkHyM8XQ7gA — Skiff 1.2 tour; Patterns and SONG, TAKE/UNDO.
- AoaLlatBon4 — BIG UMAMI Skiff walkthrough; "makes sense", song making.
- AYSbjTfbBkw — BIG UMAMI Sloop 2.6; beat lost via pattern menu.
- 24OsyV_bixM — BIG UMAMI; which firmware to install.
- c2sSxVVMzxQ — Polly arranger.
- a3yb4juRSuE — stock "full song" made in Ableton.
- Pe8HbGxPizs — TONIC song mode.
- ZWg9dwYAo7o — JIANT tutorial; song mode, variations, chaining.
- eQU5jiRFW8U and uOBAUPsPaNg — Expander song library and firmware switching.
- WOjvFdw5KMA, Pd4Bm6JvtkU, En7lYeFrhkk — AIKellogg: Big Screen mirror; V16 8x8 grid; V16 guide PDF.
- wkTwWGTxmf4 — Sloop 2.2 tour; two-hand layer lock changed.
- EzFknmhtKZk — Felucca first look; 4 project slots.
- iRJ3LvhcW8w — stock chaining positive.
- 2puO1fV6Wi4 — AudioPilz tier list; firmware glut.
- TCQH-Cp4v-k — Groove OS "pocket DAW" review; chapters only.

Little UX:
- g0MQwvhUXPU — NatLife on V16 vs custom firmware.
- yedcHP3jy5s — Sloop first go.
- bQ5bzyUWAgY — Melodee 1.6.
- o-TCXMbQ5Lw — LOOM-8 jam.
- XEK4VhsYwCE — Felucca 0.9 jam.
- hmYPh5CYtWw, jfuoEBIUsEE, vwTrmuCVwWU, MCXwxWctG28.

Not reachable:
- https://www.youtube.com/@Skiff-fm1/videos — consent wall; not accepted.
- https://www.youtube.com/feeds/videos.xml?user=Skiff-fm1 — 404. The channel-id RSS (UCCwu64dSAV4-vEFmRbe4ugQ) was not tried.

#### Blocked, empty or not reached
- **Reddit** — blocked by the fetch tool's policy, not bypassed:
  - https://old.reddit.com/r/MVaveFM1/top.json
  - https://www.reddit.com/r/MVaveFM1/top/.json
  - https://www.reddit.com/r/MVaveFM1/comments/1xg3hdu/sloop_281_chopping_notes/
- **r/MVaveFM1 thread ids** seen in other corpora but not fetchable: 1x05njg (melodee_012), 1wyna5t (felucca_v10_parameters), 1xg3hdu, 1x00i7m (ghoulbox), 1x02re2 (enough_verb), 1xrsqhw (arcade_rat), 1y69bg8, 1wz48t7 (unbricking).
- **Not attempted** (need search to find threads): r/synthesizers, r/groovebox, r/WeAreTheMusicMakers.
- **HTTP 403:**
  - https://llllllll.co/tag/fm-1
  - https://llllllll.co/latest.json
  - https://www.modwiggler.com/forum/
  - https://gearspace.com/board/
- https://www.kvraudio.com/forum/ — index reachable; no FM-1 thread found without search; not browsed deeper.
- **404:**
  - https://www.gearnews.com/tag/m-vave/
  - https://bedroomproducersblog.com/tag/m-vave/
- https://cdm.link/tag/m-vave/ — only an unrelated ocarina-app article.
- MusicRadar, Sonicstate, retailer summaries — not reached (need search).
- Discord invite links (FM-1 firmware servers) — not accessible.
