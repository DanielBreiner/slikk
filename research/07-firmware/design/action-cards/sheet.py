#!/usr/bin/env python3
"""Contact sheets for this design doc: renders (SKIFF_<id>.ppm) in a grid, at 2x, no labels (the README's
captions name them, left to right, top to bottom).

    python3 research/07-firmware/design/action-cards/sheet.py OUT.png COLS [DIR:]id ...

DIR (relative to the repo) defaults to build/screens/ppm. An item '-' leaves a cell empty.
"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../../..'))
sys.path.insert(0, os.path.join(ROOT, 'tools/screens'))
from library import rppm, write_png

S, GAP = 2, 10


def main():
    out, cols, items = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
    rows = (len(items) + cols - 1) // cols
    cw = 240 * S
    W, H = cols * cw + (cols + 1) * GAP, rows * cw + (rows + 1) * GAP
    px = bytearray(b'\x30\x30\x30' * W * H)
    for n, it in enumerate(items):
        if it == '-':
            continue
        d, i = it.split(':', 1) if ':' in it else ('build/screens/ppm', it)
        w, h, p = rppm(os.path.join(ROOT, d, 'SKIFF_%s.ppm' % i))
        ox, oy = GAP + (n % cols) * (cw + GAP), GAP + (n // cols) * (cw + GAP)
        for y in range(h * S):
            src = p[(y // S) * w * 3:(y // S + 1) * w * 3]
            line = b''.join(src[x * 3:x * 3 + 3] * S for x in range(w))
            o = ((oy + y) * W + ox) * 3
            px[o:o + len(line)] = line
    write_png(out, W, H, bytes(px))
    print(out)


if __name__ == '__main__':
    main()
