#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""(Slikk 0.1) Slikk's mark as SVG, for the web pages: the same picture as the unit draws (ui_draw.c slikk_mark):
the wordmark SLIKK in blocks (20 across, 5 down) and the tracks' six colours as a slanted band under it. Prints

  mark      <svg class="mark">: the wordmark in currentColor (the page's text colour), 9 px blocks as the splash
  favicon   the tab icon: S over a short band, on the dark, as a data: URL for <link rel="icon">

  tools/gen_mark.py mark|favicon
"""
import sys
from urllib.parse import quote

WORD = [0x94a2e, 0x52a21, 0x31a2f, 0x52a28, 0x94ae7]                # ui_draw.c MARK_WORD: a row each, bit c column c
TRK = ["#ff5a36", "#22c3b4", "#ffbf00", "#9580ff", "#ff6fae", "#a3e635"]   # the tracks' colours (web/editor.html --t1..)


def runs(bits, cols):
    """the blocks of a row as runs (start, length)"""
    c = 0
    while c < cols:
        if bits >> c & 1:
            n = 1
            while c + n < cols and bits >> (c + n) & 1:
                n += 1
            yield c, n
            c += n
        else:
            c += 1


def band(x, y, w, bh, g):
    """six pieces leaning forward a px a row, as wide as w in all: polygons"""
    pw = (w - (bh - 1) - 5 * g) // 6
    x += (w - (bh - 1) - 5 * g - 6 * pw) // 2
    out = []
    for k, c in enumerate(TRK):
        x0 = x + k * (pw + g)
        out.append(f'<path fill="{c}" d="M{x0} {y + bh}h{pw}l{bh} -{bh}h-{pw}z"/>')
    return "".join(out)


def mark(u=9, gap=14, bh=10):
    w, h = 20 * u, 5 * u + gap + bh
    d = "".join(f"M{c * u} {r * u}h{n * u}v{u}h-{n * u}z" for r, b in enumerate(WORD) for c, n in runs(b, 20))
    return (f'<svg class="mark" viewBox="0 0 {w} {h}" role="img" aria-label="Slikk">'
            f'<path fill="currentColor" d="{d}"/>{band(0, 5 * u + gap, w, bh, max(u // 3, 1))}</svg>')


def favicon():
    u = 3                                                             # S: the wordmark's first 4 columns
    d = "".join(f"M{6 + c * u} {3 + r * u}h{n * u}v{u}h-{n * u}z" for r, b in enumerate(WORD) for c, n in runs(b & 0xF, 4))
    svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24"><rect width="24" height="24" rx="4" fill="#111"/>'
           f'<path fill="#f2f2ee" d="{d}"/>{band(3, 19, 18, 3, 0)}</svg>')
    return "data:image/svg+xml," + quote(svg, safe=" /=:,")


if __name__ == "__main__":
    print({"mark": mark, "favicon": favicon}[sys.argv[1] if len(sys.argv) > 1 else "mark"]())
