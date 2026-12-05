#!/usr/bin/env python3
"""Sheets for this design doc: renders (SKIFF_<id>.ppm, as build/screens/ppm has them) side by side, each labelled.

    python3 sheet.py OUT.png [--scale N] [--crop Y0:Y1] [--cols N] DIR:ID:LABEL ...

--crop keeps rows Y0..Y1 of each render (the header: 0:24; the header and the HOME lanes' top: 0:80).
Labels: capitals, digits and . : - / + ( ) # = > only (a 5x7 font here: PIL is not installed).
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'tools', 'screens'))
from library import rppm, write_png

F = {  # 5x7, rows top to bottom
 'A': '01110 10001 10001 11111 10001 10001 10001', 'B': '11110 10001 10001 11110 10001 10001 11110',
 'C': '01110 10001 10000 10000 10000 10001 01110', 'D': '11110 10001 10001 10001 10001 10001 11110',
 'E': '11111 10000 10000 11110 10000 10000 11111', 'F': '11111 10000 10000 11110 10000 10000 10000',
 'G': '01110 10001 10000 10111 10001 10001 01111', 'H': '10001 10001 10001 11111 10001 10001 10001',
 'I': '01110 00100 00100 00100 00100 00100 01110', 'J': '00111 00010 00010 00010 00010 10010 01100',
 'K': '10001 10010 10100 11000 10100 10010 10001', 'L': '10000 10000 10000 10000 10000 10000 11111',
 'M': '10001 11011 10101 10101 10001 10001 10001', 'N': '10001 11001 10101 10011 10001 10001 10001',
 'O': '01110 10001 10001 10001 10001 10001 01110', 'P': '11110 10001 10001 11110 10000 10000 10000',
 'Q': '01110 10001 10001 10001 10101 10010 01101', 'R': '11110 10001 10001 11110 10100 10010 10001',
 'S': '01111 10000 10000 01110 00001 00001 11110', 'T': '11111 00100 00100 00100 00100 00100 00100',
 'U': '10001 10001 10001 10001 10001 10001 01110', 'V': '10001 10001 10001 10001 10001 01010 00100',
 'W': '10001 10001 10001 10101 10101 10101 01010', 'X': '10001 10001 01010 00100 01010 10001 10001',
 'Y': '10001 10001 01010 00100 00100 00100 00100', 'Z': '11111 00001 00010 00100 01000 10000 11111',
 '0': '01110 10001 10011 10101 11001 10001 01110', '1': '00100 01100 00100 00100 00100 00100 01110',
 '2': '01110 10001 00001 00010 00100 01000 11111', '3': '11111 00010 00100 00010 00001 10001 01110',
 '4': '00010 00110 01010 10010 11111 00010 00010', '5': '11111 10000 11110 00001 00001 10001 01110',
 '6': '00110 01000 10000 11110 10001 10001 01110', '7': '11111 00001 00010 00100 01000 01000 01000',
 '8': '01110 10001 10001 01110 10001 10001 01110', '9': '01110 10001 10001 01111 00001 00010 01100',
 '.': '00000 00000 00000 00000 00000 01100 01100', ':': '00000 01100 01100 00000 01100 01100 00000',
 '-': '00000 00000 00000 11111 00000 00000 00000', '/': '00001 00010 00010 00100 01000 01000 10000',
 '+': '00000 00100 00100 11111 00100 00100 00000', '(': '00010 00100 01000 01000 01000 00100 00010',
 ')': '01000 00100 00010 00010 00010 00100 01000', '#': '01010 01010 11111 01010 11111 01010 01010',
 '=': '00000 00000 11111 00000 11111 00000 00000', '>': '01000 00100 00010 00001 00010 00100 01000',
 ' ': '00000 00000 00000 00000 00000 00000 00000',
}
BG, FG, GAP = b'\x30\x30\x30', b'\xd0\xd0\xd0', 10


def text(px, W, x, y, s, sc=2):
    for ch in s.upper():
        for r, row in enumerate(F.get(ch, F[' ']).split()):
            for c, bit in enumerate(row):
                if bit == '1':
                    for dy in range(sc):
                        o = ((y + r * sc + dy) * W + x + c * sc) * 3
                        px[o:o + 3 * sc] = FG * sc
        x += 6 * sc


def main():
    a = sys.argv[1:]
    out, a = a[0], a[1:]
    sc, crop, cols = 2, None, 0
    while a and a[0].startswith('--'):
        if a[0] == '--scale': sc = int(a[1])
        if a[0] == '--crop': crop = tuple(map(int, a[1].split(':')))
        if a[0] == '--cols': cols = int(a[1])
        a = a[2:]
    items = []
    for it in a:
        d, i, lab = (it.split(':', 2) + [''])[:3]
        w, h, p = rppm(os.path.join(d, 'SKIFF_%s.ppm' % i))
        y0, y1 = crop or (0, h)
        items.append((w, y0, y1, p, lab))
    cols = cols or len(items)
    rows = (len(items) + cols - 1) // cols
    cw = max(it[0] for it in items) * sc
    chh = max(it[2] - it[1] for it in items) * sc
    lh = 22 if any(it[4] for it in items) else 0
    W = cols * cw + (cols + 1) * GAP
    H = rows * (chh + lh) + (rows + 1) * GAP
    px = bytearray(BG * W * H)
    for n, (w, y0, y1, p, lab) in enumerate(items):
        ox = GAP + (n % cols) * (cw + GAP)
        oy = GAP + (n // cols) * (chh + lh + GAP)
        for y in range((y1 - y0) * sc):
            sy = y0 + y // sc
            src = p[sy * w * 3:(sy + 1) * w * 3]
            line = b''.join(src[x * 3:x * 3 + 3] * sc for x in range(w))
            o = ((oy + y) * W + ox) * 3
            px[o:o + len(line)] = line
        if lab:
            text(px, W, ox, oy + chh + 5, lab)
    write_png(out, W, H, bytes(px))
    print(out, W, H)


if __name__ == '__main__':
    main()
