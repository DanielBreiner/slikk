#!/usr/bin/env python3
"""Before/after sheets for the relayout: the screen library's renders of two trees, side by side.

    python3 tools/screens/compare.py BEFORE_PPM_DIR AFTER_PPM_DIR OUT.png [ID ...]

BEFORE/AFTER are build/screens/ppm folders (SKIFF_<id>.ppm). With no ids, a fixed tour of screens is shown (the
ones every band change touches). Each row is one state: before on the left, after on the right, at 2x. Also prints
how many states changed in all.
"""
import os, sys
sys.path.insert(0, os.path.dirname(__file__))
from library import rppm, write_png

TOUR = ['home_analog', 'page_analog_env', 'page_analog_delay_6', 'page_fm6_operator', 'scene_roll_acid', 'scene_drum',
        'scene_mixer', 'scene_presets', 'scene_menu', 'scene_confirm_project', 'scene_song_tl', 'scene_layer_edit_active']
S = 2           # scale
GAP = 8


def load(d, i):
    p = os.path.join(d, 'SKIFF_%s.ppm' % i)
    return rppm(p) if os.path.exists(p) else None


def main():
    a, b, out = sys.argv[1:4]
    ids = sys.argv[4:] or TOUR
    names = sorted(f[6:-4] for f in os.listdir(b) if f.endswith('.ppm'))
    changed = [i for i in names if load(a, i) != load(b, i)]
    print('%d of %d states changed' % (len(changed), len(names)))
    ids = [i for i in ids if load(a, i) and load(b, i)]
    cw, ch = 240 * S, 240 * S
    pair = 2 * cw + GAP
    cols = 2 if len(ids) > 4 else 1
    rows = (len(ids) + cols - 1) // cols
    W = cols * pair + (cols - 1) * GAP * 3
    H = rows * ch + (rows - 1) * GAP
    px = bytearray(b'\x30\x30\x30' * W * H)
    for n, i in enumerate(ids):
        ox, oy = (n % cols) * (pair + GAP * 3), (n // cols) * (ch + GAP)
        for k, d in enumerate((a, b)):
            w, h, p = load(d, i)
            x0 = ox + k * (cw + GAP)
            for y in range(h * S):
                src = p[(y // S) * w * 3:(y // S + 1) * w * 3]
                line = b''.join(src[x * 3:x * 3 + 3] * S for x in range(w))
                o = ((oy + y) * W + x0) * 3
                px[o:o + len(line)] = line
    write_png(out, W, H, bytes(px))
    print(out)


if __name__ == '__main__':
    main()
