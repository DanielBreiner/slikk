# Composing prototype (model C)

A browser sketch of the song design in [03-interactions.md](../../04-composing/03-interactions.md), on a drawn FM-1.
It is JavaScript, not the firmware: the sound is a few simple chiptune voices, and only the song screens, the part
view, PERFORM and the composing gestures work.

## Run it

From the repository root:

```
python3 -m http.server 8765 --bind 127.0.0.1
```

Then open http://localhost:8765/research/06-prototype/composing/ (it needs a server, because it loads the panel
and fonts from `web/`). Add `#screen` to the address to see only the screen, full size.

The example song loads first. SAVE saves to the browser's local storage; **Example song** and **Empty project**
start again.

## What was checked (2026-12-04, by driving the controls from the console)

- Play from the cursor's section, the playhead and the header position; SELECT zooms SONG ⇄ SECTION.
- K1 picker: parts preview as you turn; NEW and COPY wait for OCT+; OCT− cancels and puts the old part back.
- REC into a new part from the part view (PLAY there loops the section); REC on an empty cell makes a part.
- Notes played with REC off are outlined (TRYING); HOME+SAVE keeps them, HOME+REC drops them.
- HOME+OCT− / HOME+OCT+ copy and paste sections, HOME+PRESETS selects more, HOME+EDIT deletes, EDIT+PRESETS
  moves, SAVE held undoes.
- PERFORM locked with HOME+ARP: white keys queue sections, black keys mute at the section's end, REC captures;
  after stop, OCT+ keeps the capture as the song (muted tracks left out, the section renamed, e.g. B').
- SAVE tap saves; the header's square is outlined while there are unsaved changes.

Not checked: how it feels with real hands and ears. That is the next step.
