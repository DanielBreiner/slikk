#!/usr/bin/env python3
"""Three-way sheets of the relayout: the screen library's renders of three trees, side by side.

    python3 tools/screens/compare3.py ORIGINAL_DIR V2_DIR V3_DIR OUT.png ID [ID ...]

Each *_DIR is a build/screens/ppm folder (SKIFF_<id>.ppm). Each row is one state: original, v2 and v3, left to right,
at 2x, with a gap between the states.
"""
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
from library import rppm, write_png

S = 2           # scale
GAP = 8         # between the three of a row
ROW = 16        # between rows


def load(d, i):
    p = os.path.join(d, 'SKIFF_%s.ppm' % i)
    return rppm(p) if os.path.exists(p) else None


def main():
    dirs, out, ids = sys.argv[1:4], sys.argv[4], sys.argv[5:]
    ids = [i for i in ids if all(load(d, i) for d in dirs)]
    cw = 240 * S
    W = 3 * cw + 2 * GAP
    H = len(ids) * cw + (len(ids) - 1) * ROW
    px = bytearray(b'\x30\x30\x30' * W * H)
    for n, i in enumerate(ids):
        oy = n * (cw + ROW)
        for k, d in enumerate(dirs):
            w, h, p = load(d, i)
            x0 = k * (cw + GAP)
            for y in range(h * S):
                src = p[(y // S) * w * 3:(y // S + 1) * w * 3]
                line = b''.join(src[x * 3:x * 3 + 3] * S for x in range(w))
                o = ((oy + y) * W + x0) * 3
                px[o:o + len(line)] = line
    write_png(out, W, H, bytes(px))
    print(out)


if __name__ == '__main__':
    main()
