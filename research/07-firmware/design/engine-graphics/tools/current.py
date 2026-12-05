#!/usr/bin/env python3
"""Sheets of today's engine pages from a screen-library render (python3 tools/screens/library.py first).

    python3 current.py PPM_DIR OUT_DIR

Writes OUT_DIR/<engine>.png (EDIT 1, EDIT 2, HOME side by side, 2x), bare.png (the 9 engines without a graphic,
both pages, 1x) and good.png (the 4 with one, 1x).
"""
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
from grid import grid

BARE = ['phase', 'lofi', 'trio', 'grain', 'phys', 'drum', 'noise', 'slice', 'drum_x']
GOOD = ['analog', 'wheel', 'fm6', 'voice']


def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    f = lambda i: os.path.join(src, 'SKIFF_%s.ppm' % i)
    for e in BARE + GOOD:
        grid(os.path.join(out, e + '.png'), 3, 2, [f('page_%s_edit_1' % e), f('page_%s_edit_2' % e), f('home_' + e)])
    grid(os.path.join(out, 'bare.png'), 6, 1, [f('page_%s_edit_%d' % (e, k)) for e in BARE for k in (1, 2)])
    grid(os.path.join(out, 'good.png'), 4, 1, [f('page_%s_edit_%d' % (e, k)) for e in GOOD for k in (1, 2)])


if __name__ == '__main__':
    main()
