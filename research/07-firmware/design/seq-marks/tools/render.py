#!/usr/bin/env python3
"""Render the screen library of the tree as it is now into build/design/<NAME>/ppm (as tools/screens/library.py does,
without its page). Needs build/gen (./build.sh, or tools/build.py's generate()).

    python3 research/07-firmware/design/seq-marks/tools/render.py NAME
"""
import os, re, shutil, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '../../../../..'))


def main():
    name = sys.argv[1]
    out = os.path.join(ROOT, 'build', 'design', name)
    fv = re.search(r'#define FELUCCA_VERSION "([^"]*)"', open(os.path.join(ROOT, 'firmware/src/felucca.c')).read()).group(1)
    exe = os.path.join(ROOT, 'build', 'design', 'ui_render_' + name)
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    subprocess.check_call(['cc', '-O1', '-w', f'-DFELUCCA_VERSION="{fv}"', '-D__DATE__="Jan  1 2026"', '-Ibuild/gen',
                           '-Ifirmware/src', '-Itests', '-o', exe, 'tests/ui_render.c', '-lm'], cwd=ROOT)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, 'ppm'))
    subprocess.check_call([exe], cwd=ROOT, env=dict(os.environ, SCREENS_DIR=out), stdout=subprocess.DEVNULL)
    print(out, len(os.listdir(os.path.join(out, 'ppm'))), 'renders')


if __name__ == '__main__':
    main()
