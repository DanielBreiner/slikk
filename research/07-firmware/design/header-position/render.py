#!/usr/bin/env python3
"""Render the prototype's header states (needs prototype.patch applied: git apply research/.../prototype.patch).

    python3 research/07-firmware/design/header-position/render.py

Builds tests/ui_render.c and runs it with DESIGN_DIR=build/design: for each look hv 0..6 (0 today, 1 PIPS, 2 LOOP,
3 PIPS + COUNT, 4 PULSE, 5 GLOBAL + RULE, 6 WHOLE-HEADER FLASH, 7 = 3 with "3 OF 4", 8 pips + line, 9 line only, 10 line under the pips, 11 the line full width) every state of design_out() as
build/design/v<hv>/ppm/SKIFF_<state>.ppm. build/gen must hold the generated headers (tools/build.py's generate()).
"""
import os, subprocess, shutil
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..'))
OUT = os.path.join(ROOT, 'build', 'design')
shutil.rmtree(OUT, ignore_errors=True)
for v in range(12):
    os.makedirs(os.path.join(OUT, 'v%d' % v, 'ppm'))
exe = os.path.join(ROOT, 'build', 'ui_design')
subprocess.check_call(['cc', '-O1', '-w', '-DFELUCCA_VERSION="v2.7.2"', '-D__DATE__="Jan  1 2026"', '-Ibuild/gen',
                       '-Ifirmware/src', '-Itests', '-o', exe, 'tests/ui_render.c', '-lm'], cwd=ROOT)
subprocess.check_call([exe], cwd=ROOT, env=dict(os.environ, DESIGN_DIR=OUT), stdout=subprocess.DEVNULL)
print(OUT)
