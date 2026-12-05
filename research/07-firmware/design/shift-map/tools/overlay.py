#!/usr/bin/env python3
"""D4's mockups: a SHIFT render that paints only a band (prototype D4) laid over the page's own render.

    python3 overlay.py PAGE_DIR SHIFT_DIR OUT_DIR PAGE_ID:SHIFT_ID [...]

Rows 0..72 (header, cards) and the band and footer come from the SHIFT render; the graph rows above the band (the
first row, from the top of the graph, that isn't background) come from the page's render. The result is a composite
of two real renders, not one: the firmware would have to keep the page drawn under the band (see README, D4).
"""
import os, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'screens'))
from library import rppm

Y_GRAPH, Y_FOOT = 73, 198


def main():
    pd, sd, od = sys.argv[1:4]
    os.makedirs(od, exist_ok=True)
    for pair in sys.argv[4:]:
        pid, sid = pair.split(':')
        w, h, p = rppm(os.path.join(pd, 'SKIFF_%s.ppm' % pid))
        _, _, s = rppm(os.path.join(sd, 'SKIFF_%s.ppm' % sid))
        bg = s[Y_GRAPH * w * 3:Y_GRAPH * w * 3 + 3]
        top = Y_FOOT
        for y in range(Y_GRAPH, Y_FOOT):
            row = s[y * w * 3:(y + 1) * w * 3]
            if row != bg * w:
                top = y
                break
        out = s[:Y_GRAPH * w * 3] + p[Y_GRAPH * w * 3:top * w * 3] + s[top * w * 3:]
        with open(os.path.join(od, 'SKIFF_%s.ppm' % sid), 'wb') as f:
            f.write(b'P6\n%d %d\n255\n' % (w, h) + out)


if __name__ == '__main__':
    main()
