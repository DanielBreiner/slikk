#!/usr/bin/env python3
"""A grid of screen-library renders as one PNG (no Pillow: tools/screens/library.py's helpers).

    python3 sheet.py PPM_DIR OUT.png [--cols N] [--scale S] [--crop Y0:Y1] ID [ID ...]

An ID is a state id (SKIFF_<id>.ppm in PPM_DIR) or DIR:ID to take it from another folder.
"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'screens'))
from library import rppm, write_png

GAP = 8
BG = b'\x30\x30\x30'


def main():
    a = sys.argv[1:]
    d, out = a[0], a[1]
    a = a[2:]
    cols, s, crop = 3, 2, None
    while a and a[0].startswith('--'):
        k, v = a[0], a[1]
        a = a[2:]
        if k == '--cols': cols = int(v)
        elif k == '--scale': s = int(v)
        elif k == '--crop': crop = tuple(int(x) for x in v.split(':'))
    imgs = []
    for i in a:
        dd = d
        if ':' in i:
            dd, i = i.rsplit(':', 1)
            dd = os.path.join(d, dd)
        w, h, p = rppm(os.path.join(dd, 'SKIFF_%s.ppm' % i))
        if crop:
            p = p[crop[0] * w * 3:crop[1] * w * 3]
            h = crop[1] - crop[0]
        imgs.append((w, h, p))
    cols = min(cols, len(imgs))
    rows = (len(imgs) + cols - 1) // cols
    cw = max(w for w, _, _ in imgs) * s
    ch = max(h for _, h, _ in imgs) * s
    W, H = cols * cw + (cols - 1) * GAP, rows * ch + (rows - 1) * GAP
    px = bytearray(BG * W * H)
    for n, (w, h, p) in enumerate(imgs):
        ox, oy = (n % cols) * (cw + GAP), (n // cols) * (ch + GAP)
        for y in range(h * s):
            src = p[(y // s) * w * 3:(y // s + 1) * w * 3]
            line = b''.join(src[x * 3:x * 3 + 3] * s for x in range(w))
            o = ((oy + y) * W + ox) * 3
            px[o:o + len(line)] = line
    write_png(out, W, H, bytes(px))
    print(out, W, H)


if __name__ == '__main__':
    main()
