#!/usr/bin/env python3
"""The screen library: every screen of the UI and its states, numbered, as one browsable page.

    python3 tools/screens/library.py            # render, number, write build/screens/site/
    python3 tools/screens/library.py --no-render  # reuse build/screens/ppm and screens.tsv

How:
  1. tests/ui_render.c with SCREENS_DIR set renders every scene (the renderer's hand-made states) and every page
     (each engine's own EDIT pages, the others once), each page with SHIFT held too, and HOME's cards per engine,
     in SKIFF, to build/screens/ppm/, and writes build/screens/screens.tsv (what each one shows).
  2. This script groups them: a *screen* is a page, a layer, a menu tab, a dialog, the NAME keyboard ...; its
     *states* are the renders of it (default, SHIFT held, the scenes).
  3. Numbers are kept in tools/screens/numbers.tsv: a screen keeps its number for good, a new one gets the next
     free number of its section. Commit the file when it changes.
  4. Writes build/screens/site/: index.html and a sprite sheet per section.

To recreate one state: its id is the renderer's (scene_<name>: tests/ui_render.c's S_NAME; page_<engine>_<page>,
shift_<engine>_<page>, home_<engine>); the PPM is build/screens/ppm/<PALETTE>_<id>.ppm.
"""
import html, json, os, re, struct, subprocess, sys, zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
OUT = os.path.join(ROOT, 'build', 'screens')
SITE = os.path.join(OUT, 'site')
NUMBERS = os.path.join(ROOT, 'tools', 'screens', 'numbers.tsv')
PALS = ['SKIFF']                            # (the relayout: one look, no themes)
W = H = 240
COLS = 12                                   # sprite sheet columns

# sections, in order: (number, key, title, what is in it)
SECTIONS = [
    (1, 'home', 'HOME', 'The overview: every track, the cards of the selected one'),
    (2, 'fam1', 'ENV', 'Envelopes'),
    (3, 'fam2', 'LFO', 'LFOs and the mod matrix'),
    (4, 'fam3', 'FX', 'The track\'s effects'),
    (5, 'fam4', 'SCALE', 'Scale, chord, follow'),
    (6, 'fam5', 'EDIT', 'Each engine\'s own pages'),
    (7, 'fam6', 'GLO', 'Global: voice, buses, mixer'),
    (8, 'fam7', 'SAVE', 'Presets, user sounds, projects, patterns'),
    (9, 'fam8', 'ARP', 'Arpeggiator'),
    (10, 'fam9', 'SEQ', 'Notes, feel, automation, pattern, song'),
    (11, 'fam10', 'TRACKS', 'Tracks'),
    (12, 'layer', 'Layers', 'A page button held: its map of shortcuts'),
    (13, 'menu', 'MENU', 'HOME held and let go: the settings, by tab'),
    (14, 'dialog', 'Dialogs', 'OCT- / OCT+ confirmations'),
    (15, 'name', 'NAME', 'The keyboard that names projects and sounds'),
    (16, 'header', 'Header, messages, boxes', 'The top bar\'s states, messages, refusals, the TAKE and undo boxes'),
    (17, 'system', 'System', 'Splash, calibration, update, ABOUT'),
]
PER_ENGINE = {'EDIT 1', 'EDIT 2'}

HEADER_GROUPS = [                           # scene name prefix -> header screen
    (('head_', 'countin', 'batt_'), 'Top bar'),
    (('message', 'hint_'), 'Messages'),
    (('msg_',), 'Refusals and warnings'),
    (('state_',), 'States'),
    (('take_', 'undo_box', 'free_take'), 'Boxes'),
]
SKIP = ('scene_mock_',)                     # the old redesign's comparison scenes


def render():
    fv = re.search(r'#define FELUCCA_VERSION "([^"]*)"', open(os.path.join(ROOT, 'firmware/src/felucca.c')).read()).group(1)
    exe = os.path.join(ROOT, 'build', 'ui_render')
    subprocess.check_call(['cc', '-O1', '-w', f'-DFELUCCA_VERSION="{fv}"', '-D__DATE__="Jan  1 2026"', '-Ibuild/gen',
                           '-Ifirmware/src', '-Itests', '-o', exe, 'tests/ui_render.c', '-lm'], cwd=ROOT)
    os.makedirs(os.path.join(OUT, 'ppm'), exist_ok=True)
    for f in os.listdir(os.path.join(OUT, 'ppm')):
        os.remove(os.path.join(OUT, 'ppm', f))
    subprocess.check_call([exe], cwd=ROOT, env=dict(os.environ, SCREENS_DIR=OUT), stdout=subprocess.DEVNULL)


def rppm(path):
    b = open(path, 'rb').read()
    parts = b.split(maxsplit=4)
    w, h = int(parts[1]), int(parts[2])
    return w, h, parts[4][:w * h * 3]


def write_png(path, w, h, px):
    raw = b''.join(b'\0' + px[y * w * 3:(y + 1) * w * 3] for y in range(h))
    def chunk(t, d):
        c = struct.pack('>I', len(d)) + t + d
        return c + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) +
                           chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def label(i):
    s = i.split('_', 1)[1] if i.startswith('scene_') else i
    return s.replace('_', ' ')


def classify(rows):
    """-> {section key: {screen key: {'title', 'note', 'states': [ids]}}} in render order"""
    out = {k: {} for _, k, _, _ in SECTIONS}
    def put(sec, key, title, note, sid, first=False):
        sc = out[sec].setdefault(key, {'title': title, 'note': note, 'states': [], 'order': len(out[sec])})
        if first:
            sc['states'].insert(0, sid)
        else:
            sc['states'].append(sid)
    # pages first (their default state leads), then the scenes in the renderer's order
    rows = sorted(rows, key=lambda r: 0 if r['id'].startswith(('page_', 'home_')) else 1 if r['id'].startswith('shift_') else 2)
    for r in rows:
        i, surf, eng = r['id'], r['surface'], r['engine']
        if i.startswith(SKIP):
            continue
        kind, _, what = surf.partition(':')
        name = i[6:] if i.startswith('scene_') else ''
        hg = next((t for pre, t in HEADER_GROUPS if name.startswith(pre)), None)
        if hg and kind in ('home', 'page'):
            put('header', 'header:' + hg, hg, '', i)
        elif kind in ('page', 'shift') and what != 'HOME':
            sec = 'fam%s' % r['fam'] if 'fam%s' % r['fam'] in out else 'home'
            key = 'page:' + what + ('@' + eng if what in PER_ENGINE else '')
            title = what + (' · ' + eng if what in PER_ENGINE else '')
            put(sec, key, title, '' if what in PER_ENGINE else '', i, first=i.startswith('page_'))
        elif kind in ('home', 'shift'):
            put('home', 'home', 'HOME', '', i, first=i == 'home_analog')
        elif kind == 'layer':
            put('layer', 'layer:' + what, what + ' layer', '', i)
        elif kind == 'menu':
            put('menu', 'menu:' + what, 'MENU · ' + what, '', i)
        elif kind == 'dialog':
            put('dialog', 'dialog:' + name, label(i).upper(), '', i)
        elif kind == 'name':
            put('name', 'name', 'NAME', '', i)
        elif kind == 'about':
            put('system', 'about', 'ABOUT', '', i)
        else:
            put('system', 'system:' + name, label(i).upper(), '', i)
    return out


def load_numbers():
    nums = {}
    if os.path.exists(NUMBERS):
        for line in open(NUMBERS):
            if line.strip() and not line.startswith('#'):
                k, n = line.rstrip('\n').rsplit('\t', 1)
                nums[k] = n
    return nums


def main():
    if '--no-render' not in sys.argv:
        render()
    rows = []
    with open(os.path.join(OUT, 'screens.tsv')) as f:
        head = f.readline().rstrip('\n').split('\t')
        for line in f:
            rows.append(dict(zip(head, line.rstrip('\n').split('\t'))))
    meta = {r['id']: r for r in rows}
    groups = classify(rows)
    nums = load_numbers()
    used = set(nums.values())
    data, sheets = [], {}
    os.makedirs(SITE, exist_ok=True)
    total = 0
    for snum, skey, stitle, snote in SECTIONS:
        screens = list(groups[skey].items())
        if skey.startswith('fam'):               # pages in the firmware's order (PAGES), engines in theirs
            screens.sort(key=lambda kv: (int(meta[kv[1]['states'][0]]['page']), kv[1]['order']))
        sec = {'n': snum, 'title': stitle, 'note': snote, 'screens': []}
        cells = []
        for key, sc in screens:
            k = 'S\t' + skey + '\t' + key
            if k not in nums:
                n = 1
                while f'{snum}.{n}' in used:
                    n += 1
                nums[k] = f'{snum}.{n}'
                used.add(nums[k])
            num = nums[k]
            states = []
            for sid in sc['states']:
                kk = 'T\t' + sid
                if kk not in nums or not nums[kk].startswith(num + '.'):
                    j = 1
                    while f'{num}.{j}' in used:
                        j += 1
                    nums[kk] = f'{num}.{j}'
                    used.add(nums[kk])
                r = meta[sid]
                lab = ('Default' + (' · ' + r['engine'] if key.startswith('page:EDIT') or sid.startswith('home_') else '')
                       if sid.startswith(('page_', 'home_')) else 'SHIFT held' if sid.startswith('shift_') else label(sid))
                if sid.startswith('home_') and sid != 'home_analog':
                    lab = r['engine'] + ' cards'
                states.append({'n': nums[kk], 'id': sid, 'label': lab, 'cell': len(cells),
                               'flags': r['flags'].strip()})
                cells.append(sid)
            states.sort(key=lambda s: [int(x) for x in s['n'].split('.')])
            sec['screens'].append({'n': num, 'title': sc['title'], 'key': key, 'states': states})
            total += len(states)
        sec['screens'].sort(key=lambda s: [int(x) for x in s['n'].split('.')])
        data.append(sec)
        for pal in PALS:                          # the sheet: COLS screens a row
            rows_n = max(1, (len(cells) + COLS - 1) // COLS)
            sw, sh = COLS * W, rows_n * H
            canvas = bytearray(sw * sh * 3)
            for ci, sid in enumerate(cells):
                w, h, px = rppm(os.path.join(OUT, 'ppm', f'{pal}_{sid}.ppm'))
                ox, oy = (ci % COLS) * W, (ci // COLS) * H
                for y in range(h):
                    t = ((oy + y) * sw + ox) * 3
                    canvas[t:t + w * 3] = px[y * w * 3:(y + 1) * w * 3]
            fn = f's{snum:02d}_{pal.lower().replace("-", "")}.png'
            write_png(os.path.join(SITE, fn), sw, sh, bytes(canvas))
            sheets.setdefault(str(snum), {})[pal] = [fn, rows_n]
    with open(NUMBERS, 'w') as f:
        f.write('# tools/screens/library.py: the screen library\'s numbers. S: a screen (section, key), T: a state (its\n'
                '# render id). A number is never reused; delete a line only when its screen is gone for good.\n')
        for k in sorted(nums, key=lambda k: [int(x) for x in nums[k].split('.')]):
            f.write(f'{k}\t{nums[k]}\n')
    page = open(os.path.join(os.path.dirname(__file__), 'page.html')).read()
    page = page.replace('/*DATA*/null', json.dumps({'sections': data, 'sheets': sheets, 'cols': COLS,
                                                     'total': total}, separators=(',', ':')))
    open(os.path.join(SITE, 'index.html'), 'w').write(page)
    print(f'screens: {sum(len(s["screens"]) for s in data)} screens, {total} states, {len(PALS)} palettes -> {SITE}')


if __name__ == '__main__':
    main()
