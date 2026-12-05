#!/usr/bin/env python3
"""The document's hand drawings (SVG), written from code so the keys' geometry is exact.

    python3 drawings.py OUT_DIR
"""
import sys

W = ['F', 'G', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'A', 'B', 'C', 'D', 'E', 'F', 'G']
OCT = [3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5]
BL = {0: 'F#3', 1: 'G#3', 2: 'A#3', 4: 'C#4', 5: 'D#4', 7: 'F#4', 8: 'G#4', 9: 'A#4', 11: 'C#5', 12: 'D#5', 14: 'F#5'}
FONT = 'font-family="Menlo,monospace"'


LIGHT = ('#ffd54a', '#d9b43c')


def ink(fill):
    return '#111' if fill in LIGHT else '#ddd'


def keyboard(x0, y0, kw, wh, bh, white_lab=None, black_lab=None, wfill=None, bfill=None):
    s = []
    for p in range(16):
        f = (wfill or {}).get(p, '#2a2a2a')
        s.append(f'<rect x="{x0 + p * kw + 1:.1f}" y="{y0 + bh + 4}" width="{kw - 2:.1f}" height="{wh}" rx="3" '
                 f'fill="{f}" stroke="#666"/>')
        lab = white_lab[p] if white_lab else W[p] + str(OCT[p])
        if lab:
            s.append(f'<text x="{x0 + p * kw + kw / 2:.1f}" y="{y0 + bh + 4 + wh - 8}" fill="{ink(f)}" font-size="11" '
                     f'text-anchor="middle" {FONT}>{lab}</text>')
    for i, (p, n) in enumerate(BL.items()):
        cx = x0 + (p + 1) * kw
        f = (bfill or {}).get(p, '#151515')
        s.append(f'<rect x="{cx - kw * 0.35:.1f}" y="{y0}" width="{kw * 0.7:.1f}" height="{bh}" rx="3" fill="{f}" '
                 f'stroke="#666"/>')
        lab = black_lab[i] if black_lab else n
        if lab:
            s.append(f'<text x="{cx:.1f}" y="{y0 + bh - 7}" fill="{ink(f)}" font-size="10" text-anchor="middle" '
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


# ---- round 2: the one map, the printed labels, the LEDs

PRINT = ['OP1', 'OP2', 'OP3', 'OP4', 'OP5', 'OP6', 'PIT', 'GLO', 'MONO', 'POLY', '']
BPOS = list(BL.keys())                       # black place 0..10 -> the white gap it sits over


def printed(x0, y0, kw):
    """The labels printed on the unit over the black keys (grey, small)."""
    s = []
    for i, p in enumerate(BPOS):
        if PRINT[i]:
            s.append(f'<text x="{x0 + (p + 1) * kw:.1f}" y="{y0 - 6}" fill="#9a9a9a" font-size="10" '
                     f'text-anchor="middle" {FONT}>{PRINT[i]}</text>')
    return '\n'.join(s)


def legend(x, y, rows, w=16):
    s = []
    for c, t in rows:
        s.append(f'<rect x="{x}" y="{y - 12}" width="{w}" height="16" fill="{c}" stroke="#666"/>')
        s.append(f'<text x="{x + w + 10}" y="{y}" fill="#ddd" font-size="12" {FONT}>{t}</text>')
        y += 24
    return '\n'.join(s), y


def svg(w, h, title):
    return [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">',
            f'<rect width="{w}" height="{h}" fill="#1b1b1b"/>',
            f'<text x="20" y="28" fill="#fff" font-size="15" {FONT}>{title}</text>']


TRK, LANE, ARROW, MORE, DEL, CONT, NONE = '#5a3d1e', '#4a3520', '#1f4d3a', '#5b2a55', '#6a2222', '#2f3a48', '#151515'


def master_map():
    bl = ['T1', 'T2', 'T3', 'T4', 'T5', 'T6', 'L7', 'L8', '◀', '▶', 'MORE']
    bf = {p: TRK for p in BPOS[:6]}
    bf.update({BPOS[6]: LANE, BPOS[7]: LANE, BPOS[8]: ARROW, BPOS[9]: ARROW, BPOS[10]: MORE})
    wf = {p: CONT for p in range(15)}
    wf[15] = DEL
    wl = [W[p] + str(OCT[p]) for p in range(15)] + ['DEL']
    s = svg(900, 520, 'Drawing: the master map (round 2). One job per key, on every screen')
    s.append(printed(40, 80, 46))
    s.append(keyboard(40, 80, 46, 70, 44, white_lab=wl, black_lab=bl, wfill=wf, bfill=bf))
    s.append(f'<text x="40" y="56" fill="#9a9a9a" font-size="11" {FONT}>grey: the labels printed on the unit</text>')
    lg, y = legend(40, 230, [
        (TRK, 'OP1..OP6 = the six TRACKS. Layers: mute. SHIFT: select. EDIT, FM6: operator 1..6.'),
        (LANE, 'OP1..GLO (black 1..8) on a DRUM track = the eight LANES (with OP1..OP6).'),
        (ARROW, 'MONO / POLY (C#5 D#5, the pair of two) = ◀ ▶: pages, cursor. EDIT: as printed.'),
        (MORE, 'The unlabelled key (F#5) = HOLD FOR MORE: ACCENT, digits. SHIFT + it = MENU.'),
        (DEL, 'G5, the last key = DELETE: backspace, clear, SHIFT + G5 delete / cut.'),
        (CONT, 'The other white keys: the page\'s content from F3 (letters, steps, effects, engines).'),
    ])
    s.append(lg)
    s.append(f'<text x="40" y="{y + 6}" fill="#ddd" font-size="12" {FONT}>Buttons: OCT- = back / cancel / undo, '
             f'OCT+ = OK / keep (as today).</text>')
    s.append(f'<text x="40" y="{y + 26}" fill="#ddd" font-size="12" {FONT}>SHIFT + a layer button = LOCK it '
             f'(EDIT too).</text>')
    s.append(f'<text x="40" y="{y + 50}" fill="#999" font-size="11" {FONT}>PIT has no job yet (open question). '
             f'Keys with no job on a screen stay dark and silent.</text>')
    s.append('</svg>')
    return '\n'.join(s)


def shift_map():
    bl = ['1', '2', '3', '4', '5', '6', '', '', '', '', 'MENU']
    bf = {p: TRK for p in BPOS[:6]}
    bf[BPOS[10]] = MORE
    wl = [''] * 13 + ['COPY', 'PASTE', 'DEL']
    wf = {13: CONT, 14: CONT, 15: DEL}
    s = svg(860, 430, 'Drawing: SHIFT (hold HOME) in round 2. The keys do the easy jobs')
    s.append(printed(40, 80, 46))
    s.append(keyboard(40, 80, 46, 70, 44, white_lab=wl, black_lab=bl, wfill=wf, bfill=bf))
    lg, y = legend(40, 230, [
        (TRK, 'SHIFT + OP1..OP6: select track 1..6 (as on the D2 panel today).'),
        (MORE, 'SHIFT + the unlabelled key (F#5): MENU. Its only door; letting go of HOME opens nothing.'),
        (CONT, 'SHIFT + E5 / F5: COPY / PASTE (today SHIFT + OCT- / OCT+).'),
        (DEL, 'SHIFT + G5: DELETE (SONG: CUT). Today SHIFT + EDIT on NOTES, FEEL, SONG.'),
    ])
    s.append(lg)
    s.append(f'<text x="40" y="{y + 6}" fill="#ddd" font-size="12" {FONT}>SHIFT + any layer button (FX SEL ENV LFO '
             f'EDIT GLO ARP SEQ) = LOCK. Always, on every page.</text>')
    s.append(f'<text x="40" y="{y + 26}" fill="#999" font-size="11" {FONT}>The other keys stay silent under SHIFT: '
             f'a stray key never plays a note.</text>')
    s.append('</svg>')
    return '\n'.join(s)


DARK, GLOW, MID, BREATH, LIT = '#151515', '#2b2716', '#6e5d22', '#d9b43c', '#ffd54a'


def leds():
    s = svg(900, 940, 'Drawing: the key LEDs (round 2). The LED says the same as the cell on screen')
    lg, y = legend(40, 66, [
        (DARK, 'DARK: the key does nothing here (the cell is an outline).'),
        (GLOW, 'GLOW (~3%): the key has a job but it is off: a muted track, an empty lane.'),
        (MID, 'MID (~12%): the key can be pressed (the cell is a raised tile). Landmarks too.'),
        (BREATH, 'BREATH (dark..60%, ~1.1 s): the ONE key to press next. One at a time.'),
        (LIT, 'LIT: on, chosen, held (the cell is inverted or coloured).'),
    ], w=22)
    s.append(lg)
    y += 10

    def panel(y, title, wf, bf, wl=None, bl=None, note=''):
        out = [f'<text x="40" y="{y}" fill="#fff" font-size="13" {FONT}>{title}</text>', printed(40, y + 26, 46),
               keyboard(40, y + 26, 46, 52, 34, white_lab=wl or [''] * 16, black_lab=bl or [''] * 11, wfill=wf,
                        bfill=bf)]
        if note:
            out.append(f'<text x="40" y="{y + 136}" fill="#999" font-size="11" {FONT}>{note}</text>')
        return '\n'.join(out), y + 160

    # NAME: letters mid, the cycling key breathes, the right cluster mid
    wf = {p: MID for p in range(16)}
    wf[5] = BREATH
    bf = {p: DARK for p in BPOS}
    bf.update({BPOS[8]: MID, BPOS[9]: MID, BPOS[10]: MID})
    t, y = panel(y, 'NAME: letters F3..C5 mid; the letter cycling now breathes (tap again: next)', wf, bf,
                 wl=['AB', 'CD', 'EF', 'GH', 'IJK', 'LM', 'NO', 'PQ', 'RS', 'TU', 'VW', 'XYZ', '_', '-._', '/#+', 'DEL'],
                 bl=['', '', '', '', '', '', '', '', '◀', '▶', '123'],
                 note='Today: all 27 keys lit, the cycling key breathes. Lit-everything says nothing.')
    s.append(t)
    # DRUM grid
    wf = {p: (LIT if p in (0, 4, 8, 12) else MID if p % 4 == 0 else DARK) for p in range(16)}
    wf.update({2: LIT, 10: LIT})
    bf = {p: MID for p in BPOS[:8]}
    bf[BPOS[1]] = LIT
    bf[BPOS[5]] = GLOW
    bf.update({BPOS[8]: MID, BPOS[9]: MID, BPOS[10]: MID})
    t, y = panel(y, 'DRUM grid: hits lit, beats mid; the lane being edited lit, a muted lane glows', wf, bf,
                 bl=['BD', 'SD', 'CP', 'CH', 'OH', 'TM', 'RS', 'CB', '◀', '▶', 'ACC'],
                 note='As today for the steps. New: lanes on black 1..8, the page arrows and ACC at mid as landmarks.')
    s.append(t)
    # FX held
    wf = {p: MID if p < 14 else DARK for p in range(16)}
    wf[4] = LIT
    bf = {p: LIT for p in BPOS[:6]}
    bf[BPOS[2]] = GLOW
    t, y = panel(y, 'FX (held): effects mid, the playing one lit; tracks lit, a muted track glows (not dark)', wf, bf,
                 bl=['1', '2', '3', '4', '5', '6', '', '', '', '', ''],
                 note='Today a muted track goes dark like a dead key: you cannot find it to unmute.')
    s.append(t)
    # SHIFT
    wf = {p: DARK for p in range(16)}
    wf.update({13: MID, 14: MID, 15: MID})
    bf = {p: MID for p in BPOS[:6]}
    bf[BPOS[0]] = LIT
    bf[BPOS[10]] = MID
    t, y = panel(y, 'SHIFT: the selected track lit, other tracks mid; MENU, COPY, PASTE, DELETE mid; the rest dark', wf,
                 bf, wl=[''] * 13 + ['CPY', 'PST', 'DEL'], bl=['1', '2', '3', '4', '5', '6', '', '', '', '', 'MENU'],
                 note='COPY, PASTE, DELETE go dark when nothing is selected (the cells dim the same way).')
    s.append(t)
    s.append('</svg>')
    return '\n'.join(s)


def home_menu():
    s = svg(900, 330, 'Drawing: holding HOME, before and after (round 2)')

    def bar(y, label, parts):
        out = [f'<text x="40" y="{y - 8}" fill="#fff" font-size="13" {FONT}>{label}</text>']
        x = 40
        for w, c, t in parts:
            out.append(f'<rect x="{x}" y="{y}" width="{w}" height="30" fill="{c}" stroke="#666"/>')
            out.append(f'<text x="{x + w / 2}" y="{y + 20}" fill="#eee" font-size="11" text-anchor="middle" '
                       f'{FONT}>{t}</text>')
            x += w
        return '\n'.join(out)

    for x, t in ((40, '0 ms'), (220, '250 ms'), (330, '400 ms'), (810, 'let go')):
        s.append(f'<text x="{x}" y="62" fill="#999" font-size="11" {FONT}>{t}</text>')
    s.append(bar(90, 'TODAY: one button, three meanings by time', [
        (180, '#2f3a48', 'tap: HOME'), (110, '#4a3520', 'SHIFT map'), (500, '#6a2222', 'held past 400 ms, let go: MENU')]))
    s.append(f'<text x="40" y="140" fill="#ffb4a8" font-size="11" {FONT}>Hold SHIFT to read the map or to think, '
             f'let go without a key: MENU opens. Lands there by accident.</text>')
    s.append(bar(190, 'ROUND 2: let go never opens anything', [
        (180, '#2f3a48', 'tap: HOME'), (610, '#4a3520', 'SHIFT map, as long as you like; let go: nothing')]))
    s.append(f'<text x="40" y="240" fill="#bdf0c8" font-size="11" {FONT}>MENU = SHIFT + the unlabelled key (F#5), '
             f'a key you mean to press. The map\'s footer says COG KEY: MENU.</text>')
    s.append(f'<text x="40" y="270" fill="#999" font-size="11" {FONT}>Other ways looked at (section R2.6): a double '
             f'tap of HOME; SHIFT + OCT+; a long hold (1.5 s) that opens</text>')
    s.append(f'<text x="40" y="286" fill="#999" font-size="11" {FONT}>MENU while still held, with a filling bar. '
             f'All keep the rule: letting go of SHIFT does nothing.</text>')
    s.append('</svg>')
    return '\n'.join(s)


# ---- round 3: octave rows, zones, tap again

def keys_span(x0, y0, kw, wh, bh, p0, p1, wl=None, bl=None, wfill=None, bfill=None, skip_dead=False):
    """White places p0..p1 from x0 (kw apart) and the black keys between two of them; labels by place."""
    s = []
    for p in range(p0, p1 + 1):
        f = (wfill or {}).get(p, '#2a2a2a')
        x = x0 + (p - p0) * kw
        if skip_dead and f == DARK:
            s.append(f'<rect x="{x + 3}" y="{y0 + bh + 4 + wh - 3}" width="{kw - 6}" height="3" fill="#444"/>')
            continue
        s.append(f'<rect x="{x + 1}" y="{y0 + bh + 4}" width="{kw - 2}" height="{wh}" rx="3" fill="{f}" stroke="#666"/>')
        lab = (wl or {}).get(p, W[p] + str(OCT[p]))
        if lab:
            s.append(f'<text x="{x + kw / 2}" y="{y0 + bh + 4 + wh - 8}" fill="{ink(f)}" font-size="11" '
                     f'text-anchor="middle" {FONT}>{lab}</text>')
    for i, p in enumerate(BPOS):
        if p0 <= p < p1:
            f = (bfill or {}).get(i, '#151515')
            if skip_dead and f == DARK:
                continue
            cx = x0 + (p - p0 + 1) * kw
            s.append(f'<rect x="{cx - kw * 0.37:.1f}" y="{y0}" width="{kw * 0.74:.1f}" height="{bh}" rx="3" '
                     f'fill="{f}" stroke="#666"/>')
            lab = (bl or {}).get(i, BL[p])
            if lab:
                s.append(f'<text x="{cx:.1f}" y="{y0 + bh - 7}" fill="{ink(f)}" font-size="10" text-anchor="middle" '
                         f'{FONT}>{lab}</text>')
    return '\n'.join(s)


def octave_rows():
    s = svg(960, 720, 'Drawing: where to fold the keyboard (round 3)')
    colf = {0: '#3b5a3b', 7: '#3b5a3b', 14: '#3b5a3b', 4: '#3a3f6a', 11: '#3a3f6a'}
    s.append(f'<text x="20" y="56" fill="#ddd" font-size="12" {FONT}>The unit. F keys green, C keys blue. '
             f'Black keys in groups of 3 (F# G# A#) and 2 (C# D#).</text>')
    s.append(keyboard(40, 70, 50, 60, 38, wfill=colf))
    s.append(f'<text x="20" y="214" fill="#fff" font-size="13" {FONT}>Round 2 (K2): fold after 8 white keys. The two '
             f'rows have different shapes.</text>')
    s.append(keys_span(40, 230, 50, 44, 30, 0, 7, wfill=colf))
    s.append(keys_span(40, 312, 50, 44, 30, 8, 15, wfill=colf))
    s.append(f'<text x="460" y="300" fill="#ffb4a8" font-size="11" {FONT}>row 1 starts with 3 black keys,</text>')
    s.append(f'<text x="460" y="314" fill="#ffb4a8" font-size="11" {FONT}>row 2 with 2: column 1 is F3, then G4.</text>')
    s.append(f'<text x="20" y="414" fill="#fff" font-size="13" {FONT}>Round 3: fold where the keyboard repeats, F to E. '
             f'Every row is one octave, the same shape.</text>')
    s.append(keys_span(40, 430, 50, 44, 30, 0, 6, wfill=colf))
    s.append(keys_span(40, 512, 50, 44, 30, 7, 13, wfill=colf))
    s.append(keys_span(40, 594, 50, 44, 30, 14, 15, wfill=colf))
    s.append(f'<text x="420" y="470" fill="#bdf0c8" font-size="11" {FONT}>row 1 = octave 3 (F3 .. E4)</text>')
    s.append(f'<text x="420" y="552" fill="#bdf0c8" font-size="11" {FONT}>row 2 = octave 4 (F4 .. E5)</text>')
    s.append(f'<text x="160" y="634" fill="#bdf0c8" font-size="11" {FONT}>row 3 = the right end (F5 G5)</text>')
    s.append(f'<text x="20" y="690" fill="#ddd" font-size="12" {FONT}>Column 1 is always an F. The row says '
             f'the octave, the column the note: count from the group of 3.</text>')
    s.append('</svg>')
    return '\n'.join(s)


def zones():
    s = svg(900, 470, 'Drawing: two zones on every map (round 3). LEDs light only the keys with a job')
    wf = {p: (MID if p < 7 else DARK) for p in range(16)}
    wf[2] = LIT
    wf[15] = MID
    bf = {p: DARK for p in BPOS}
    bf.update({BPOS[0]: MID, BPOS[1]: MID, BPOS[8]: MID, BPOS[9]: MID, BPOS[10]: MID})
    s.append(printed(40, 80, 46))
    s.append(keyboard(40, 80, 46, 70, 44, white_lab=['ABCD', 'EFG', 'HIJK', 'LMN', 'OPQR', 'STUV', 'WXYZ'] + [''] * 8 +
                      ['DEL'], black_lab=['␣', '-._/', '', '', '', '', '', '', '◀', '▶', '123'], wfill=wf, bfill=bf))
    s.append('<rect x="36" y="62" width="330" height="166" fill="none" stroke="#4aa3ff" stroke-dasharray="5,4"/>')
    s.append('<rect x="538" y="62" width="244" height="166" fill="none" stroke="#bdf0c8" stroke-dasharray="5,4"/>')
    s.append(f'<text x="40" y="250" fill="#4aa3ff" font-size="12" {FONT}>THE CONTENT: the first octave, from F3</text>')
    s.append(f'<text x="540" y="250" fill="#bdf0c8" font-size="12" {FONT}>THE RIGHT END: the same 4 jobs</text>')
    rows = ['NAME (shown): the 26 letters on 7 keys, tap again; SPACE and the marks on OP1 OP2.',
            'EDIT: 6 families of engines + INIT on the same 7 keys. FX, GLO: two octave rows.',
            'The right end, everywhere: MONO POLY = ◀ ▶, the unlabelled key = MORE (SHIFT: MENU), G5 = DELETE.',
            'Between the zones: nothing. Those keys are dark and silent; the screen draws them as ticks.',
            'A map never needs the whole keyboard drawn: the eye finds the two lit zones first.']
    y = 290
    for t in rows:
        s.append(f'<text x="40" y="{y}" fill="#ddd" font-size="12" {FONT}>{t}</text>')
        y += 24
    s.append(f'<text x="40" y="{y + 10}" fill="#999" font-size="11" {FONT}>LED levels as in round 2: mid = a job, lit = '
             f'on (here the letters cycling), dark = nothing.</text>')
    s.append('</svg>')
    return '\n'.join(s)


def tap_again():
    s = svg(920, 420, 'Drawing: tap again (T9), what the screen shows (round 3)')

    def step(x, y, key, row, note):
        out = [f'<rect x="{x}" y="{y}" width="190" height="96" rx="6" fill="#111" stroke="#666"/>',
               f'<text x="{x + 10}" y="{y + 22}" fill="#fff" font-size="12" {FONT}>{key}</text>']
        cx = x + 10
        for i, (c, st) in enumerate(row):
            f = {'typed': '#ffd54a', 'next': '#2a2a2a', 'idle': '#2a2a2a'}[st]
            out.append(f'<rect x="{cx}" y="{y + 34}" width="30" height="26" rx="3" fill="{f}" stroke="#666"/>')
            out.append(f'<text x="{cx + 15}" y="{y + 52}" fill="{"#111" if st == "typed" else "#4aa3ff" if st == "next" else "#ddd"}" '
                       f'font-size="13" text-anchor="middle" {FONT}>{c}</text>')
            cx += 34
        out.append(f'<text x="{x + 10}" y="{y + 82}" fill="#999" font-size="11" {FONT}>{note}</text>')
        return '\n'.join(out)

    s.append(step(20, 60, 'tap STUV once', [('S', 'typed'), ('T', 'next'), ('U', 'idle'), ('V', 'idle')], 'S typed; T is next'))
    s.append(step(240, 60, 'tap it again', [('S', 'idle'), ('T', 'typed'), ('U', 'next'), ('V', 'idle')], 'S becomes T'))
    s.append(step(460, 60, 'wait 0.8 s, or ▶', [('S', 'idle'), ('T', 'idle'), ('U', 'idle'), ('V', 'idle')], 'T kept, the cursor moves'))
    s.append(step(680, 60, 'EDIT: tap ANLG key', [('ANL', 'idle'), ('PHS', 'typed'), ('TRI', 'next')], 'PHASE loads; again: TRIO'))
    rows = ['Good: 7 keys instead of 16 (NAME) or 15 (EDIT); the map is one octave, always in the same place.',
            'Good: the choices of the key show on screen while cycling (today\'s NAME does this already).',
            'Cost: more taps (NAME: 2.4 a letter on average, today 1.5); two letters on one key: wait 0.8 s or ▶.',
            'Cost: in EDIT every tap loads an engine (you hear it; OCT- undoes, as today).',
            'Never for live keys: FX, the DRUM grid, GLO, PERFORM need one key, one job, at once.']
    y = 200
    for t in rows:
        s.append(f'<text x="20" y="{y}" fill="#ddd" font-size="12" {FONT}>{t}</text>')
        y += 24
    s.append('</svg>')
    return '\n'.join(s)


# ---- round 4: the phone keypad on the keys


def phone():
    s = svg(940, 470, 'Drawing: NAME as a phone keypad (round 4)')
    G1, G2, G3, END = '#3b5a3b', '#3a3f6a', '#5a3d5a', '#1f4d3a'
    wf = {0: G1, 1: G1, 2: G1, 4: G2, 5: G2, 6: G2, 8: G3, 9: G3, 10: G3, 14: END, 15: DEL}
    wl = ['1', '2', '3', '', '4', '5', '6', '', '7', '8', '9', '', '', '', '␣', 'DEL']
    bf = {p: DARK for p in BPOS}
    bf.update({BPOS[8]: ARROW, BPOS[9]: ARROW, BPOS[10]: MORE})
    s.append(printed(40, 80, 46))
    s.append(keyboard(40, 80, 46, 70, 44, white_lab=wl, black_lab=['', '', '', '', '', '', '', '', '◀', '▶', '123'],
                      wfill=wf, bfill=bf))
    s.append(f'<text x="40" y="236" fill="#ddd" font-size="12" {FONT}>Three groups of three white keys, one key left '
             f'out between them (B3, F4): F G A, C D E, G A B.</text>')
    s.append(f'<text x="40" y="256" fill="#ddd" font-size="12" {FONT}>Group 2 is C D E, around the pair of black keys: '
             f'the middle row of the keypad is the easiest to find.</text>')
    lab = ['1 -._/', '2 ABC', '3 DEF', '4 GHI', '5 JKL', '6 MNO', '7 PQRS', '8 TUV', '9 WXYZ']
    col = [G1, G1, G1, G2, G2, G2, G3, G3, G3]
    for i, t in enumerate(lab):
        x, y = 40 + (i % 3) * 96, 290 + (i // 3) * 46
        s.append(f'<rect x="{x}" y="{y}" width="90" height="40" rx="5" fill="{col[i]}" stroke="#666"/>')
        s.append(f'<text x="{x + 45}" y="{y + 25}" fill="#eee" font-size="13" text-anchor="middle" {FONT}>{t}</text>')
    s.append(f'<text x="350" y="310" fill="#ddd" font-size="12" {FONT}>On screen: the phone\'s 3 x 3, a row a group of '
             f'keys.</text>')
    s.append(f'<text x="350" y="334" fill="#ddd" font-size="12" {FONT}>Tap again for the next letter, as on any old '
             f'phone (0.8 s, or ▶).</text>')
    s.append(f'<text x="350" y="358" fill="#ddd" font-size="12" {FONT}>The right end as everywhere: ◀ ▶ the cursor, '
             f'123 the digits,</text>')
    s.append(f'<text x="350" y="376" fill="#ddd" font-size="12" {FONT}>F5 SPACE (a phone\'s 0), G5 DELETE.</text>')
    s.append(f'<text x="350" y="410" fill="#999" font-size="11" {FONT}>123 mode: one tap, one digit: 1..9 on the '
             f'keypad, 0 on F5.</text>')
    s.append('</svg>')
    return '\n'.join(s)


if __name__ == '__main__':
    out = sys.argv[1]
    open(out + '/drawing-screen-is-keyboard.svg', 'w').write(screen_is_keyboard())
    open(out + '/drawing-home-positions.svg', 'w').write(home_positions())
    open(out + '/drawing-master-map.svg', 'w').write(master_map())
    open(out + '/drawing-shift-map.svg', 'w').write(shift_map())
    open(out + '/drawing-leds.svg', 'w').write(leds())
    open(out + '/drawing-home-menu.svg', 'w').write(home_menu())
    open(out + '/drawing-octave-rows.svg', 'w').write(octave_rows())
    open(out + '/drawing-zones.svg', 'w').write(zones())
    open(out + '/drawing-tap-again.svg', 'w').write(tap_again())
    open(out + '/drawing-phone.svg', 'w').write(phone())
