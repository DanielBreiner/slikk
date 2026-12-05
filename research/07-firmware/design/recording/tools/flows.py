#!/usr/bin/env python3
"""Flow and state diagrams (SVG) for research/07-firmware/design/recording."""
import os, html, textwrap
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'img')
REC, INK, BG = '#e8383b', '#1c1c1c', '#f4f4f2'
KEY, SEE, BAD, GOOD = '#2b2b2b', '#ffffff', '#fde4e4', '#e3f4e6'
FONT = "font-family='Helvetica,Arial,sans-serif'"


def esc(s):
    return html.escape(s, quote=True)


def text(x, y, s, size=11, c=INK, anchor='start', weight='normal'):
    return f"<text x='{x}' y='{y}' font-size='{size}' fill='{c}' {FONT} font-weight='{weight}' text-anchor='{anchor}'>{esc(s)}</text>"


def box(x, y, w, h, kind, label, note=None):
    fill = {'key': KEY, 'see': SEE, 'bad': BAD, 'good': GOOD}[kind]
    stroke = {'key': KEY, 'see': '#999', 'bad': REC, 'good': '#3a9a4a'}[kind]
    c = '#fff' if kind == 'key' else INK
    out = [f"<rect x='{x}' y='{y}' width='{w}' height='{h}' rx='6' fill='{fill}' stroke='{stroke}' stroke-width='1.4'/>"]
    lines = textwrap.wrap(label, max(8, int(w / 6.3)))
    y0 = y + h / 2 - (len(lines) - 1) * 7 + 4
    for i, l in enumerate(lines):
        out.append(text(x + w / 2, y0 + i * 14, l, 11, c, 'middle', 'bold' if kind == 'key' else 'normal'))
    if note:
        for i, l in enumerate(textwrap.wrap(note, max(8, int(w / 5.6)))):
            out.append(text(x + w / 2, y + h + 14 + i * 12, l, 9.5, REC if kind == 'bad' else '#555', 'middle'))
    return out


def arrow(x1, y, x2):
    return [f"<line x1='{x1}' y1='{y}' x2='{x2 - 6}' y2='{y}' stroke='#777' stroke-width='1.5'/>",
            f"<polygon points='{x2},{y} {x2 - 7},{y - 4} {x2 - 7},{y + 4}' fill='#777'/>"]


def flow(y, title, steps, w=118, gap=22, x0=200):
    out = []
    for i, l in enumerate(textwrap.wrap(title, 28)):
        out.append(text(16, y + 18 + i * 14, l, 12, INK, 'start', 'bold' if i == 0 else 'normal'))
    x = x0
    for i, st in enumerate(steps):
        kind, label = st[0], st[1]
        note = st[2] if len(st) > 2 else None
        out += box(x, y, w, 46, kind, label, note)
        if i + 1 < len(steps):
            out += arrow(x + w, y + 23, x + w + gap)
        x += w + gap
    return out


def svg(name, w, h, parts, title, legend=True):
    s = [f"<svg xmlns='http://www.w3.org/2000/svg' width='{w}' height='{h}' viewBox='0 0 {w} {h}'>",
         f"<rect width='{w}' height='{h}' fill='{BG}'/>", text(16, 28, title, 16, INK, 'start', 'bold')]
    if legend:
        lx = w - 470
        for i, (k, l) in enumerate([('key', 'a press'), ('see', 'what you see'), ('bad', 'a trap today'), ('good', 'better')]):
            s += box(lx + i * 115, 12, 22, 18, k, '')
            s.append(text(lx + i * 115 + 28, 25, l, 11))
    s += parts
    s.append('</svg>')
    open(os.path.join(OUT, name), 'w').write('\n'.join(s))
    print(name)


ROW = 104
today = []
y = 56
today += flow(y, 'F1 Jam a loop live (transport stopped, on HOME)', [
    ('key', 'REC'), ('see', 'count-in (if set), then playing', 'REC took the place of PLAY in the header'),
    ('key', 'play the keys'), ('see', 'notes land on T1, quantised, overdubbed'),
    ('key', 'REC'), ('bad', 'disarmed, still playing', 'one undo for the pass (SAVE held)')])
y += ROW
today += flow(y, 'F2 Record a part from an external keyboard (MIDI ch 3, ROUT CH1-6)', [
    ('key', 'ALGORITHM to T3'), ('key', 'REC'), ('see', 'count-in, playing, T3 records'),
    ('bad', 'keyboard on ch 1?', 'ch 1 plays T1, not T3; T1 isn\'t armed, so nothing records (a MIDI dot on lane 1 is the only clue)'),
    ('key', 'REC'), ('see', 'disarmed')])
y += ROW
today += flow(y, 'F3 Step-enter notes (stopped)', [
    ('key', 'SEQ > NOTES'), ('key', 'REC'), ('bad', 'transport stays stopped', 'on HOME the same REC would start PLAY'),
    ('key', 'keys, PRESETS'), ('see', 'notes written at the cursor, it moves on'),
    ('bad', 'PLAY', 'now the same arm records live (count-in first)')])
y += ROW
today += flow(y, 'F4 Record knob moves (motion)', [
    ('key', 'REC'), ('see', 'playing, armed'), ('key', 'turn a knob'),
    ('bad', 'the card lights as any turn does', 'nothing says it is being written; only the selected track; 64 records shared'),
    ('key', 'REC'), ('see', 'AUTOMATION shows the records')])
y += ROW
today += flow(y, 'F5 Record several tracks from a multi-channel MIDI source', [
    ('key', 'T1, REC'), ('bad', 'transport starts', 'arming from stop always starts it (not on NOTES)'),
    ('key', 'T3, REC; T5, REC'), ('bad', 'header: a filled ring', 'says "the selected one is armed", not which others'),
    ('key', 'REC on T3'), ('bad', 'all three disarmed', 'no way to drop just one')])
svg('flows-today.svg', 1080, 590, today, 'The five flows today (drawn from the code)')

prop = []
y = 56
prop += flow(y, 'F1 Jam a loop live', [
    ('key', 'REC'), ('good', 'chip REC 1 outlined: ready', 'the transport icon stays the transport'),
    ('key', 'PLAY'), ('see', 'count-in names T1, then REC 1 filled'),
    ('key', 'play the keys'), ('key', 'REC'), ('good', 'recording off, still playing; one undo')])
y += ROW
prop += flow(y, 'F2 External keyboard into T3', [
    ('key', 'ALGORITHM to T3'), ('key', 'REC (playing)'), ('good', 'REC 3 filled, lane 3 a red disc'),
    ('see', 'MIDI ch 3 (or SEL) records into T3'), ('key', 'REC'), ('see', 'off')])
y += ROW
prop += flow(y, 'F3 Step entry', [
    ('key', 'SEQ > NOTES'), ('key', 'REC'), ('good', 'chip STEP 1, the cursor red', 'stopped + NOTES: the keys write; the same REC everywhere'),
    ('key', 'keys, PRESETS'), ('key', 'PLAY'), ('good', 'chip turns REC 1 filled: live')])
y += ROW
prop += flow(y, 'F4 Knob moves', [
    ('key', 'REC'), ('key', 'PLAY'), ('key', 'turn a knob'),
    ('good', 'the card has a red dot and gauge: written', 'REC SET > KNOBS OFF records notes only'),
    ('key', 'REC'), ('see', 'AUTOMATION shows the records')])
y += ROW
prop += flow(y, 'F5 Several tracks from multi-channel MIDI', [
    ('key', 'SHIFT + REC'), ('good', 'REC layer: pin 1 3 5', 'keys C4..A4; FOLLOW when none'),
    ('key', 'PLAY (or REC)'), ('good', 'chip REC 1 3 5; three red discs'),
    ('key', 'REC'), ('good', 'all off; the pins stay for next time')])
svg('flows-proposed.svg', 1080, 590, prop, 'The five flows with the recommendation (drawn)')

# the recommendation's states
P = []
def node(x, y, w, h, title, sub, fill):
    out = [f"<rect x='{x}' y='{y}' width='{w}' height='{h}' rx='10' fill='{fill}' stroke='#555' stroke-width='1.4'/>",
           text(x + w / 2, y + 22, title, 13, INK, 'middle', 'bold')]
    for i, l in enumerate(textwrap.wrap(sub, int(w / 6))):
        out.append(text(x + w / 2, y + 40 + i * 13, l, 10, '#444', 'middle'))
    return out
def edge(x1, y1, x2, y2, label, dy=-6):
    import math
    a = math.atan2(y2 - y1, x2 - x1)
    hx, hy = x2 - 8 * math.cos(a), y2 - 8 * math.sin(a)
    px, py = -math.sin(a) * 4, math.cos(a) * 4
    return [f"<line x1='{x1}' y1='{y1}' x2='{hx}' y2='{hy}' stroke='#666' stroke-width='1.4'/>",
            f"<polygon points='{x2},{y2} {hx + px},{hy + py} {hx - px},{hy - py}' fill='#666'/>",
            (text(x1 + 6, (y1 + y2) / 2 + 4, label, 10.5, '#222', 'start', 'bold') if abs(x2 - x1) < 1 else
             text((x1 + x2) / 2, (y1 + y2) / 2 + dy, label, 10.5, '#222', 'middle', 'bold'))]
P += node(40, 70, 190, 74, 'OFF', 'REC dark; keys play, MIDI plays; TAKE and FREE TAKE log', '#ffffff')
P += node(340, 70, 200, 74, 'READY', 'stopped; REC blinks; chip outlined "REC 3"; on NOTES: STEP, keys write steps', '#fff3f3')
P += node(650, 70, 180, 74, 'COUNT-IN', 'beats counted; names the tracks; notes in the last 1/8 kept', '#fff3f3')
P += node(650, 250, 180, 74, 'RECORDING', 'REC lit; chip filled; lanes red discs; knobs written', '#ffd9d9')
P += node(40, 250, 190, 74, 'PLAYING', 'REC dark; the take log runs (SHIFT + SAVE: TAKE)', '#ffffff')
P += edge(230, 98, 340, 98, 'REC')
P += edge(340, 120, 230, 120, 'REC', 16)
P += edge(540, 100, 650, 100, 'PLAY', -6)
P.append(text(595, 120, '(count-in set)', 9.5, '#444', 'middle'))
P += edge(740, 144, 740, 250, 'last beat', 0)
P += edge(510, 144, 660, 250, '', 0)
P.append(text(520, 200, 'PLAY (no count-in)', 10.5, '#222', 'end', 'bold'))
P += edge(690, 250, 540, 144, '', 0)
P.append(text(640, 180, 'PLAY: stop', 10.5, '#222', 'start', 'bold'))
P += edge(230, 272, 650, 272, 'REC: records now', -6)
P += edge(650, 302, 230, 302, 'REC: off, plays on', 16)
P += edge(100, 144, 100, 250, 'PLAY', 0)
P += edge(160, 250, 160, 144, 'PLAY: stop', 0)
P.append(text(40, 362, 'What records: the selected track (FOLLOW), or the tracks pinned in the REC layer. MIDI: each track its channel (ROUT CH1-6) or every channel the selected (SEL).', 11))
P.append(text(40, 380, 'REC never starts the transport; REC held + PLAY is one gesture for "record from here now". Owner\'s call: keep today\'s one-press REC-starts-PLAY as an option?', 11))
svg('states-proposed.svg', 1100, 400, P, 'The recommendation as states (drawn)', legend=False)

# today's states, for comparison
P = []
P += node(40, 70, 190, 80, 'NOT ARMED', 'keys play; REC LED dark', '#ffffff')
P += node(360, 60, 220, 100, 'ARMED, STOPPED', 'header: filled ring (selected) or outlined (another); lanes outlined; on NOTES: keys write steps; elsewhere: nothing', '#fff3f3')
P += node(360, 240, 220, 90, 'ARMED, PLAYING', 'header ring; lanes filled; mixer squares; keys, MIDI, the selected track\'s knobs record', '#ffd9d9')
P += node(700, 150, 150, 70, 'COUNT-IN', 'the page covered; PLAY stops', '#fff3f3')
P += edge(230, 98, 360, 98, 'REC on NOTES')
P += edge(230, 132, 360, 262, '', 0)
P.append(text(330, 175, 'REC elsewhere (stopped: starts PLAY,', 10.5, '#222', 'end', 'bold'))
P.append(text(330, 189, 'count-in first), or while playing', 10.5, '#222', 'end', 'bold'))
P += edge(580, 110, 700, 170, 'PLAY', 0)
P += edge(700, 210, 580, 270, 'last beat', 0)
P += edge(360, 300, 230, 145, '', 0)
P.append(text(200, 250, 'REC on an armed track:', 10.5, '#222', 'end', 'bold'))
P.append(text(200, 264, 'EVERY track off', 10.5, '#222', 'end', 'bold'))
P += edge(580, 300, 600, 160, '', 0)
P.append(text(660, 300, 'PLAY: stop, stays armed', 10.5, '#222', 'start', 'bold'))
P.append(text(40, 372, 'REC on a not-armed track while another is armed: adds it (and, stopped, starts PLAY). The arm survives stops and page changes; projects don\'t keep it.', 11))
svg('states-today.svg', 880, 390, P, 'Today as states (drawn from the code)', legend=False)
