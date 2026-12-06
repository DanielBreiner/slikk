# Building Slikk

The build makes three files in `build/`:

| File | What |
| --- | --- |
| `felucca.bin` | the firmware app |
| `loader/ota.bin` | the update loader |
| `felucca.fwsc` | the installable package (app + loader) |

## Prerequisites (macOS)

- Python 3 with Pillow and fontTools: `pip3 install Pillow fonttools` (the UI font and icons are
  rasterised at build time)
- Docker Desktop. The JieLi toolchain is Linux x86-64 only; the build runs each tool in a
  `linux/amd64` `debian:bookworm-slim` container (Rosetta on Apple silicon). Keep the source
  tree in a folder Docker can share, e.g. under `/Users`.
- The JieLi Linux toolchain (clang 4.0.1 for pi32v2, from JieLi's package server):

  ```
  tools/get_toolchain.sh            # installs to ~/.jieli/toolchain
  ```

- The JieLi AC79 SDK (Apache-2.0). The package uses three of its files
  (`cpu/wl82/tools/uboot.boot`, `cfg_tool.bin`, `cfg/eq_cfg_hw.bin`); they are not part of this tree.

  ```
  git clone --depth 1 --branch AC79NN_SDK_V1.2.1_2023-12-13 \
      https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK.git ~/fw-AC79_AIoT_SDK
  ```

- Node.js (optional, for the web tests).
- Emscripten (optional, `emcc`: the browser emulator, `web/emu/`).

On Linux x86-64 the toolchain runs natively and Docker is not needed.

## Build

```
./build.sh
```

`JIELI_TOOLCHAIN` and `AC79_SDK` override the default locations
(`~/.jieli/toolchain`, `~/fw-AC79_AIoT_SDK`).

`./build.sh --release 0.1.0` makes a release build: the package identity becomes `FM-1_501`
(Slikk's 5XY, X.Y of the version; Skiff's are 7XY, Felucca's 9XY) and the version string `v0.1.0`; the package is
`build/slikk-0.1.0.fwsc`, and
`build/release-1.2/` holds what a release ships: the package, the app
(`slikk-0.1.0-app.bin`), `SHA256SUMS`, the samples' attributions (`ATTRIBUTION.txt` for the CC0 sets,
`ATTRIBUTION-BREAKS.txt` for SLICE's BREAK and FUNK), `LICENSE`, `LICENSING.md` and
`LICENSES/` (the package contains Apache-2.0 SDK files, so the licence texts travel with it).
`web/make_site.py build/slikk-0.1.0.fwsc 0.1.0 OUT` makes the GitHub Pages site from it: the browser installer, the
editor and the package with its licences.

No build has the USB serial console (MENU > SYSTEM > USB SERIAL), a developer tool: the unit is a plain audio + MIDI
device, as a release (before 2.7 every build but `--release` had it). `./build.sh --console` builds it in, and leaves
out the cast behind the editor's Screen tab (`FELUCCA_CAST=0`), so the FM-1's app still fits its flash. Run the
tests on a default build: a console build's TIMER5 interrupt polls the console too, past its target budget.

Build options (environment, `0` or `1`; defaults in `firmware/src/felucca.c`, `core.h` and `icons.c`, `FELUCCA_CDC`'s
in `tools/build.py`: the host tests build the console in):

| Flag | Default | |
| --- | --- | --- |
| `FELUCCA_FLASH` | 1 | settings, presets and projects in flash |
| `FELUCCA_OTA` | 1 | update entry (needs `FELUCCA_FLASH`) |
| `FELUCCA_CDC` | 0 | USB serial console and MENU > SYSTEM > USB SERIAL (`--console`; `1` keeps the cast too, if it fits) |
| `FELUCCA_CDC_DEFAULT` | 1 | `0`: the console is built in but left out of USB from boot (as MENU > USB SERIAL OFF) |
| `FELUCCA_CAST` | 1 | the FM-1's cast, the editor's Screen tab (`--console`: 0) |
| `FELUCCA_UAC` | 1 | USB audio input (the master output, stereo, 44.1 or 48 kHz) |
| `FELUCCA_UAC_48K` | 1 | `0`: the USB audio input at 44.1 kHz only, as up to 1.0.5.2 (`firmware/src/usb.c`) |
| `FELUCCA_UART` | 1 | TRS MIDI IN |
| `FELUCCA_SLICE` | 1 | the SLICE engine |
| `FELUCCA_ICONS` | 1 | parameter icons on the knob cards |
| `FELUCCA_FM4` | 0 | the retired DIGITAL engine (4-operator FM) instead of its FM6 conversion |

`FELUCCA_USB_LAYOUT` (`0` to `3`, default `0`) picks other USB descriptor layouts for testing; see
`firmware/src/usb.c`.

## Samples

The CC0 instrument samples that the SAMPLE engine uses are in `assets/samples-cc0/`
(Versilian Studios, see `ATTRIBUTION.txt` there). `tools/fetch_cc0.py` downloads them
again from the source repositories. Without that folder the build still works, with no
instrument sets in the SAMPLE engine and no PIANO in SLICE (the PIANO set's middle C): they play a plain sine
at the note's pitch instead, and the screen says NO SAMPLE.

## Browser emulator

```
./build.sh
web/emu/build.sh
python3 -m http.server -d build 8790        # open http://localhost:8790/emu/ (the page loads ../panel.js)
```

`web/emu/felucca_web.c` builds the firmware's sources as the host tests do, against a simulated FM-1, and
Emscripten compiles it to WebAssembly (`build/emu/felucca.wasm`, with `index.html`, `worklet.js` and the font in `fonts/`). The page
keeps the flash's storage sectors (projects, user presets, settings) in the browser. Not emulated: USB (audio,
MIDI out, the editor, updates), TRS MIDI and the user sample slots. A site `web/make_site.py` makes has it at
`try/` (it copies `build/emu` there: build it with `EMU_PREVIEW=0` after the release build); Skiff's runs at
<https://illuminus5.github.io/skiff/try/>. It is Felucca's, after X0X's: <https://hugelton.github.io/Felucca/webapp/try/> runs Felucca.

## Tests

```
tests/run_tests.sh
```

Runs the host tests and, with Node.js, the web page tests (and, with Emscripten too, the browser emulator's). Run it after `./build.sh`
(it uses `build/` and needs `AC79_SDK` set as for the build). The suites cover flash storage,
user presets, projects of every format, backup, the keys and knobs, MIDI (USB, TRS, clock,
control), USB audio, the update entry and loader, the command-line installer, the UI (the real
drawing code against stubs: every screen in every palette is rendered and checked for clipped or
overlapping text; PNGs land in `build/ui_new/`), every engine (DRUM, NOISE, PHYS, FM6, SLICE, the
DIGITAL conversion), the chord keys, the modulation matrix, the FX layer, the reverbs, the SLICER
and swing. With `DAISYSP` pointing at a DaisySP checkout, the PHYS models are also compared with
their floating-point originals; without it that test is skipped.

The regression suite (`tests/regress.c`) renders every engine and preset and compares a
hash of each render with `tests/golden.txt`; it also checks levels, voices and the CPU
cost (`tests/cpu_baseline.txt`, `tests/target_budget.txt`). After an intended change of
the sound, `GOLDEN_UPDATE=1 sh tests/run_tests.sh` rewrites the hashes; `BUDGET_UPDATE=1`
does the same for the cost files. The UI renders (`tests/ui_render.c`) do the same for the screen: a hash of every
picture in `tests/ui_golden.txt`, rewritten by `UI_GOLDEN_UPDATE=1` after an intended change of the look.

What a change costs in flash and RAM: build the commit before it in a folder of its own (`git archive`), then
`python3 tools/size_diff.py OLD/build/felucca.elf build/felucca.elf` lists the sections, symbols and source files
that grew or shrank.

## Before an install: preflight

Before a build goes onto a real FM-1, run the preflight. It compares this tree with the build on the unit and says
GO, CHECK (read the listed lines first) or STOP (do not install):

```
python3 tools/preflight/preflight.py                  # against the last --installed, else v2.7.2
python3 tools/preflight/preflight.py --base v2.7.2    # against a given tag or commit
```

After installing, record what is on the unit, so the next preflight compares against it:

```
python3 tools/preflight/preflight.py --installed
```

It checks:

- the device build's own checks and the package (identity, CRCs, the loader marker, the loader's size and whether it
  changed);
- the full host test suite;
- your saved data across the update (the base saves projects, patterns, song lists, settings and a user preset; this
  build reads them all back and must rewrite nothing on its first boot), and what going back would lose;
- flash, RAM and storage room against their limits and the base;
- CPU per sound;
- the hardware sources (hal/, loader/, app.ld) as the FM-1 compiles them.

The report is `build/preflight/report.md`. It needs a Python with Pillow (or `PREFLIGHT_PYTHON`). Without the JieLi
toolchain and the SDK, the device build and the parts that need it are skipped.

## Install

Use the web installer in Chrome or Edge:
<https://hugelton.github.io/Felucca/webapp/installer/>. It installs the released package.

From the command line (needs `pip3 install mido python-rtmidi`):

```
python3 tools/fm1_install.py build/felucca.fwsc
python3 tools/fm1_install.py --info          # identity of the connected FM-1
```

Or, to install your own build from the web installer, make a local copy of the site and open it from `localhost`
(Web MIDI needs a secure context):

```
python3 web/make_site.py build/felucca.fwsc dev /tmp/felucca-site
cd /tmp/felucca-site && python3 -m http.server 8000
# open http://localhost:8000/webapp/installer/
```

Installing firmware is at your own risk. If an install fails and the FM-1 no longer
starts, recovery needs [FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter).
