#!/usr/bin/env python3
"""Render prototype shots of engine pages with set knob values (needs proto-harness.patch applied to
tests/ui_render.c, and build/gen as tools/screens/library.py needs it).

    python3 proto.py SHOTS.txt OUT_DIR [SHEET.png COLS]

SHOTS.txt, one render a line (# comments):
    ID ENGINE_INDEX PAGE_TITLE HOT_COL [E0=v ... E7=v | P<n>=v | stop | note=n]
    phase_dcw_low  2  EDIT_1  2  E2=10        (PAGE_TITLE: _ for a space; HOT_COL -1: no knob just turned)
Engine indices (firmware/src/engines.c): ANALOG 0, PHASE 2, LOFI 3, SAMPLE 4, VOICE 5, TRIO 6, WHEEL 7, GRAIN 8,
PHYS 9, DRUM 10, NOISE 11, FM6 12, SLICE 13, DRUM-X 14.
Writes OUT_DIR/SKIFF_<ID>.ppm, and with SHEET.png a grid of them all (2x) in file order.
"""
import os, re, shutil, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(__file__))
from grid import grid, ROOT


def build():
    fv = re.search(r'#define FELUCCA_VERSION "([^"]*)"', open(os.path.join(ROOT, 'firmware/src/felucca.c')).read()).group(1)
    exe = os.path.join(ROOT, 'build', 'ui_render_proto')
    subprocess.check_call(['cc', '-O1', '-w', f'-DFELUCCA_VERSION="{fv}"', '-D__DATE__="Jan  1 2026"', '-Ibuild/gen',
                           '-Ifirmware/src', '-Itests', '-o', exe, 'tests/ui_render.c', '-lm'], cwd=ROOT)
    return exe


def main():
    shots, out = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
    exe = build()
    tmp = tempfile.mkdtemp()
    os.makedirs(os.path.join(tmp, 'ppm'))
    subprocess.check_call([exe], cwd=ROOT, env=dict(os.environ, PROTO_SHOTS=shots, PROTO_DIR=tmp),
                          stdout=subprocess.DEVNULL)
    os.makedirs(out, exist_ok=True)
    ids = [l.split()[0] for l in open(shots) if l.strip() and not l.startswith('#')]
    for i in ids:
        shutil.copy(os.path.join(tmp, 'ppm', 'SKIFF_%s.ppm' % i), os.path.join(out, 'SKIFF_%s.ppm' % i))
    shutil.rmtree(tmp)
    if len(sys.argv) > 4:
        grid(sys.argv[3], int(sys.argv[4]), 2, [os.path.join(out, 'SKIFF_%s.ppm' % i) for i in ids])
    print('%d shots -> %s' % (len(ids), out))


if __name__ == '__main__':
    main()
