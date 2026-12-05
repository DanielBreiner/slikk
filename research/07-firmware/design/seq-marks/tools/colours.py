#!/usr/bin/env python3
"""The colours SEQ's marks use, and how far apart they are: WCAG contrast on the grounds they sit on, and the CIELAB
distance (dE76) between pairs a player must tell apart, for normal vision and simulated protanopia, deuteranopia and
tritanopia (Machado et al. 2009, severity 1). All as the panel shows them (RGB565, as gen_ui_palettes.py rounds them).

    python3 research/07-firmware/design/seq-marks/tools/colours.py         # the markdown tables
    python3 research/07-firmware/design/seq-marks/tools/colours.py --cvd DIR OUT.png ID ...   # a CVD sheet
"""
import math, os, sys

sys.path.insert(0, os.path.dirname(__file__))

BG, SURF, TEXT, ACCENT, REC = (12, 12, 12), (30, 30, 30), (255, 255, 255), (61, 155, 255), (255, 72, 72)
TRK = [(255, 90, 54), (34, 195, 180), (255, 191, 0), (149, 128, 255), (255, 111, 174), (163, 230, 53)]
TRK_N = ['T1 vermilion', 'T2 teal', 'T3 amber', 'T4 violet', 'T5 pink', 'T6 lime']


def q565(c):
    r, g, b = c
    if r == g == b:
        r5 = r >> 3
        return (r5 * 255 // 31,) * 3
    return ((r >> 3) * 255 // 31, (g >> 2) * 255 // 63, (b >> 3) * 255 // 31)


def mix(a, b, pct):
    return tuple(round(x + (y - x) * pct / 100) for x, y in zip(a, b))


MID, DIM, LINE = mix(BG, TEXT, 70), mix(BG, TEXT, 42), mix(BG, TEXT, 18)
RAISE = mix(SURF, TEXT, 12)


def lin(v):
    v /= 255.0
    return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4


def unlin(v):
    v = max(0.0, min(1.0, v))
    return round(255 * (12.92 * v if v <= 0.0031308 else 1.055 * v ** (1 / 2.4) - 0.055))


def lum(c):
    r, g, b = (lin(x) for x in q565(c))
    return 0.2126 * r + 0.7152 * g + 0.0722 * b


def contrast(a, b):
    la, lb = lum(a), lum(b)
    return (max(la, lb) + 0.05) / (min(la, lb) + 0.05)


def lab(c):
    r, g, b = (lin(x) for x in q565(c))
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.95047
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.08883
    f = lambda t: t ** (1 / 3) if t > 216 / 24389 else (24389 / 27 * t + 16) / 116
    return 116 * f(y) - 16, 500 * (f(x) - f(y)), 200 * (f(y) - f(z))


def de(a, b):
    return math.dist(lab(a), lab(b))


CVD = {   # Machado 2009, severity 1.0, on linear RGB
    'protan': ((0.152286, 1.052583, -0.204868), (0.114503, 0.786281, 0.099216), (-0.003882, -0.048116, 1.051998)),
    'deutan': ((0.367322, 0.860646, -0.227968), (0.280085, 0.672501, 0.047413), (-0.011820, 0.042940, 0.968881)),
    'tritan': ((1.255528, -0.076749, -0.178779), (-0.078411, 0.930809, 0.147602), (0.004733, 0.691367, 0.303900)),
}


def sim(c, kind):
    if kind == 'normal':
        return q565(c)
    l = [lin(x) for x in c]
    m = CVD[kind]
    return tuple(unlin(sum(m[i][j] * l[j] for j in range(3))) for i in range(3))


PAIRS = [('REC', REC, 'T1 vermilion', TRK[0], 'the pattern tag on T1 vs REC'),
         ('REC', REC, 'T5 pink', TRK[4], 'the pattern tag on T5 vs REC'),
         ('ACCENT', ACCENT, 'T2 teal', TRK[1], 'the accent mark on a T2 note'),
         ('ACCENT', ACCENT, 'T4 violet', TRK[3], 'the accent mark on a T4 hit'),
         ('ACCENT', ACCENT, 'TEXT', TEXT, 'accent vs white (cursor vs playhead today)'),
         ('ACCENT', ACCENT, 'MID', MID, 'accent vs a grey mark'),
         ('REC', REC, 'T3 amber', TRK[2], 'red vs amber'),
         ('TEXT', TEXT, 'T6 lime', TRK[5], 'white vs the lightest track')]


def tables():
    print('| colour | RGB | on BG | on SURF |')
    print('|---|---|---|---|')
    for n, c in [('TEXT / THEME', TEXT), ('ACCENT', ACCENT), ('REC', REC), ('MID', MID), ('DIM', DIM), ('RAISE', RAISE)] + \
            list(zip(TRK_N, TRK)):
        print(f'| {n} | {c[0]},{c[1]},{c[2]} | {contrast(c, BG):.1f} | {contrast(c, SURF):.1f} |')
    print()
    print('| pair | why it matters | dE normal | protan | deutan | tritan |')
    print('|---|---|---|---|---|---|')
    for an, a, bn, b, why in PAIRS:
        ds = [de(sim(a, k), sim(b, k)) for k in ('normal', 'protan', 'deutan', 'tritan')]
        print(f'| {an} / {bn} | {why} | ' + ' | '.join(f'{d:.0f}' for d in ds) + ' |')


def cvd_sheet(d, out, ids):
    from sheet import load, grid, Img
    cells = []
    for i in ids:
        im = load(d, i)
        for k in ('normal', 'protan', 'deutan', 'tritan'):
            o = Img(im.w, im.h)
            cache = {}
            for p in range(im.w * im.h):
                c = tuple(im.px[p * 3:p * 3 + 3])
                if c not in cache:
                    cache[c] = sim(c, k) if k != 'normal' else c
                o.px[p * 3:p * 3 + 3] = bytes(cache[c])
            cells.append((o, k.upper()))
    grid(cells, 4, sc=1, label_h=12).save(out)


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == '--cvd':
        cvd_sheet(sys.argv[2], sys.argv[3], sys.argv[4:])
    else:
        tables()
