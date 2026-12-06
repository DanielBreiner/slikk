# Slikk

**A six-track groovebox firmware for the M-VAVE FM-1**, from [Skiff](https://github.com/illuminus5/skiff) 2.7.2 by
illuminus5, which is built on [Felucca](https://github.com/hugelton/Felucca) 1.1.5 by Hügelton Instruments.

Slikk keeps everything Skiff does (fourteen engines, the 64-step sequencer, patterns, songs, PERFORM, the web
editor) and goes its own way from there: SONG as a timeline you edit in bars, a calmer screen, and a save format of
its own. **Skiff's manual describes the rest:** [SKIFF_README.md](SKIFF_README.md) and
[Learn Skiff](https://illuminus5.github.io/skiff/learn/).

Version **0.1.0**. What is new against Skiff 2.7.2: [CHANGELOG.md](CHANGELOG.md).

## Install

Custom firmware, at your own risk. Slikk has no hosted installer yet: install with Python 3 and this repository's
`tools/` folder.

```
pip install mido python-rtmidi
python tools/fm1_install.py slikk-0.1.0.fwsc
```

It takes about two minutes and the FM-1 restarts on Slikk. Over Skiff 2.x it keeps your projects, patterns, songs,
sounds and settings: Slikk reads Skiff's saves. **Going back to Skiff** loses what Slikk saved since (Skiff can't
read Slikk's patterns, projects, song lists or autosave; they stay in flash and come back with Slikk). Take a backup
in the editor first.

The unit still shows up over USB as "Felucca", as Skiff does, so every installer and editor finds it; its update
loader is Skiff's, byte for byte, and its screen still says SKIFF INSTALLER during an install.

**Back to the official firmware, or an FM-1 that does not start:** as Skiff's
([SKIFF_README.md](SKIFF_README.md#install), [If the FM-1 does not start](SKIFF_README.md#if-the-fm-1-does-not-start)).

## Before an install: preflight

Every build is checked against the one on the unit before it goes on: the device build, the package, the full test
suite, your saved data across the update, flash, RAM, storage and CPU, and the hardware sources.
[BUILDING.md](BUILDING.md#before-an-install-preflight).

## Build from source

[BUILDING.md](BUILDING.md): the toolchain, the JieLi AC79 SDK, `./build.sh` (writes `build/felucca.fwsc`;
`--release 0.1.0` writes `build/slikk-0.1.0.fwsc`) and `tests/run_tests.sh`. How every screen and control behaves:
[DESIGN.md](DESIGN.md). Contributions: [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits

Slikk is Skiff's work and Felucca's before it, with everyone they credit:
[SKIFF_README.md](SKIFF_README.md#credits). If Slikk is useful to you, support Felucca's author:
[sponsoring on GitHub](https://github.com/sponsors/hugelton) or a donation on [itch.io](https://hugelton.itch.io/felucca).

## Licence

Free software: [GPL-3.0-only](LICENSE). Slikk is a modified version of Skiff, itself a modified version of Felucca;
Slikk's changes are marked (fork) or (Slikk) in the sources. The bundled fonts and the ported DSP keep their own
licences ([LICENSES/](LICENSES/)); details in [LICENSING.md](LICENSING.md).

M-VAVE and FM-1 are trademarks of their respective owners. Slikk, Skiff and Felucca are not affiliated with or
endorsed by them, and Slikk is not made or endorsed by illuminus5 or Hügelton Instruments.

Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments (Felucca)<br>
Copyright (C) 2026 illuminus5 (Skiff)<br>
Copyright (C) 2026 Daniel Breiner (Slikk)
