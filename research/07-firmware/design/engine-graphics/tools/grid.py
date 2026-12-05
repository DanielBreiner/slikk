#!/usr/bin/env python3
"""A grid of screen renders (240x240 PPMs) as one PNG.

    python3 grid.py OUT.png COLS SCALE FILE.ppm|- ...     (- leaves a cell blank)

Uses tools/screens/library.py's rppm/write_png (no PIL).
"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'screens'))
from library import rppm, write_png

GAP = 6


def grid(out, cols, S, files):
    rows = (len(files) + cols - 1) // cols
    cw = 240 * S
    W = cols * cw + (cols - 1) * GAP
    H = rows * cw + (rows - 1) * GAP
    px = bytearray(b'\xff\xff\xff' * W * H)
    for n, f in enumerate(files):
        if f == '-':
            continue
        w, h, p = rppm(f)
        ox, oy = (n % cols) * (cw + GAP), (n // cols) * (cw + GAP)
        for y in range(h * S):
            src = p[(y // S) * w * 3:(y // S + 1) * w * 3]
            line = b''.join(src[x * 3:x * 3 + 3] * S for x in range(w)) if S > 1 else src
            o = ((oy + y) * W + ox) * 3
            px[o:o + len(line)] = line
    write_png(out, W, H, bytes(px))
    print(out, W, H)


if __name__ == '__main__':
    grid(sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4:])
