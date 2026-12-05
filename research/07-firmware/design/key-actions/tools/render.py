#!/usr/bin/env python3
"""Render every screen with the prototype's concept KA=n (firmware/src/ui_keys.c, from patches/key-actions.patch).

    python3 render.py N [N ...]       # writes build/ka/k<N>[_<flag>]/ppm/SKIFF_<id>.ppm for each N (0 = today's screens)

The same renderer and flags as tools/screens/library.py, plus -DKA=N (and any -D.. given after --).
"""
import os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', '..'))


def render(n, extra=()):
    fv = re.search(r'#define FELUCCA_VERSION "([^"]*)"', open(os.path.join(ROOT, 'firmware/src/felucca.c')).read()).group(1)
    tag = ''.join('_' + e.lstrip('-D').split('=')[0].lower() for e in extra)   # (k2_ka_glo_move)
    out = os.path.join(ROOT, 'build', 'ka', 'k%s%s' % (n, tag))
    exe = os.path.join(ROOT, 'build', 'ka', 'ui_render_%s%s' % (n, tag))
    os.makedirs(os.path.join(out, 'ppm'), exist_ok=True)
    for f in os.listdir(os.path.join(out, 'ppm')):
        os.remove(os.path.join(out, 'ppm', f))
    subprocess.check_call(['cc', '-O1', '-w', f'-DFELUCCA_VERSION="{fv}"', '-D__DATE__="Jan  1 2026"', '-DKA=%s' % n,
                           *extra, '-Ibuild/gen', '-Ifirmware/src', '-Itests', '-o', exe, 'tests/ui_render.c', '-lm'],
                          cwd=ROOT)
    subprocess.check_call([exe], cwd=ROOT, env=dict(os.environ, SCREENS_DIR=out), stdout=subprocess.DEVNULL)
    print(out)


if __name__ == '__main__':
    a = sys.argv[1:]
    extra = a[a.index('--') + 1:] if '--' in a else []
    for n in (a[:a.index('--')] if '--' in a else a):
        render(n, extra)
