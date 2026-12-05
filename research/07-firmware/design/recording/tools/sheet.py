#!/usr/bin/env python3
"""sheet.py OUT.png COLS SCALE path.ppm [path.ppm ...]  -> a grid of renders (dark gap)"""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', '..', 'tools', 'screens'))
from library import rppm, write_png
out, cols, S = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
paths = sys.argv[4:]
GAP = 10
imgs = [rppm(p) for p in paths]
cw, ch = 240 * S, 240 * S
cols = min(cols, len(imgs))
rows = (len(imgs) + cols - 1) // cols
W = cols * cw + (cols + 1) * GAP; H = rows * ch + (rows + 1) * GAP
px = bytearray(b'\x30\x30\x30' * W * H)
for n, (w, h, p) in enumerate(imgs):
    ox = GAP + (n % cols) * (cw + GAP); oy = GAP + (n // cols) * (ch + GAP)
    for y in range(h * S):
        src = p[(y // S) * w * 3:(y // S + 1) * w * 3]
        line = b''.join(src[x * 3:x * 3 + 3] * S for x in range(w))
        o = ((oy + y) * W + ox) * 3
        px[o:o + len(line)] = line
write_png(out, W, H, bytes(px))
print(out, W, H)
