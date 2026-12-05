#!/usr/bin/env python3
"""The doc's pictures, from the renders in build/design/{now,A,B,C}/ppm (tools/render.py after each patch).

    python3 research/07-firmware/design/seq-marks/tools/make_sheets.py
"""
import os, sys

sys.path.insert(0, os.path.dirname(__file__))
from sheet import Img, load, grid, ROOT
import colours

OUT = os.path.join(ROOT, 'research', '07-firmware', 'design', 'seq-marks', 'img')
D = {k: os.path.join(ROOT, 'build', 'design', k, 'ppm') for k in ('now', 'A', 'B', 'C')}
NAMES = {'now': 'NOW', 'A': 'A  COLOUR ROLES', 'B': 'B  GLYPHS', 'C': 'C  THE RAIL'}

# the views, each a scene and the part of the screen (x, y, w, h) that holds its marks, and a zoom
VIEWS = [
    ('NOTES: PIANO ROLL', 'scene_mk_roll', (96, 73, 64, 133), 3),
    ('NOTES: DRUM GRID', 'scene_mk_grid', (60, 73, 110, 60), 3),
    ('FEEL: STEP TILES', 'scene_mk_tiles', (0, 73, 240, 140), 2),
    ('PATTERN: STEP BARS', 'scene_mk_pattern', (20, 73, 200, 62), 2),
    ('SONG: TIMELINE', 'scene_mk_song', (0, 73, 240, 140), 2),
    ('AUTOMATION: LIST', 'scene_mk_auto', (0, 73, 240, 140), 2),
    ('HOME: LANES', 'scene_mk_home', (90, 73, 150, 140), 2),
    ('HEADER: PATTERN TAG', 'scene_mk_roll_rec', (0, 0, 240, 24), 2),
]
# every affected state, for the full-screen sheets
FULL = ['scene_mk_roll', 'scene_mk_roll_rec', 'scene_mk_grid', 'scene_mk_tiles', 'scene_mk_pattern', 'scene_mk_home',
        'scene_mk_song', 'scene_mk_auto', 'scene_roll_ties', 'scene_roll_chords', 'scene_notes_range',
        'scene_notes_pick', 'scene_drum_locks', 'scene_step_tiles', 'scene_step_tiles_drum', 'scene_feel_range',
        'scene_pattern', 'scene_song_playing', 'scene_song_tl_range', 'scene_auto_list', 'scene_step_mark',
        'scene_notes_chain', 'scene_home', 'scene_six_song']


def crop(k, sid, box, z):
    x, y, w, h = box
    return load(D[k], sid).crop(x, y, w, h).scale(z)


def closeups(keys, name):
    """rows: the views; columns: the languages"""
    cells = []
    for title, sid, box, z in VIEWS:
        for k in keys:
            cells.append((crop(k, sid, box, z), (NAMES[k] if title == VIEWS[0][0] else '') or ''))
    # the rows differ in height: lay them out row by row
    gap, lab = 14, 22
    cols = len(keys)
    cw = max(c.w for c, _ in cells)
    rows = []
    for r in range(len(VIEWS)):
        rows.append(cells[r * cols:(r + 1) * cols])
    W = gap + cols * (cw + gap)
    H = 40 + sum(lab + max(c.h for c, _ in row) + gap for row in rows) + lab
    o = Img(W, H, (40, 40, 40))
    for i, k in enumerate(keys):
        o.text(gap + i * (cw + gap), 12, NAMES[k], (255, 255, 255), 2)
    y = 40
    for (title, sid, box, z), row in zip(VIEWS, rows):
        o.text(gap, y + 4, title + '   (' + sid.replace('scene_', '') + ')', (190, 190, 190), 2)
        y += lab
        for i, (c, _) in enumerate(row):
            o.paste(c, gap + i * (cw + gap), y)
        y += max(c.h for c, _ in row) + gap
    o.save(os.path.join(OUT, name))


def full(k, name, ids, cols=4, z=1):
    cells = [(load(D[k], i).scale(z) if z > 1 else load(D[k], i), i.replace('scene_', '')) for i in ids]
    grid(cells, cols, title=NAMES[k] + ' (REAL RENDERS)', sc=2 if z > 1 else 1, label_h=22 if z > 1 else 12).save(
        os.path.join(OUT, name))


def pairs(name, ids, keys=('now', 'A', 'B', 'C')):
    """one state per row, the languages side by side, 1x"""
    cells = []
    for i in ids:
        for k in keys:
            cells.append((load(D[k], i), (NAMES[k] + ': ' if True else '') + i.replace('scene_', '')))
    grid(cells, len(keys), sc=1, label_h=12).save(os.path.join(OUT, name))


def marks_matrix():
    """today's marks one by one, at 4x: rows the views, columns playhead, cursor, lock, tag"""
    k = 'now'
    M = [  # view, (scene, box) for the playhead, the cursor, the lock (None: none there)
        ('ROLL', ('scene_mk_roll', (138, 78, 24, 34)), ('scene_mk_roll', (100, 73, 30, 34)), ('scene_mk_roll', (100, 190, 60, 20))),
        ('GRID', ('scene_mk_grid', (138, 73, 30, 24)), ('scene_mk_grid', (76, 90, 36, 26)), ('scene_mk_grid', (60, 73, 50, 12))),
        ('TILES', ('scene_mk_tiles', (26, 175, 40, 30)), ('scene_mk_tiles', (112, 76, 40, 54)), ('scene_mk_tiles', (52, 76, 40, 24))),
        ('PATTERN', ('scene_mk_pattern', (124, 74, 40, 30)), ('scene_mk_pattern', (38, 74, 40, 30)), None),
        ('TIMELINE', ('scene_mk_song', (80, 73, 50, 70)), ('scene_mk_song', (0, 73, 240, 60)), None),
        ('AUTO LIST', None, ('scene_mk_auto', (0, 122, 240, 22)), ('scene_mk_auto', (0, 94, 120, 48))),
        ('HOME', ('scene_mk_home', (160, 76, 50, 60)), None, None),
    ]
    cells = []
    for row in M:
        name, parts = row[0], row[1:]
        for j, p in enumerate(parts):
            if p:
                sid, box = p
                c = load(D[k], sid).crop(*box)
                z = 4 if box[2] <= 60 else 3 if box[2] <= 80 else 2
                cells.append((c.scale(z), name + ': ' + ('PLAYHEAD', 'CURSOR', 'LOCK')[j]))
            else:
                cells.append((Img(8, 8, (40, 40, 40)), name + ': ' + ('PLAYHEAD', 'CURSOR', 'LOCK')[j] + ' (NONE)'))
    grid(cells, 3, title='TODAY: EACH MARK IN EACH VIEW (REAL RENDERS, ZOOMED)', sc=2, label_h=22).save(
        os.path.join(OUT, 'now-marks-matrix.png'))


def legend(k, name):
    """a drawing: the language's three marks on a neutral step, big"""
    S = 6
    o = Img(3 * 150 + 40, 190, (40, 40, 40))
    o.text(10, 8, NAMES[k] + ': THE RULES (DRAWING)', (255, 255, 255), 2)
    bg, surf, text, acc, mid, ink = (12, 12, 12), (30, 30, 30), (255, 255, 255), (61, 155, 255), (182, 182, 182), (12, 12, 12)
    trk = (255, 90, 54)
    for j, what in enumerate(('PLAYHEAD', 'CURSOR', 'LOCK')):
        cell = Img(24, 22, surf)
        cell.rect(7, 6, 9, 12, trk)                    # a step: a note bar of the track's colour
        if k == 'A':
            if j == 0: cell.rect(4, 2, 2, 20, acc)
            if j == 1: cell.frame(5, 4, 13, 16, text)
            if j == 2: cell.rect(12, 7, 3, 3, ink)
        if k == 'B':
            if j == 0:
                cell.rect(8, 6, 7, 16, (60, 60, 60)); cell.rect(9, 8, 5, 10, trk)
                cell.rect(9, 1, 5, 1, text); cell.rect(10, 2, 3, 1, text); cell.rect(11, 3, 1, 1, text)
            if j == 1:
                for (x, y, dx, dy) in ((5, 4, 1, 1), (17, 4, -1, 1), (5, 19, 1, -1), (17, 19, -1, -1)):
                    for a in range(3):
                        cell.set(x + a * dx, y, text); cell.set(x, y + a * dy, text)
            if j == 2:
                cell.rect(10, 8, 2, 4, ink); cell.rect(9, 9, 4, 2, ink)
        if k == 'C':
            cell.rect(0, 0, 24, 4, (50, 50, 50))
            if j == 0: cell.rect(6, 0, 11, 4, acc); cell.rect(11, 4, 1, 18, acc)
            if j == 1: cell.rect(6, 0, 11, 4, text); cell.frame(5, 5, 13, 15, text)
            if j == 2: cell.rect(14, 0, 2, 4, mid)
        o.paste(cell.scale(S), 10 + j * 150, 40)
        o.text(10 + j * 150, 40 + 22 * S + 6, what, (220, 220, 220), 2)
    o.save(os.path.join(OUT, name))


def main():
    os.makedirs(OUT, exist_ok=True)
    marks_matrix()
    closeups(['now', 'A', 'B', 'C'], 'closeups-all.png')
    for k in ('now', 'A', 'B', 'C'):
        full(k, 'full-%s.png' % k.lower(), FULL, cols=6)
    for k in ('A', 'B', 'C'):
        closeups(['now', k], 'closeups-%s.png' % k.lower())
        legend(k, 'legend-%s.png' % k.lower())
    pairs('pairs-accents.png', ['scene_roll_ties', 'scene_notes_pick'])
    # colour blindness: today's grid (T4 violet) and REC with T1's tag; each language's grid
    colours.cvd_sheet(D['now'], os.path.join(OUT, 'cvd-now.png'), ['scene_mk_grid', 'scene_mk_roll_rec'])
    for k in ('A', 'B', 'C'):
        colours.cvd_sheet(D[k], os.path.join(OUT, 'cvd-%s.png' % k.lower()), ['scene_mk_grid'])
    print(OUT, sorted(os.listdir(OUT)))


if __name__ == '__main__':
    main()
