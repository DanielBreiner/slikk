#!/usr/bin/env python3
"""The picks at a glance: per engine, today's EDIT 1 and EDIT 2 beside the picked prototype's (1x).

    python3 overview.py BASE_PPM_DIR OUT.png

Today's from a screen-library render (BASE_PPM_DIR, SKIFF_page_<engine>_edit_N.ppm); the prototypes' are cut from
the engine folders' sheets (proto.py's 2x grids: cell (row, col) of 480 px, 6 px apart).
"""
import os, sys, zlib, struct
sys.path.insert(0, os.path.dirname(__file__))
from grid import rppm, write_png, GAP

HERE = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
# engine: (EDIT 1 sheet, cell index, columns), (EDIT 2 sheet, cell index, columns)
PICKS = [
    ('phase', ('phase/phase_a_edit1.png', 0, 4), ('phase/phase_a_edit2.png', 0, 4)),
    ('lofi', ('lofi/lofi_a_edit1.png', 0, 4), ('lofi/lofi_a_edit2.png', 0, 4)),
    ('trio', ('trio/trio_a_edit1.png', 0, 4), ('trio/trio_a_edit2.png', 0, 4)),
    ('grain', ('grain/grain_wave_edit1.png', 0, 4), ('grain/grain_cloud_edit2.png', 0, 4)),
    ('phys', ('phys/phys_decay_edit1.png', 0, 4), ('phys/phys_hit_edit2.png', 0, 4)),
    ('drum', ('drum/drum_hit_kit.png', 0, 4), ('drum/drum_hit_hit.png', 0, 4)),
    ('noise', ('noise/noise_spectrum_edit1.png', 0, 4), ('noise/noise_time_edit2.png', 0, 4)),
    ('slice', ('slice/slice_wave_slice.png', 0, 4), ('slice/slice_wave_play.png', 0, 4)),
    ('drum_x', ('drum_x/drum_x_hit_kit.png', 0, 4), ('drum_x/drum_x_hit_hit.png', 0, 4)),
    ('voice', ('voice/voice_formants_edit12.png', 0, 4), ('voice/voice_formants_edit12.png', 6, 4)),
]


def rpng(path):
    """an 8-bit RGB PNG as write_png writes it (filter 0 rows) or any filter (decoded here)"""
    b = open(path, 'rb').read()
    pos, idat, w = 8, b'', 0
    while pos < len(b):
        n, t = struct.unpack('>I4s', b[pos:pos + 8])
        d = b[pos + 8:pos + 8 + n]
        if t == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', d[:10])
            assert depth == 8 and ctype in (2, 6), (path, depth, ctype)
            bpp = 3 if ctype == 2 else 4
        elif t == b'IDAT':
            idat += d
        pos += 12 + n
    raw, stride = zlib.decompress(idat), w * bpp
    out, prev = bytearray(), bytearray(stride)
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            up, c = prev[i], prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + up) & 255
            elif f == 3: line[i] = (line[i] + (a + up) // 2) & 255
            elif f == 4:
                p = a + up - c
                pa, pb, pc = abs(p - a), abs(p - up), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        prev = line
        out += line if bpp == 3 else bytes(v for k, v in enumerate(line) if k % 4 != 3)
    return w, h, bytes(out)


def cell(path, k, cols):
    """cell k of a proto.py 2x sheet, back to 1x (240 x 240)"""
    w, h, p = rpng(os.path.join(HERE, path))
    ox, oy = (k % cols) * (480 + GAP), (k // cols) * (480 + GAP)
    return bytes(b''.join(p[((oy + 2 * y) * w + ox + 2 * x) * 3:((oy + 2 * y) * w + ox + 2 * x) * 3 + 3]
                          for y in range(240) for x in range(240)))


def main():
    base, out = sys.argv[1], sys.argv[2]
    cells = []
    for e, a, b in PICKS:
        cells += [rppm(os.path.join(base, 'SKIFF_page_%s_edit_1.ppm' % e))[2], cell(*a),
                  rppm(os.path.join(base, 'SKIFF_page_%s_edit_2.ppm' % e))[2], cell(*b)]
    cols, rows = 4, len(cells) // 4
    W, H = cols * 240 + (cols - 1) * GAP + GAP * 2, rows * 240 + (rows - 1) * GAP
    px = bytearray(b'\xff\xff\xff' * W * H)
    for n, c in enumerate(cells):
        ox = (n % 4) * (240 + GAP) + (GAP * 2 if n % 4 >= 2 else 0)
        oy = (n // 4) * (240 + GAP)
        for y in range(240):
            o = ((oy + y) * W + ox) * 3
            px[o:o + 720] = c[y * 720:(y + 1) * 720]
    write_png(out, W, H, bytes(px))
    print(out, W, H)


if __name__ == '__main__':
    main()
