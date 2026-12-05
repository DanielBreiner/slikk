#!/usr/bin/env python3
"""SVG drawings for research/07-firmware/design/recording: screen mockups (240x240, drawn, not rendered), flows, states."""
import os, html
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'img')
BG, SURF, LINE, TEXT, MID, DIM, REC, ACC, INK = '#080808', '#181818', '#2a2a2a', '#fffaff', '#8c8c8c', '#4a4a4a', '#ff484a', '#3d9bff', '#080808'
TRK = ['#ff5a36', '#2ad1b8', '#ffc000', '#8f7dff', '#ff6fae', '#b8e05a']
NAMES = ['ACID', 'PAD', 'PULSE LD', 'DRUM KIT', 'PIANO', 'DRUM KIT']
F = "font-family='Menlo,Consolas,monospace'"


def esc(s):
    return html.escape(s, quote=True)


def t(x, y, s, c=TEXT, size=9, anchor='start', extra='', weight='bold'):
    return f"<text x='{x}' y='{y}' fill='{c}' font-size='{size}' {F} font-weight='{weight}' text-anchor='{anchor}' {extra}>{esc(s)}</text>"


def r(x, y, w, h, fill, rx=0, stroke=None, sw=1):
    s = f" stroke='{stroke}' stroke-width='{sw}'" if stroke else ''
    return f"<rect x='{x}' y='{y}' width='{w}' height='{h}' rx='{rx}' fill='{fill}'{s}/>"


def icon(kind, x, y, c):
    if kind == 'play':
        return f"<polygon points='{x},{y-6} {x+10},{y} {x},{y+6}' fill='{c}'/>"
    if kind == 'stop':
        return r(x, y - 5, 10, 10, c)
    if kind == 'rec':
        return f"<circle cx='{x+5}' cy='{y}' r='5.5' fill='{c}'/>"
    if kind == 'reco':
        return f"<circle cx='{x+5}' cy='{y}' r='4.8' fill='none' stroke='{c}' stroke-width='1.6'/>"
    return ''


def chip(x, y, label, filled):
    w = len(label) * 6.2 + 10
    out = r(x, y - 8, w, 16, REC if filled else 'none', 3, None if filled else REC, 1.4)
    out += t(x + 5, y + 3.5, label, INK if filled else REC, 9)
    return out, x + w


def screen(sx, sy, head, body, foot='', caption='', scale=1.0):
    """head: dict(icon, pos, bpm, chip=(label, filled), title, msg); body: list of svg strings in screen coords"""
    g = [f"<g transform='translate({sx},{sy}) scale({scale})'>", r(0, 0, 240, 240, BG, 6, '#333', 1)]
    g.append(icon(head.get('icon', 'play'), 6, 12, REC if head.get('icon', '').startswith('rec') else (TEXT if head.get('icon') == 'play' else MID)))
    if head.get('msg'):
        g.append(t(22, 15.5, head['msg'], head.get('msgc', TEXT), 9))
    else:
        g.append(t(22, 15.5, head.get('pos', '1.2'), TEXT if head.get('icon') == 'play' else MID, 10))
        g.append(t(50, 15.5, '124', TEXT, 10))
        g.append(t(72, 15.5, 'BPM', MID, 8))
        x = 98
        if head.get('chip'):
            s, x = chip(x, 12, *head['chip'])
            g.append(s)
        if head.get('title'):
            g.append(t(222, 15.5, head['title'], MID, 8.5, 'end'))
    g.append(r(226, 8, 10, 7, 'none', 1, MID, 1))
    g += body
    if foot:
        g.append(t(8, 232, foot, MID, 8.5))
    g.append('</g>')
    if caption:
        import textwrap
        for i, line in enumerate(textwrap.wrap(caption, 40)):
            g.append(t(sx + 120 * scale, sy + 240 * scale + 16 + i * 13, line, '#333', 10, 'middle', weight='normal'))
    return '\n'.join(g)


def cards(labels, values, hot=-1, recdot=-1):
    out = []
    for i in range(4):
        x = 3 + i * 59
        hc = hot == i
        out.append(r(x, 26, 57, 40, ACC if hc else SURF, 2))
        out.append(t(x + 4, 37, labels[i], INK if hc else MID, 8))
        out.append(t(x + 4, 56, values[i], INK if hc else TEXT, 10))
        if recdot == i:
            out.append(f"<circle cx='{x+50}' cy='{34}' r='3.5' fill='{REC}'/>")
            out.append(r(x, 63, 57, 3, REC))
    return out


def lanes(sel, marks, y0=72):
    """marks: {k: 'rec'|'reco'|'pin'}"""
    out = []
    y = y0
    for k in range(6):
        h = 22 if k == sel else 18
        col = TRK[k]
        out.append(r(3, y, 234, h, col if k == sel else SURF, 1))
        ink = INK if k == sel else TEXT
        m = marks.get(k)
        if m in ('rec', 'reco'):
            out.append(icon(m, 8, y + h / 2, INK if k == sel else REC))
        else:
            out.append(t(10, y + h / 2 + 4, str(k + 1), INK if k == sel else col, 11 if k == sel else 9))
        out.append(t(28, y + h / 2 + 3.5, NAMES[k], ink, 8.5))
        for s in range(16):
            on = (s * (k + 3) + k) % 6 == 0 or s % 8 == k % 4
            if on or k != sel:
                out.append(r(120 + s * 7, y + 3, 6, h - 6, (INK if k == sel else col) if on else LINE, 0))
            else:
                out.append(f"<rect x='{120 + s * 7}' y='{y + 3}' width='6' height='{h - 6}' fill='#000' fill-opacity='0.22'/>")
        y += h + 3
    return out


def keyrow(y, key, label, opts, picked, kc=MID):
    out = [r(6, y, 66, 22, SURF, 2), t(11, y + 15, key, kc, 8.5), t(26, y + 15, label, TEXT, 8.5)]
    w = (234 - 76) / len(opts)
    for i, o in enumerate(opts):
        x = 76 + i * w
        p = picked[i] if isinstance(picked, (list, tuple)) else (i == picked)
        fill = TEXT if p is True else (REC if p == 'rec' else SURF)
        out.append(r(x + 1, y, w - 3, 22, fill, 2))
        out.append(t(x + w / 2, y + 15, o, INK if p else TEXT, 8.5, 'middle'))
    return out


def svg(name, w, h, parts, title=''):
    s = [f"<svg xmlns='http://www.w3.org/2000/svg' width='{w}' height='{h}' viewBox='0 0 {w} {h}'>",
         r(0, 0, w, h, '#f4f4f2')]
    if title:
        s.append(t(16, 26, title, '#222', 15))
    s += parts
    s.append('</svg>')
    open(os.path.join(OUT, name), 'w').write('\n'.join(s))
    print(name)


HOME_C = (['CUTOFF', 'RES', 'ATTACK', 'RELEASE'], ['355 HZ', '79 %', '1.0 MS', '8.8 MS'])


def home(sel, marks, head, foot='HOLD HOME: SHIFT', hot=-1, recdot=-1, extra=None):
    b = cards(*HOME_C, hot=hot, recdot=recdot) + lanes(sel, marks)
    if extra:
        b += extra
    return head, b, foot


def put(parts, x, y, scr, cap, scale=1.0):
    head, body, foot = scr
    parts.append(screen(x, y, head, body, foot, cap, scale))


# ---------------------------------------------------------------- model A: follow
P = []
put(P, 20, 40, home(2, {2: 'rec'}, dict(icon='play', chip=('REC 3', True))), 'A1  recording: REC records the selected track (T3)')
put(P, 280, 40, home(4, {4: 'rec'}, dict(icon='play', chip=('REC 5', True))), 'A2  ALGORITHM to T5: the recording follows')
put(P, 540, 40, home(2, {0: 'rec', 2: 'rec', 4: 'rec'}, dict(icon='play', chip=('REC 1 3 5', True))), 'A3  pinned in the REC layer: 1 3 5, by channel')
lay = cards(['CLICK', 'CNT-IN', 'CLK LVL', 'FEEL'], ['REC', '1 BAR', 'MID', 'OFF'])
lay += keyrow(76, 'F', 'CLEAR', ['HOLD: CLEAR T3'], [False])
lay += keyrow(102, 'G', 'CLICK', ['OFF', 'REC', 'ON'], 1)
lay += keyrow(128, 'A', 'CNT-IN', ['OFF', '1 BAR', '2 BARS'], 1)
lay += keyrow(154, 'B', 'KNOBS', ['OFF', 'REC'], 1)
lay += [t(8, 192, 'RECORDS  (C4..A4)', MID, 8)]
for i in range(7):
    lab = 'FOLLOW' if i == 0 else str(i)
    x = 6 + (i * 33 if i else 0) + (12 if i else 0)
    w = 40 if i == 0 else 27
    x = 6 if i == 0 else 50 + (i - 1) * 31
    on = i in (1, 3, 5)
    P.append('')
    lay.append(r(x, 198, w, 22, REC if on else (SURF), 2))
    lay.append(t(x + w / 2, 213, lab, INK if on else (MID if i == 0 else TRK[i - 1]), 8.5, 'middle'))
P.append(screen(800, 40, dict(icon='play', chip=('REC 1 3 5', True), title='REC SET'), lay, '', 'A4  SHIFT + REC: the REC layer, a row of pins'))
svg('model-a-follow.svg', 1060, 335, P, 'Model A, "REC follows the selected track" (drawn)')

# ---------------------------------------------------------------- model B: exclusive arm
P = []
put(P, 20, 40, home(2, {0: 'rec'}, dict(icon='play', chip=('REC 1', True))), 'B1  T1 armed, T3 selected: the chip names T1')
put(P, 280, 40, home(2, {2: 'rec'}, dict(icon='play', msg='REC MOVED: T1 > T3', msgc=REC)), 'B2  REC on T3: T3 armed, T1 not (exclusive)')
put(P, 540, 40, home(2, {0: 'rec', 2: 'rec'}, dict(icon='play', msg='REC + T3: T1 T3 ARMED', msgc=REC)), 'B3  REC held + ALGORITHM: add a track')
put(P, 800, 40, home(2, {0: 'reco', 2: 'reco'}, dict(icon='stop', pos='1.1', chip=('REC 1 3', False))), 'B4  stopped: outlined, ready (PLAY records)')
svg('model-b-exclusive.svg', 1060, 335, P, 'Model B, "one armed track, more on purpose" (drawn)')

# ---------------------------------------------------------------- model C: arm marks + REC punches
P = []
put(P, 20, 40, home(2, {0: 'reco', 2: 'reco'}, dict(icon='stop', pos='1.1', chip=('ARMED 1 3', False)), foot='REC: RECORD   PLAY: PLAY'), 'C1  arm marks set, nothing recording')
put(P, 280, 40, home(2, {0: 'reco', 2: 'reco'}, dict(icon='play', chip=('ARMED 1 3', False)), foot='REC: PUNCH IN'), 'C2  playing: the marks wait for REC')
put(P, 540, 40, home(2, {0: 'rec', 2: 'rec'}, dict(icon='play', chip=('REC 1 3', True)), foot='REC: PUNCH OUT'), 'C3  REC: every armed track records')
lay = cards(['MODE', 'CNT-IN', 'PUNCH', 'KNOBS'], ['OVERDUB', '1 BAR', 'BAR', 'REC'])
for k in range(6):
    y = 74 + k * 24
    on = k in (0, 2)
    lay += [r(6, y, 228, 21, SURF, 2), t(12, y + 14.5, str(k + 1), TRK[k], 10), t(28, y + 14.5, NAMES[k], TEXT, 8.5),
            r(150, y + 3, 78, 15, REC if on else 'none', 2, None if on else MID, 1),
            t(189, y + 14, 'ARMED' if on else 'ARM', INK if on else MID, 8, 'middle')]
P.append(screen(800, 40, dict(icon='stop', pos='1.1', title='ARM'), lay, 'KEYS C..A: ARM 1..6', 'C4  SHIFT + REC: the arm list'))
svg('model-c-punch.svg', 1060, 335, P, 'Model C, "arm marks + REC punches in" (drawn)')

# ---------------------------------------------------------------- model D: record view
P = []
def recview(state):
    b = cards(['MODE', 'CNT-IN', 'CLICK', 'KNOBS'], ['LIVE', '1 BAR', 'REC', 'REC'])
    src = ['KEYS', 'MIDI 2', 'MIDI 3', '--', '--', '--']
    for k in range(6):
        y = 72 + k * 20
        on = k in (0, 1)
        b += [r(4, y, 232, 18, TRK[k] if k == 0 else SURF, 2),
              (icon('rec' if state == 'rec' else 'reco', 9, y + 9, INK if k == 0 else REC) if on else t(10, y + 13, str(k + 1), INK if k == 0 else TRK[k], 9)),
              t(26, y + 13, NAMES[k], INK if k == 0 else TEXT, 8.5),
              t(110, y + 13, src[k], INK if k == 0 else MID, 8)]
        if state == 'rec' and on:
            n = ['14 NOTES', '6 NOTES'][k]
            b.append(t(230, y + 13, n, INK if k == 0 else REC, 8, 'end'))
    if state == 'rec':
        b += [r(4, 208, 232, 6, SURF, 2), r(4, 208, 150, 6, REC, 2), t(8, 204, 'LOOP 3  BAR 2 OF 4', REC, 8)]
    return b
P.append(screen(20, 40, dict(icon='stop', pos='1.1', title='RECORD'), recview('ready'), 'PLAY: RECORD   REC: CLOSE', 'D1  REC opens the record view: arm, source'))
P.append(screen(280, 40, dict(icon='play', chip=('REC 1 2', True), title='RECORD'), recview('rec'), 'REC: STOP RECORDING', 'D2  recording: what goes in, where, the loop'))
put(P, 540, 40, home(0, {0: 'rec', 1: 'rec'}, dict(icon='play', chip=('REC 1 2', True))), 'D3  left the view: still recording (the chip)')
svg('model-d-view.svg', 800, 335, P, 'Model D, "a record view" (drawn)')

# ---------------------------------------------------------------- model E: named modes
P = []
roll = [r(3, 26, 234, 40, SURF, 2), t(8, 50, 'PITCH A2   START 7   LENGTH 1   VELO 96', TEXT, 8)]
roll += [r(14, 72, 220, 140, '#111', 1)]
for s in range(16):
    roll.append(r(14 + s * 13.7, 72, 1, 140, LINE))
notes = [(0, 150), (2, 160), (3, 100), (5, 160), (6, 170), (8, 120), (10, 180), (12, 140), (14, 110)]
for s, y in notes:
    roll.append(r(16 + s * 13.7, y, 11, 4, TRK[0]))
P.append(screen(20, 40, dict(icon='stop', pos='1.1', chip=('STEP 1', False), title='NOTES 7'), roll + [r(14 + 6 * 13.7, 70, 14, 144, 'none', 0, REC, 1.5)], 'KEYS: WRITE   REC: STEP OFF', 'E1  REC: STEP mode on any page (NOTES opens)'))
P.append(screen(280, 40, dict(icon='play', chip=('LIVE 1', True), title='NOTES 7'), roll + [r(14 + 9 * 13.7, 72, 1.5, 140, ACC)], 'KEYS: RECORD   REC: LIVE OFF', 'E2  REC + PLAY: LIVE mode'))
put(P, 540, 40, home(0, {0: 'rec'}, dict(icon='play', chip=('LIVE 1', True))), 'E3  LIVE on HOME, the same chip')
svg('model-e-modes.svg', 800, 335, P, 'Model E, "STEP and LIVE are two named modes" (drawn)')

# ---------------------------------------------------------------- the recommendation's extras
P = []
put(P, 20, 40, home(0, {0: 'rec'}, dict(icon='play', chip=('REC 1', True)), hot=2, recdot=2), 'R1  a knob written while recording: a red dot and a red gauge')
put(P, 280, 40, home(0, {0: 'rec'}, dict(icon='play', chip=('REC 1', True)), hot=2), 'R2  without the dot (as today): the turn looks like any other')
put(P, 540, 40, home(0, {0: 'rec'}, dict(icon='play', msg='ERASING T1', msgc=REC, chip=None)), 'R3  EDIT held while recording: erase under the playhead')
svg('rec-extras.svg', 800, 335, P, 'Recommendation, the smaller signs (drawn)')
