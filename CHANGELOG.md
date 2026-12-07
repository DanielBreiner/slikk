# Changelog

## Slikk 0.1.0

The first Slikk, from Skiff 2.7.2. Package identity `FM-1_501` (Slikk's are `FM-1_5XY`; Skiff's `FM-1_7XY`).

**Songs**
- SEQ › SONG is a timeline: every track's list as clips in bars, a bar cursor and ranges; copy, cut, paste, delete
  and INSERT edit the lists by bars; RESTs, END (a pass that ends early) and a problem bar that says why an edit
  can't be done.
- Save format: project layout 3 (each song entry keeps its END). Slikk reads Skiff's saves; Skiff can't read
  Slikk's.

**The screen**
- Slikk's mark: the wordmark SLIKK in blocks over the six track colours as a slanted band. On the splash (with
  the version and, dimmed, "from Skiff 2.7.2" and "on Felucca 1.1.5" under it) and as ABOUT's title.
- The power-on light sweep is Slikk's own: two lights from the middle key out to both ends, then the buttons
  swell up and settle as before (the same ~0.7 s).
- One look (SKIFF's), a pixel font, and a relayout of every band: header, cards, panel, footer; dialogs 224 px.
- A sky blue accent only for the one thing active now (the cursor, the knob just turned, the playhead). The next
  item on the EDIT and SEL maps and in NAME is white, not blue; the header's beat pips fill with the beat without
  a blue flash.
- The header: four beat pips and a loop strip instead of bar.beat; WAIT USB in red while waiting for a clock; MIDI
  LEARN as its title; BPM LOCK OFF marked on HOME.
- Messages: every refusal says the reason and the way out together, on one channel, held until you act.
- Names, one each: MOD's destinations in whole words, DRIVE (was DIST), FILTER, SOURCE, ALGORITHM, FREE TAKE,
  DELETE and CLEAR, RESET SOUND; PAN as C / L / R; OFF for GLIDE and TALK at 0; % for SAMPLE and SLICE CUTOFF.
- Cards: every value in one size, gauges on the tile's last rows, bipolar gauges from the centre, dimmed when they
  have no effect now.
- The keys: EDIT's engines and SEL's scales as buttons on the key map, NAME as a phone keypad, SHIFT's keys.
- Removed: the other themes, LARGE, PLAYHEAD.

**FM-1 only**
- The SMK-37 support is gone from the firmware, tools, tests, emulator and web pages.

**Fixes**
- The device build links again (the timeline's positions in 32 bits: the FM-1 has no 64-bit division).
- The SONG and BANK pages no longer read past the song lists to decide when to redraw.
- The web editor shows the device's names and formats; a 2.7 library file keeps its DIST (now DRIVE).
- RAM: the timeline takes 3.2 KB less (5.1 KB of the FM-1's 94 KB free).

**Web**
- The installer, the editor and the emulator show Slikk's mark, and share a tab icon of it.
- The Learn manual (Skiff's) is gone for now.

**Tools**
- `tools/preflight/`: the checks before an install on a real FM-1 (GO / CHECK / STOP).
- `tools/elfinfo.py`: sizes from the ELF without binutils.
