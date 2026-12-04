# What the owner told us

A synthesis of [interview.md](interview.md), round 1 (2026-12-03). The owner is the fork's main user, so this
outranks every other source in the research.

## Who

- New to Skiff (a few days) and to custom FM-1 firmware. Has seen Groove OS.
- 10–60 minute sessions, on headphones, the FM-1 on its own. MIDI out only to export.
- Jams in every session. Writes songs: right now a chiptune video-game soundtrack, four instruments so far.
- **Thinks in FL Studio:** patterns arranged in a DAW's arrangement view. Also plays a Yamaha keyboard.
- Does the least sound design, partly because FM synthesis feels very difficult.

## The defining moment

> Composing in Skiff is quite difficult, so I struggled a lot. Then I kind of gave up, exported the whole thing as
> MIDI and continued in FL Studio on my laptop.

**The fork's success test:** the owner finishes a song like the chiptune soundtrack on the FM-1, without leaving
for FL Studio.

## Where the friction comes from, in the owner's words

1. **Composing (arranging a song) is the blocker.** The ideal is close to FL Studio's arrangement, but simpler:
   features can go if the result is more straightforward. The owner sometimes performs the arrangement live on
   the FM-1 ("an awesome feature, but needs some love") and then tries to rebuild it in FL's arrangement view.
   *So the wish is to perform an arrangement and capture it as the song.* In FL the owner makes **one pattern per
   instrument**: a song's building block is a track's pattern placed in time, not a section holding every track.
2. **State you can't see:**
   - **Saving.** Work was lost, and the owner doesn't know whether there is an autosave or how saving works.
   - **TAKE.** It's loved ("jam, then keep it if you like it"), but you can't see what will be kept before
     keeping it.
3. **Too much reading, too little relevance.** The SHIFT map (HOME held) shows a lot that isn't relevant to the
   moment, and it had to be looked up. HOME and the "navbar" (both the header and the footer) need a rethink of
   what they show.
4. **Consistency for muscle memory.** The same action should be the same gesture everywhere, and the same UI
   patterns should repeat from screen to screen.
5. **FM sound design** is avoided as too hard. Lower priority, but on the list.

My first guesses about the friction were wrong (see the [README](../README.md)), and this list replaces them.

## Facts behind the friction

**How saving works today** (from the code: [song-model.md](../01-inventory/song-model.md) §1, C28). None of this
is shown on screen.
- **There is an autosave.** The session (sounds, mix, song lists, scenes) is written about 2 s after the transport
  stops, once nothing sounds and no button is held, and at most once every 20 s. RESTORE LAST, on by default,
  brings it back at power-on. Switching off while playing, or within that window, loses the latest edits.
- **Projects are 4 slots, A–D,** written only by an explicit SAVE › PROJECT, and only while stopped.
- **Patterns are not in projects.** They sit in one pool of 64 shared by every project, and are written on the
  same quiet-stop rule. Editing a pattern in one project changes it in every other project that uses it.

**Groove OS's take preview** (what the owner calls ghost notes; [manual: play, record, keep](https://www.groove-os.com/manual/play-record-keep)):
- With REC off, the notes you play appear as **outlined notes** on the track's clip and play along with the loop.
- A **TRYING** tag shows while that's going on.
- SAVE keeps them, HOME + REC throws them away, and pressing REC keeps them and goes on recording.
- Groove OS is a paid firmware ($29) with 8 tracks, scenes and a song page of up to 32 sections, each with its own
  length and repeats ([groove-os.com](https://www.groove-os.com/),
  [Synth Anatomy](https://synthanatomy.com/2026/10/groove-os-turns-the-m-vave-fm-1-into-an-8-track-groovebox.html)).
  Worth studying further as the closest direct reference.

## What lines up with the other research

- **Capturing a performance as the song** is the most requested missing feature across devices, and no box with
  a song list does it yet ([song-arrangement.md](../03-patterns/song-arrangement.md)).
- **No insert, move or delete that closes the gap** in Skiff's song today: rearranging means re-setting every
  entry on every track ([song-tasks.md](../01-inventory/song-tasks.md) d–f). That fits "composing is the blocker".
- **Other Skiff users want the same thing.** A new user following the "spooky song" tutorial found a sequence
  per track unintuitive and asked for one timeline that goes from verse to chorus
  ([Skiff #97](https://github.com/illuminus5/skiff/issues/97), open; upstream calls it a bigger change and has no
  plans for it). Song building is the top complaint across FM-1 firmwares: 117 users
  ([pain-points.md](../02-community/pain-points.md)).
- **The SHIFT map lists every control on the page.** The owner reads that as too much and mostly irrelevant
  ([screens.md](../01-inventory/screens.md), the SHIFT map).

## Priorities this suggests (to confirm with the owner)

1. **Composing:** a simple arrangement modelled on a DAW's, plus capturing a live performance into it.
2. **Visible state:** whether the work is saved; what a take will keep (a preview of the notes, as in Groove OS).
3. **Consistency:** a small set of gestures and screen patterns, the same everywhere.
4. **Showing less:** HOME, the header and the SHIFT map show what matters now, with less to read.
5. **Approachable sound design,** FM above all. Later.
