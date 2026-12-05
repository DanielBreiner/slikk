#!/usr/bin/env python3
"""The document's hand drawings (SVG), written from code so the keys' geometry is exact.

    python3 drawings.py OUT_DIR
"""
import sys

W = ['F', 'G', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'A', 'B', 'C', 'D', 'E', 'F', 'G']
OCT = [3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5]
BL = {0: 'F#3', 1: 'G#3', 2: 'A#3', 4: 'C#4', 5: 'D#4', 7: 'F#4', 8: 'G#4', 9: 'A#4', 11: 'C#5', 12: 'D#5', 14: 'F#5'}
FONT = 'font-family="Menlo,monospace"'


def keyboard(x0, y0, kw, wh, bh, white_lab=None, black_lab=None, wfill=None, bfill=None):
    s = []
    for p in range(16):
        f = (wfill or {}).get(p, '#2a2a2a')
        s.append(f'<rect x="{x0 + p * kw + 1:.1f}" y="{y0 + bh + 4}" width="{kw - 2:.1f}" height="{wh}" rx="3" '
                 f'fill="{f}" stroke="#666"/>')
        lab = white_lab[p] if white_lab else W[p] + str(OCT[p])
        if lab:
            s.append(f'<text x="{x0 + p * kw + kw / 2:.1f}" y="{y0 + bh + 4 + wh - 8}" fill="#ddd" font-size="11" '
                     f'text-anchor="middle" {FONT}>{lab}</text>')
    for i, (p, n) in enumerate(BL.items()):
        cx = x0 + (p + 1) * kw
        f = (bfill or {}).get(p, '#151515')
        s.append(f'<rect x="{cx - kw * 0.35:.1f}" y="{y0}" width="{kw * 0.7:.1f}" height="{bh}" rx="3" fill="{f}" '
                 f'stroke="#666"/>')
        lab = black_lab[i] if black_lab else n
        if lab:
            s.append(f'<text x="{cx:.1f}" y="{y0 + bh - 7}" fill="#ddd" font-size="10" text-anchor="middle" '
                     f'{FONT}>{lab}</text>')
    return '\n'.join(s)


def screen_is_keyboard():
    s = ['<svg xmlns="http://www.w3.org/2000/svg" width="760" height="470" viewBox="0 0 760 470">',
         '<rect width="760" height="470" fill="#1b1b1b"/>',
         f'<text x="20" y="28" fill="#fff" font-size="15" {FONT}>Drawing: the screen\'s 240 px are the keyboard\'s '
         f'16 white keys (15 px a key)</text>',
         '<rect x="260" y="50" width="240" height="160" rx="6" fill="#000" stroke="#888"/>',
         f'<text x="380" y="80" fill="#888" font-size="11" text-anchor="middle" {FONT}>the screen (240 x 240)</text>',
         f'<text x="380" y="98" fill="#888" font-size="11" text-anchor="middle" {FONT}>its bottom rows: the strip</text>']
    for p in range(16):
        s.append(f'<rect x="{260 + p * 15 + 0.5}" y="182" width="14" height="22" fill="#444"/>')
    for p in BL:
        cx = 260 + (p + 1) * 15
        s.append(f'<rect x="{cx - 6.5}" y="164" width="13" height="15" fill="#333" stroke="#777" stroke-width="0.5"/>')
    x0, kw = 20, 45
    for p in range(17):
        s.append(f'<line x1="{260 + p * 15}" y1="206" x2="{x0 + p * kw}" y2="300" stroke="#4aa3ff" stroke-width="0.8" '
                 f'stroke-dasharray="3,3"/>')
    s.append(keyboard(x0, 300, kw, 70, 42))
    s.append(f'<text x="20" y="440" fill="#bbb" font-size="12" {FONT}>FM-1: 27 keys, F3..G5. 16 white keys, 11 black '
             f'keys in groups of 3 (F# G# A#) and 2 (C# D#).</text>')
    s.append(f'<text x="20" y="458" fill="#bbb" font-size="12" {FONT}>The black keys are a row of pads above the white '
             f'ones, the same colour: the row tells them apart.</text>')
    s.append('</svg>')
    return '\n'.join(s)


def home_positions():
    wf = {p: '#2f3a48' for p in range(16)}
    bl = ['T1', 'T2', 'T3', 'T4', 'T5', 'T6', 'L7', 'L8', 'HOLD', '◀', '▶']
    bf = {0: '#5a3d1e', 1: '#5a3d1e', 2: '#5a3d1e', 4: '#5a3d1e', 5: '#5a3d1e', 7: '#5a3d1e', 8: '#4a3520',
          9: '#4a3520', 11: '#5b2a55', 12: '#1f4d3a', 14: '#1f4d3a'}
    s = ['<svg xmlns="http://www.w3.org/2000/svg" width="860" height="430" viewBox="0 0 860 430">',
         '<rect width="860" height="430" fill="#1b1b1b"/>',
         f'<text x="20" y="28" fill="#fff" font-size="15" {FONT}>Drawing: proposed home positions (the same key for '
         f'the same job on every screen)</text>',
         '<rect x="20" y="60" width="50" height="26" rx="5" fill="#333" stroke="#aaa"/>',
         f'<text x="45" y="78" fill="#fff" font-size="11" text-anchor="middle" {FONT}>OCT-</text>',
         '<rect x="80" y="60" width="50" height="26" rx="5" fill="#333" stroke="#aaa"/>',
         f'<text x="105" y="78" fill="#fff" font-size="11" text-anchor="middle" {FONT}>OCT+</text>',
         f'<text x="140" y="70" fill="#ddd" font-size="12" {FONT}>OCT-: BACK, CANCEL, UNDO   OCT+: OK, DO IT, KEEP</text>',
         f'<text x="140" y="86" fill="#999" font-size="11" {FONT}>(already the rule: keep it. They are buttons, not '
         f'keys, and never play a note)</text>',
         keyboard(40, 120, 46, 70, 44, white_lab=[W[p] + str(OCT[p]) for p in range(16)], black_lab=bl, wfill=wf,
                  bfill=bf)]
    y = 270
    rows = [('#5a3d1e', 'Black keys 1..6 (F#3 G#3 A#3 C#4 D#4 F#4): the six TRACKS. FX, GLO and PERFORM mute here today.'),
            ('#4a3520', 'Black keys 1..8 (to A#4) on a DRUM track: the LANES. The grid, EDIT and SEQ TOOLS do so today.'),
            ('#2f3a48', 'White keys: the page\'s CONTENT, left to right: steps, letters, effects, scenes, engines, tools.'),
            ('#5b2a55', 'C#5: HOLD for a second meaning of the white keys (the grid\'s ACCENT today).'),
            ('#1f4d3a', 'D#5 / F#5: ◀ ▶ (pages, a cursor). The grid\'s page keys today.')]
    for c, t in rows:
        s.append(f'<rect x="40" y="{y - 12}" width="16" height="16" fill="{c}" stroke="#666"/>')
        s.append(f'<text x="66" y="{y}" fill="#ddd" font-size="12" {FONT}>{t}</text>')
        y += 26
    s.append(f'<text x="40" y="{y + 8}" fill="#999" font-size="11" {FONT}>A small map starts at F3, the left end. Keys '
             f'outside the map do nothing and stay silent: drawn as outlines.</text>')
    s.append('</svg>')
    return '\n'.join(s)


if __name__ == '__main__':
    out = sys.argv[1]
    open(out + '/drawing-screen-is-keyboard.svg', 'w').write(screen_is_keyboard())
    open(out + '/drawing-home-positions.svg', 'w').write(home_positions())
