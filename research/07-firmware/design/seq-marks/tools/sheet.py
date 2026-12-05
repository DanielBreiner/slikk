#!/usr/bin/env python3
"""Picture helpers for the SEQ marks design doc (no PIL): read the screen library's PPMs, crop, zoom, lay out
labelled sheets, write PNGs. A 5x7 bitmap font for the labels.

    from sheet import Img, load, grid, save
"""
import os, struct, sys, zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../../../..'))

# 5x7 font, rows top to bottom, 5 bits each (MSB left)
_F = {
    'A': '01110 10001 10001 11111 10001 10001 10001', 'B': '11110 10001 10001 11110 10001 10001 11110',
    'C': '01110 10001 10000 10000 10000 10001 01110', 'D': '11110 10001 10001 10001 10001 10001 11110',
    'E': '11111 10000 10000 11110 10000 10000 11111', 'F': '11111 10000 10000 11110 10000 10000 10000',
    'G': '01110 10001 10000 10111 10001 10001 01111', 'H': '10001 10001 10001 11111 10001 10001 10001',
    'I': '01110 00100 00100 00100 00100 00100 01110', 'J': '00111 00010 00010 00010 00010 10010 01100',
    'K': '10001 10010 10100 11000 10100 10010 10001', 'L': '10000 10000 10000 10000 10000 10000 11111',
    'M': '10001 11011 10101 10101 10001 10001 10001', 'N': '10001 10001 11001 10101 10011 10001 10001',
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
    ' ': '00000 00000 00000 00000 00000 00000 00000', '.': '00000 00000 00000 00000 00000 01100 01100',
    ',': '00000 00000 00000 00000 01100 00100 01000', ':': '00000 01100 01100 00000 01100 01100 00000',
    '-': '00000 00000 00000 11111 00000 00000 00000', '+': '00000 00100 00100 11111 00100 00100 00000',
    '/': '00001 00010 00010 00100 01000 01000 10000', '(': '00010 00100 01000 01000 01000 00100 00010',
    ')': '01000 00100 00010 00010 00010 00100 01000', '=': '00000 00000 11111 00000 11111 00000 00000',
    '>': '01000 00100 00010 00001 00010 00100 01000', '<': '00010 00100 01000 10000 01000 00100 00010',
    "'": '00100 00100 01000 00000 00000 00000 00000', '#': '01010 01010 11111 01010 11111 01010 01010',
    '%': '11001 11010 00010 00100 01000 01011 10011', '?': '01110 10001 00001 00010 00100 00000 00100',
    '!': '00100 00100 00100 00100 00100 00000 00100', '_': '00000 00000 00000 00000 00000 00000 11111',
    '*': '00000 00100 10101 01110 10101 00100 00000', '&': '01100 10010 10100 01000 10101 10010 01101',
}
FONT = {k: [int(r, 2) for r in v.split()] for k, v in _F.items()}


class Img:
    def __init__(self, w, h, bg=(48, 48, 48)):
        self.w, self.h = w, h
        self.px = bytearray(bytes(bg) * w * h)

    def get(self, x, y):
        o = (y * self.w + x) * 3
        return tuple(self.px[o:o + 3])

    def set(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            o = (y * self.w + x) * 3
            self.px[o:o + 3] = bytes(c)

    def rect(self, x, y, w, h, c):
        for yy in range(max(0, y), min(self.h, y + h)):
            o = (yy * self.w + max(0, x)) * 3
            n = max(0, min(self.w, x + w) - max(0, x))
            self.px[o:o + n * 3] = bytes(c) * n

    def frame(self, x, y, w, h, c, t=1):
        self.rect(x, y, w, t, c); self.rect(x, y + h - t, w, t, c)
        self.rect(x, y, t, h, c); self.rect(x + w - t, y, t, h, c)

    def crop(self, x, y, w, h):
        o = Img(w, h)
        for yy in range(h):
            s = ((y + yy) * self.w + x) * 3
            o.px[yy * w * 3:(yy + 1) * w * 3] = self.px[s:s + w * 3]
        return o

    def scale(self, s):
        o = Img(self.w * s, self.h * s)
        for y in range(self.h * s):
            row = self.px[(y // s) * self.w * 3:(y // s + 1) * self.w * 3]
            o.px[y * o.w * 3:(y + 1) * o.w * 3] = b''.join(row[x * 3:x * 3 + 3] * s for x in range(self.w))
        return o

    def paste(self, src, x, y):
        for yy in range(src.h):
            if 0 <= y + yy < self.h:
                a, b = max(0, x), min(self.w, x + src.w)
                if a < b:
                    o = ((y + yy) * self.w + a) * 3
                    s = (yy * src.w + (a - x)) * 3
                    self.px[o:o + (b - a) * 3] = src.px[s:s + (b - a) * 3]

    def text(self, x, y, s, c=(230, 230, 230), sc=2):
        for ch in s.upper():
            g = FONT.get(ch, FONT['?'])
            for r, bits in enumerate(g):
                for k in range(5):
                    if bits >> (4 - k) & 1:
                        self.rect(x + k * sc, y + r * sc, sc, sc, c)
            x += 6 * sc
        return x

    def save(self, path):
        def chunk(t, d):
            return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
        raw = b''.join(b'\x00' + bytes(self.px[y * self.w * 3:(y + 1) * self.w * 3]) for y in range(self.h))
        os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
        open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', self.w, self.h, 8, 2, 0, 0, 0))
                               + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def text_w(s, sc=2):
    return len(s) * 6 * sc


def load(d, i):
    """a render: d a ppm folder (SKIFF_<id>.ppm), i its id"""
    p = os.path.join(d, 'SKIFF_%s.ppm' % i)
    data = open(p, 'rb').read()
    parts, pos = [], 0
    while len(parts) < 4:                             # P6 w h max, then the pixels
        while data[pos:pos + 1].isspace():
            pos += 1
        e = pos
        while not data[e:e + 1].isspace():
            e += 1
        parts.append(data[pos:e]); pos = e
    pos += 1
    w, h = int(parts[1]), int(parts[2])
    im = Img(w, h)
    im.px = bytearray(data[pos:pos + w * h * 3])
    return im


def grid(cells, cols, title=None, gap=12, label_h=22, bg=(48, 48, 48), sc=2):
    """cells: [(Img, label)], laid out in cols columns, labels above each; a title over all"""
    cw = max(c.w for c, _ in cells)
    ch = max(c.h for c, _ in cells)
    rows = (len(cells) + cols - 1) // cols
    th = 30 if title else 0
    W = cols * cw + (cols + 1) * gap
    H = th + rows * (ch + label_h) + (rows + 1) * gap
    o = Img(W, H, bg)
    if title:
        o.text(gap, gap, title, (255, 255, 255), sc)
    for n, (c, lab) in enumerate(cells):
        x = gap + (n % cols) * (cw + gap)
        y = th + gap + (n // cols) * (ch + label_h + gap)
        if lab:
            o.text(x, y + 2, lab, (200, 200, 200), sc)
        o.paste(c, x, y + label_h)
    return o
