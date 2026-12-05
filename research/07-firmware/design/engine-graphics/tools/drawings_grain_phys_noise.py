#!/usr/bin/env python3
"""Drawings (mockups, not firmware) of the alternatives GRAIN EDIT 2, PHYS EDIT 2 and NOISE EDIT 1 that were not
prototyped: the page's cards come from a real render (build/design/<engine>/SKIFF_<id>.ppm, made by the shots files);
the panel is cleared and drawn here from the engine's maths (no text: the README's captions say what is where).

    python3 drawings_grain_phys_noise.py        (from the repo root, after the pick renders)
"""
import math, os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'screens'))
from library import rppm, write_png

D = os.path.join(ROOT, 'research', '07-firmware', 'design', 'engine-graphics')
SURF, C, TEXT, MID, DIM = (24, 24, 24), (255, 89, 49), (255, 250, 255), (180, 178, 180), (115, 109, 115)
LINE, RAISE, ACC = (44, 44, 44), (56, 56, 56), (57, 153, 255)
GY = 73                                   # the panel's top on the screen (graph_y)


def mix(a, b, pct):
    return tuple(int(a[k] + (b[k] - a[k]) * pct / 100 + 0.5) for k in range(3))


class Shot:
    def __init__(self, ppm):
        self.w, self.h, p = rppm(ppm)
        self.p = bytearray(p)
        self.rect(5, 2, 230, 134, SURF)    # (the panel's inside, its rounded corners kept)

    def pset(self, x, y, c):
        x, y = int(x), int(y) + GY
        if 0 <= x < self.w and GY <= y < GY + 137:
            o = (y * self.w + x) * 3
            self.p[o:o + 3] = bytes(c)

    def rect(self, x, y, w, h, c):
        for yy in range(int(y), int(y + h)):
            for xx in range(int(x), int(x + w)):
                self.pset(xx, yy, c)

    def line(self, x0, y0, x1, y1, c, t=1):
        n = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
        for i in range(n + 1):
            x, y = x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n
            self.rect(round(x - (t - 1) / 2), round(y - (t - 1) / 2), t, t, c)

    def png(self, out):
        return self


def sheet(out, shots, cols=2, S=2):
    W = cols * 240 * S + (cols - 1) * 6
    rows = (len(shots) + cols - 1) // cols
    H = rows * 240 * S + (rows - 1) * 6
    px = bytearray(b'\xff\xff\xff' * W * H)
    for n, s in enumerate(shots):
        ox, oy = (n % cols) * (240 * S + 6), (n // cols) * (240 * S + 6)
        for y in range(240 * S):
            for x in range(240 * S):
                o = ((y // S) * 240 + x // S) * 3
                q = ((oy + y) * W + ox + x) * 3
                px[q:q + 3] = s.p[o:o + 3]
    write_png(out, W, H, bytes(px))
    print(out)


def grain_pitch(ppm, pitch, spread, rand, hot):
    """GRAIN EDIT 2 alternative B: where (a bar: the sample, POS, SPREAD's range) and how (a pitch ruler -36..+36 st:
    RANDOM's detune is uniform over +-RAND^2 12 st around PITCH; a split bar: the share of reversed grains, RAND / 256)"""
    s = Shot(ppm)
    amt = rand * rand * 12 / (127 * 127)
    s.rect(12, 30, 217, 12, RAISE)
    pc, sp = 12 + 50 * 216 / 127, spread * 216 / 127
    s.rect(max(12, pc - sp / 2), 30, min(228, pc + sp / 2) - max(12, pc - sp / 2), 12, ACC if hot == 1 else mix(C, SURF, 40))
    s.rect(pc, 24, 1, 24, TEXT)
    y0 = 84                                # the pitch ruler
    for st in range(-36, 37, 12):
        x = 120 + st * 3
        s.rect(x, y0 - 4, 1, 9, DIM if st else MID)
    s.rect(12, y0, 217, 1, LINE)
    x0, x1 = 120 + (pitch - amt) * 3, 120 + (pitch + amt) * 3
    s.rect(x0, y0 - 14, max(2, x1 - x0), 14, ACC if hot == 2 else C)
    s.rect(120 + pitch * 3, y0 - 20, 2, 20, ACC if hot == 0 else TEXT)
    rev = rand / 256                       # forward / reversed share
    s.rect(12, 112, 216 * (1 - rev), 10, ACC if hot == 2 else C)
    s.rect(12 + 216 * (1 - rev), 112, 216 * rev, 10, MID)
    return s


def phys_partials(ppm, model, pos, hot):
    """PHYS EDIT 2 alternative B: the body with the strike point (above) and, below, what the place does to each
    partial: MODAL |cos(2 pi pos i)| (pos 0 .. 1/4), the string's comb 2 |sin(pi k pos / 2)| / 2 (pos 0 .. 1)"""
    s = Shot(ppm)
    if model == 0:
        p = pos * 129 / 65536
        s.rect(30, 26, 180, 12, RAISE)
        s.rect(30 + p * 720 - 1, 18, 3, 28, ACC if hot == 0 else TEXT)
        lv = [abs(math.cos(2 * math.pi * p * i)) for i in range(12)]
    else:
        p = pos / 127
        xs = 30 + p * 90
        s.line(29, 32, xs, 22, TEXT)
        s.line(xs, 22, 211, 32, TEXT)
        s.rect(xs - 1, 16, 3, 12, ACC if hot == 0 else TEXT)
        lv = [abs(math.sin(math.pi * (k + 1) * p / 2)) if p else 1 for k in range(12)]
    for i, v in enumerate(lv):
        x, h = 18 + i * 18, max(1, v * 66)
        s.rect(x, 122 - h, 10, h, ACC if hot == 0 else C)
        s.rect(x, 124, 10, 1, DIM)
    return s


def noise_filter(ppm, cut, res, hot):
    """NOISE EDIT 1 alternative B: the filter alone, drawn as ANALOG's FLT (flt_curve's look): the SVF's LP into BP
    by RES (the same response as the pick), the colour and MODE left to the caption's words"""
    s = Shot(ppm)
    k = 2.0 - res * 1.9 / 127
    mixr = res / 127
    g = 1.5 * math.sqrt(k)
    xc = 12 + cut * 216 / 127
    s.rect(xc, 8, 1, 116, ACC if hot == 2 else DIM)
    py = None
    for x in range(217):
        r = 2 ** ((x * 127 / 216 - cut) * 0.0713)
        num = (1 - mixr) ** 2 + (mixr * g * r) ** 2
        den = (1 - r * r) ** 2 + (k * r) ** 2
        db = 10 * math.log10(num / den)
        y = min(124, max(20, 60 - db * 1.6))
        s.rect(12 + x, y, 1, 124 - y, mix(ACC if hot == 3 else C, SURF, 75))
        if py is not None:
            s.line(12 + x - 1, py, 12 + x, y, ACC if hot == 3 else C, 2)
        py = y
    return s


def main():
    g = lambda i: os.path.join(ROOT, 'build', 'design', 'grain', 'SKIFF_%s.ppm' % i)
    p = lambda i: os.path.join(ROOT, 'build', 'design', 'phys', 'SKIFF_%s.ppm' % i)
    n = lambda i: os.path.join(ROOT, 'build', 'design', 'noise', 'SKIFF_%s.ppm' % i)
    sheet(os.path.join(D, 'grain', 'grain_ruler_edit2_drawing.png'),
          [grain_pitch(g('g2_random_mid'), 0, 60, 70, 2), grain_pitch(g('g2_random_full'), 0, 60, 127, 2)])
    sheet(os.path.join(D, 'phys', 'phys_partials_edit2_drawing.png'),
          [phys_partials(p('p2_bell_tree'), 0, 12, -1), phys_partials(p('p2_marimba_pos'), 0, 124, 0),
           phys_partials(p('p2_pluck_pos'), 1, 40, 0), phys_partials(p('p2_pluck_accent'), 1, 100, -1)], 4)
    sheet(os.path.join(D, 'noise', 'noise_filter_edit1_drawing.png'),
          [noise_filter(n('n1_pink_hot'), 80, 30, -1), noise_filter(n('n1_res_bp'), 70, 127, 3)])


if __name__ == '__main__':
    main()
