/* SPDX-License-Identifier: GPL-3.0-only */
/* (fork, model C stage 2: research/07-firmware/README.md) SEQ > SONG's bar ranges, on the timeline (ui_graph.c
 * graph_song_tl). Included at the end of bank.c.
 *
 * A cursor on a bar (PRESETS), a range of bars across every track (SHIFT + PRESETS), and three edits of the song's
 * shape, made on the lists (ui.c lists) as if they were a timeline:
 *   SHIFT + OCT-   copy the range (none: the cursor's bar)
 *   SHIFT + OCT+   paste it at the cursor's bar: what was there and after it moves on
 *   SHIFT + EDIT   cut the range out: what comes after it moves back (and it is what SHIFT + OCT+ pastes next)
 *   SHIFT + PLAY   the song from the cursor's bar
 * SAVE held undoes an edit (the lists' undo copy, UNDO_LISTS). Edits want the transport stopped.
 *
 * How: one track at a time, its entries become pieces in time (tl_load): a pattern piece (its pass, its REPS: a
 * chain is pieces on CH, its last one's REPS repeating them all) or a gap (a REST, an empty entry inside the list:
 * its length). The range's ends are cut into them (tl_cut: between passes, between a chain's parts, anywhere in a
 * gap; inside a pattern's pass: refused, but (half bars) a range's start for a cut or its end for a copy, on a step:
 * the pass up to there an END, lists.end), the pieces moved, and written back as entries
 * (tl_store): a gap as RESTs, the track's (as long as what is before them, bank.c ent_len48) when it is a whole number
 * of that, else of their own length (core.h rest_ld: sixteenths); more than 16 entries: refused. Any refusal leaves
 * every list as it was.
 * A track whose list is shorter than the song loops it (SONG ON); an edit past its end leaves it alone unless the
 * clipboard holds something of its own to paste there (then RESTs up to the cursor).
 * An entry's sound: a piece keeps its entry's; the first piece after a cut gets the sound in force there (the last
 * one before it) when it has none, so what follows sounds as before. (Not kept: going back to the track's own sound
 * after a pasted piece with one.) The scenes keep their entry letters, which an edit may move. */

#define TLP_N 40u                                   /* the pieces of the track at work */
#define TLC_N 64u                                   /* the clipboard's pieces, every track */
#define TL_BAR 192u                                 /* a bar in 48ths of a quarter */
typedef struct {
    uint32_t gap;                                   /* a gap: its length (48ths); a pattern: 0 */
    uint8_t pat;                                    /* the lists' byte: a pattern's id + 1, PAT_REST a chain's rest
                                                     * part (its length in gap); 0 a gap */
    uint8_t s0, s1;                                 /* its entry's sound (lists.snd) */
    uint8_t ch;                                     /* on CHAIN into the next */
    uint8_t reps;                                   /* a chain's last part: the chain's; 1..255 */
    uint8_t src;                                    /* the entry its block began as + 1 (0 pasted): a cut's two ends
                                                     * of one entry joined again (tl_seam); a gap's TL_FRAG: below */
    uint16_t end;                                   /* ((fork) LENGTH) a block's last piece: its END, the steps into
                                                     * its last round (lists.end) */
    uint16_t d;                                     /* .. a chain's rest part: the 48ths of its steps (bank.c ent_shape) */
} tlp_t;
#define TL_FRAG 255u                                /* (half bars) what is left of a pass cut part-way (tl_cut's head):
                                                     * the edit takes it out, else it is refused (tl_store) */
static struct {
    uint16_t bar;                                   /* the cursor's bar, from 0 */
    uint16_t anchor;                                /* the range's other end + 1; 0: none */
    uint16_t cbars;                                 /* the clipboard's length in bars, 0 nothing copied */
    uint8_t cn[NTRK];                               /* its pieces per track; 255: the track had no list */
    tlp_t clip[TLC_N];
} tlr;
static tlp_t tlw[TLP_N];
static uint32_t tlw_n;
static uint8_t tl_was[sizeof lists];                /* the lists before an edit (refused: back; done: the undo copy) */
static void tl_seek(uint32_t at);
static tl_clip_t tl_cb[NENT];                       /* (a track's clips: ui_graph.c tl_clips) */

static uint32_t tlp_len(const tlp_t *p)             /* a piece's pass (a gap: all of it) */
{
    return p->pat && p->pat != PAT_REST ? pool_len(p->pat - 1u) * DIV_48[pool_div(p->pat - 1u)] : p->gap;
}
static uint32_t tlp_d(const tlp_t *p)              /* .. its steps' 48ths (a pattern or a chain's rest part) */
{
    return p->pat && p->pat != PAT_REST ? DIV_48[pool_div(p->pat - 1u)] : p->d ? p->d : 12u;
}
static uint32_t tlp_st(const tlp_t *p) { return tlp_len(p) / tlp_d(p); }   /* .. its steps a pass */
static uint32_t tl_bend(uint32_t i)                 /* the last piece of the block piece i starts */
{
    while (i + 1u < tlw_n && tlw[i].ch)
        i++;
    return i;
}
static uint32_t tl_bpass(uint32_t i, uint32_t z)    /* .. a block's pass */
{
    uint32_t L = 0;
    for (; i <= z; i++)
        L += tlp_len(&tlw[i]);
    return L;
}
/* ((fork, LENGTH) what the END of block i..z takes off its last round, in 48ths: the parts' steps past it */
static uint32_t tl_bsh(uint32_t i, uint32_t z)
{
    uint32_t v = tlw[z].end, j, n, sh = 0;
    if (!v)
        return 0;
    for (j = i; j <= z; j++) {
        n = tlp_st(&tlw[j]);
        sh += (v >= n ? 0u : n - v) * tlp_d(&tlw[j]);
        v = v >= n ? v - n : 0u;
    }
    return v ? 0u : sh;                             /* (v past the round: none) */
}
static uint32_t tl_steps(uint32_t i, uint32_t z)    /* .. the steps of its parts i..z, one round */
{
    uint32_t n = 0;
    for (; i <= z; i++)
        n += tlp_st(&tlw[i]);
    return n;
}
static uint32_t tl_total(void)
{
    uint32_t i, z, t = 0;
    for (i = 0; i < tlw_n; i = z + 1u) {
        z = tl_bend(i);
        t += tl_bpass(i, z) * tlw[z].reps - tl_bsh(i, z);
    }
    return t;
}
/* track k's entries -> tlw; 0 done, 1 too many pieces */
static int tl_load(uint32_t k)
{
    uint32_t e, b0, b1, j, d;
    k %= NTRK;
    tlw_n = 0;
    for (e = 0; e < NENT; e = b1 + 1u) {
        (void)ent_block(k, e, &b0, &b1);
        for (j = b0; j <= b1; j++) {
            uint32_t len = ent_len48(k, j);
            tlp_t *p;
            if (!len)                               /* (before or after the list) */
                continue;
            if (tlw_n >= TLP_N)
                return 1;
            p = &tlw[tlw_n++];
            p->src = (uint8_t)(b0 + 1u);
            p->end = (uint16_t)(j == b1 ? ent_end(k, j) : 0u);   /* ((fork) the block's END, on its last part) */
            (void)ent_shape(k, j, &d);
            p->d = (uint16_t)d;
            p->s0 = lists.snd[k][j][0];
            p->s1 = lists.snd[k][j][1];
            if (bank_used(k, j) || b1 > b0) {      /* (a chain's part: a pattern or a rest) */
                p->pat = bank_used(k, j) ? lists.ent[k][j][0] : (uint8_t)PAT_REST;
                p->gap = bank_used(k, j) ? 0 : len;
                p->ch = (uint8_t)(j < b1);
                p->reps = (uint8_t)(j < b1 ? 1u : ent_reps(k, j));
            } else {
                p->pat = 0;
                p->gap = len * ent_reps(k, j);
                p->ch = 0;
                p->reps = 1;
            }
        }
    }
    return 0;
}
/* the pieces [i, i + nold) replaced by nw[0..nnew); 1: no room */
static int tl_splice(uint32_t i, uint32_t nold, const tlp_t *nw, uint32_t nnew)
{
    uint32_t j;
    if (tlw_n - nold + nnew > TLP_N)
        return 1;
    if (nnew != nold)
        for (j = 0; j < tlw_n - i - nold; j++) {
            uint32_t from = nnew > nold ? tlw_n - 1u - j : i + nold + j, to = from + nnew - nold;
            tlw[to] = tlw[from];
        }
    for (j = 0; j < nnew; j++)
        tlw[i + j] = nw[j];
    tlw_n = tlw_n - nold + nnew;
    return 0;
}
/* the sound in force at piece i (the last one before it with one): its two bytes in s */
static void tl_snd_before(uint32_t i, uint8_t *s)
{
    s[0] = s[1] = 0;
    while (i-- > 0)
        if (tlw[i].s0) {
            s[0] = tlw[i].s0;
            s[1] = tlw[i].s1;
            return;
        }
}
/* a piece boundary at t (48ths from the list's start): *at the piece that starts there (tlw_n: the end). ((fork) LENGTH)
 * head: inside a pass too, on one of its steps: the block up to there (its passes before with it, its END there), what
 * is left of that part's pass a gap TL_FRAG (at *at), the edit's to take out, then the round's parts after it. 0 done,
 * 1 no room, 3 inside a pass (head: not on a step), 4 past the list's end */
static int tl_cut(uint32_t t, uint32_t *at, int head)
{
    static tlp_t nw[3u * NENT + 2u];                /* (a block's parts three times at most, a fragment) */
    uint32_t i, z, pos = 0, n, j, L, span, o, pass, off, c, cut, R, last, E, ks, p, sp;
    for (i = 0; i < tlw_n; i = z + 1u, pos += span) {
        z = tl_bend(i);
        L = tl_bpass(i, z);
        R = tlw[z].reps;
        span = L * R - tl_bsh(i, z);
        E = tl_bsh(i, z) ? tlw[z].end : 0u;         /* (the last round's steps, END's; 0 all of it) */
        if (t == pos) {
            *at = i;
            return 0;
        }
        if (t >= pos + span)
            continue;
        o = t - pos;
        if (!tlw[i].pat) {                          /* a gap: in two */
            nw[0] = nw[1] = tlw[i];
            nw[0].gap = o;
            nw[1].gap = span - o;
            *at = i + 1u;
            return tl_splice(i, 1, nw, 2);
        }
        pass = o / L;
        off = o % L;
        last = pass + 1u == R;
        for (c = 0, cut = i; cut <= z && c < off; cut++)
            c += tlp_len(&tlw[cut]);
        n = 0;
        if (!off) {                                 /* (a round's start: the rounds before, those from it) */
            for (j = i; j <= z; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].reps = (uint8_t)pass;
            nw[n - 1u].end = 0;
            *at = i + n;
            for (j = i; j <= z; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].reps = (uint8_t)(R - pass);
            return tl_splice(i, z - i + 1u, nw, n);
        }
        p = c == off ? cut : cut - 1u;              /* (the part it is in; on its start: c == off) */
        sp = tl_steps(i, p) - tlp_st(&tlw[p]);      /* (the round's steps before part p) */
        if (c != off) {
            uint32_t into = off - (c - tlp_len(&tlw[p])), d = tlp_d(&tlw[p]);
            if (!head || into % d)
                return 3;
            ks = sp + into / d;                     /* (the steps into the round to t) */
        } else
            ks = sp;
        if (pass) {                                 /* the head: the rounds before with this one to t, one block */
            for (j = i; j <= z; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].reps = (uint8_t)(pass + 1u);
        } else {                                    /* .. its parts to t (the rest of the round not played) */
            for (j = i; j < cut; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].ch = 0;
            nw[n - 1u].reps = 1;
        }
        nw[n - 1u].end = (uint16_t)(pass || ks < tl_steps(i, cut - 1u) ? ks : 0u);
        *at = i + n;
        if (c != off) {                             /* what is left of part p's pass (to END's, in the last round) */
            uint32_t pl = tlp_st(&tlw[p]);
            if (last && E && E - sp < pl)
                pl = E - sp;
            nw[n++] = (tlp_t){(pl - (ks - sp)) * tlp_d(&tlw[p]), 0, 0, 0, 0, 1, TL_FRAG, 0, 0};
            cut = p + 1u;
        }
        if (cut <= z && !(last && E && E <= tl_steps(i, cut - 1u))) {   /* the round's parts after it (that play) */
            for (j = cut; j <= z; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].reps = 1;
            nw[n - 1u].end = (uint16_t)(last && E ? E - tl_steps(i, cut - 1u) : 0u);
        }
        if (!last) {                                /* the rounds after it, the END with them */
            for (j = i; j <= z; j++)
                nw[n++] = tlw[j];
            nw[n - 1u].reps = (uint8_t)(R - pass - 1u);
        }
        return tl_splice(i, z - i + 1u, nw, n);
    }
    if (t == pos) {
        *at = tlw_n;
        return 0;
    }
    return 4;
}
/* blocks i (to z) and j (to y) the same parts, j's sounds none or i's: one block's passes */
static int tl_same(uint32_t i, uint32_t z, uint32_t j, uint32_t y)
{
    uint32_t a;
    if (z - i != y - j)
        return 0;
    for (a = 0; a <= z - i; a++) {
        const tlp_t *p = &tlw[i + a], *q = &tlw[j + a];
        if (p->pat != q->pat || p->gap != q->gap || (q->s0 && (q->s0 != p->s0 || q->s1 != p->s1)))
            return 0;
    }
    return 1;
}
/* (more than 16 entries) the same block twice in a row as one, its REPS the two's; two gaps in a row as one */
static void tl_compact(void)
{
    uint32_t i = 0, z, j, y;
    while (i < tlw_n) {
        z = tl_bend(i);
        if ((j = z + 1u) >= tlw_n)
            break;
        y = tl_bend(j);
        if (!tlw[i].pat && !tlw[j].pat && !tlw[j].s0 && tlw[i].src != TL_FRAG && tlw[j].src != TL_FRAG) {
            tlw[i].gap += tlw[j].gap;
            (void)tl_splice(j, 1, tlw, 0);
        } else if (tlw[i].pat && !tl_bsh(i, z) && tl_same(i, z, j, y) && tlw[z].reps + tlw[y].reps <= 255u) {
            tlw[y].reps = (uint8_t)(tlw[z].reps + tlw[y].reps);
            (void)tl_splice(i, z - i + 1u, tlw, 0);
        } else
            i = j;
    }
}
/* two gaps either side of piece i (a seam a cut closed) as one; the blocks either side as one when they were one entry: 03 x8 with bars cut out
 * of it one 03 again (not two entries that were apart: the song's parts stay as they were made) */
static void tl_seam(uint32_t i)
{
    uint32_t a, z;
    if (i && i < tlw_n && !tlw[i].pat && !tlw[i - 1u].pat && (!tlw[i].s0 || tlw[i].s0 == tlw[i - 1u].s0) &&
        tlw[i].src != TL_FRAG && tlw[i - 1u].src != TL_FRAG) {
        tlw[i - 1u].gap += tlw[i].gap;              /* (silence either side: one) */
        (void)tl_splice(i, 1, tlw, 0);
        return;
    }
    if (!i || i >= tlw_n || !tlw[i].pat || !tlw[i - 1u].pat || !tlw[i].src || tlw[i].src != tlw[i - 1u].src)
        return;
    for (a = i - 1u; a && tlw[a - 1u].ch; a--)
        ;
    z = tl_bend(i);
    if (!tl_bsh(a, i - 1u) && tl_same(a, i - 1u, i, z) && tlw[i - 1u].reps + tlw[z].reps <= 255u) {   /* ((fork) an
                                                     * END before: not one) */
        tlw[z].reps = (uint8_t)(tlw[i - 1u].reps + tlw[z].reps);
        (void)tl_splice(a, i - a, tlw, 0);
    }
}
static int tl_store1(uint32_t k, int own);
/* tlw -> track k's entries; 0 done, 5 more than NENT entries, 6 a gap no whole number of RESTs. Too many: the
 * same block twice in a row merged (tl_compact), then again */
static int tl_store(uint32_t k)
{
    uint32_t i;
    int rc;
    for (i = 0; i < tlw_n; i++)                     /* ((fork) a pass cut part-way left in: what follows would start
                                                     * inside a pattern) */
        if (!tlw[i].pat && tlw[i].src == TL_FRAG)
            return 3;
    rc = tl_store1(k, 0);
    if (rc == 5) {
        tl_compact();
        rc = tl_store1(k, 0);
    }
    return rc;
}
/* a gap of g 48ths as RESTs at entry *n on: the track's (PAT_REST x r) when a whole number of the length before it
 * (*unit), else (or own) of its own length (ui.c rest_ld: sixteenths), in as few entries as there are; *unit the
 * length after them. 0 done, 5 more than NENT entries, 6 no RESTs fit (not a whole number of sixteenths) */
static int tl_rest_put(uint8_t (*ent)[2], uint8_t (*snd)[2], uint32_t *n, uint32_t g, uint32_t *unit,
                       const tlp_t *p, int own)
{
    uint32_t r, q, m, N, first = *n;
    if (!own && *unit && !(g % *unit)) {
        for (r = g / *unit; r; r -= q) {
            q = r > 16u ? 16u : r;
            if (*n >= NENT)
                return 5;
            ent[*n][0] = (uint8_t)PAT_REST;
            ent[*n][1] = (uint8_t)(q - 1u);
            (*n)++;
        }
    } else {
        if (g % 12u)
            return 6;
        for (N = g / 12u; N; N -= m * q) {
            for (m = REST_N_MAX; m && !(rest_ld(m, 0, 0) && !(N % m) && N / m <= 16u); m--)
                ;                                   /* (one entry: the longest that goes into it 16 times at most) */
            if (m)
                q = N / m;
            else {                                  /* (else the longest there is, up to 16 times, and on) */
                for (m = N < REST_N_MAX ? N : REST_N_MAX; !rest_ld(m, 0, 0); m--)
                    ;
                q = N / m > 16u ? 16u : N / m;
            }
            if (*n >= NENT)
                return 5;
            ent[*n][0] = (uint8_t)(PAT_REST + m);
            ent[*n][1] = (uint8_t)(q - 1u);
            (*n)++;
            *unit = m * 12u;
        }
    }
    if (*n > first) {                               /* (its sound on the first) */
        snd[first][0] = p->s0;
        snd[first][1] = p->s1;
    }
    return 0;
}
/* tlw -> track k's entries (own: the first a REST of its own length, as a REST first takes the length the list ends
 * on: one of its own there) */
static int tl_store1(uint32_t k, int own)
{
    uint8_t ent[NENT][2], snd[NENT][2];
    uint16_t end[NENT];
    uint32_t n = 0, i, z, j, unit = 0, r, q, l, u;
    int rc;
    k %= NTRK;
    memset(ent, 0, sizeof ent);
    memset(snd, 0, sizeof snd);
    memset(end, 0, sizeof end);
    for (i = tlw_n; i-- > 0;)                       /* (a REST first in the list: the last pattern's length) */
        if (tlw[i].pat && tlw[i].pat != PAT_REST) {
            unit = tlp_len(&tlw[i]);
            break;
        }
    for (i = 0; unit && i < tlw_n; i = z + 1u) {
        z = tl_bend(i);
        if (!tlw[i].pat) {
            if ((rc = tl_rest_put(ent, snd, &n, tlw[i].gap, &unit, &tlw[i], own && !n)) != 0)
                return rc;
            continue;
        }
        u = unit;
        for (r = tlw[z].reps; r; r -= q) {          /* (more than 16x: the block again) */
            q = r > 16u ? 16u : r;
            for (j = i; j <= z; j++, n++) {
                if (n >= NENT)
                    return 5;
                ent[n][0] = tlw[j].pat;
                if (tlw[j].pat == PAT_REST && (own && !n ? 1 : tlw[j].gap != u)) {   /* (a chain's rest part) */
                    l = tlw[j].gap / 12u;
                    if (tlw[j].gap % 12u || !rest_ld(l, 0, 0))
                        return 6;
                    ent[n][0] = (uint8_t)(PAT_REST + l);
                }
                if (ent[n][0] != PAT_REST)
                    u = tlp_len(&tlw[j]);
                ent[n][1] = (uint8_t)(j < z ? REPS_CHAIN : q - 1u);
                end[n] = (uint16_t)(j == z && q == r ? tlw[z].end : 0u);   /* ((fork) on its last entry) */
                snd[n][0] = tlw[j].s0;
                snd[n][1] = tlw[j].s1;
            }
        }
        unit = u;                                   /* (a REST after it: the length it ends on) */
    }
    if (!own && n && ent[0][0] == PAT_REST && ent[n - 1u][0] > PAT_REST)
        return tl_store1(k, 1);                     /* (a REST first, the list ending on one of its own length) */
    fm1_irq_off();
    memcpy(lists.ent[k], ent, sizeof ent);
    memcpy(lists.snd[k], snd, sizeof snd);
    memcpy(lists.end[k], end, sizeof end);
    fm1_irq_on();
    return 0;
}

/* the range [a, b) cut out of the list (ends at its end, T): *ia, *ib its first piece and the one after; a
 * refusal's place in *at */
static int tl_cut2(uint32_t a, uint32_t b, uint32_t T, uint32_t *ia, uint32_t *ib, uint32_t *at, int ha, int hb)
{
    int rc;
    *at = a;
    if ((rc = tl_cut(a, ia, ha)) != 0)
        return rc;
    *at = b - 1u;                                   /* (refused: the range's last bar said) */
    return tl_cut(b < T ? b : T, ib, hb);           /* (ha: what is left of a's pass, before b) */
}

/* ---- the range, the cursor ---- */
static uint32_t tl_song_bars(void)                  /* the longest list, in bars (part of one: one) */
{
    uint32_t k, t, m = 0;
    for (k = 0; k < NTRK; k++)
        if (!tl_load(k) && (t = tl_total()) > m)
            m = t;
    return (m + TL_BAR - 1u) / TL_BAR;
}
static void tl_range(uint32_t *lo, uint32_t *hi)   /* the range's bars, first and last (none: the cursor's) */
{
    uint32_t a = tlr.anchor ? tlr.anchor - 1u : tlr.bar;
    *lo = a < tlr.bar ? a : tlr.bar;
    *hi = a < tlr.bar ? tlr.bar : a;
}
/* for the drawing (ui_graph.c): the cursor's bar, the range's (lo > hi: none) */
static void tl_cursor(uint32_t *bar, uint32_t *lo, uint32_t *hi)
{
    *bar = tlr.bar;
    if (tlr.anchor)
        tl_range(lo, hi);
    else
        *lo = 1u, *hi = 0u;
}
/* the selected track's entry at the cursor's bar -> sg.entry (KNOB 1's), so the cards say what is there */
static void tl_entry_follow(void)
{
    tl_clip_t *c = tl_cb;
    uint32_t k = song.sel % NTRK, n, i, end, at = (uint32_t)tlr.bar * TL_BAR, e, o;
    n = tl_clips(k, c, &end);
    for (i = 0; i < n; i++)
        if (at >= c[i].at && at < TL_CEND(&c[i])) {
            o = (at - c[i].at) % c[i].len;
            for (e = c[i].e0; e < c[i].e1 && o >= ent_len48(k, e); e++)
                o -= ent_len48(k, e);
            sg.entry = (uint8_t)e;
            return;
        }
}
static void tlr_presets(int32_t s)                   /* PRESETS on SONG: the cursor a bar a detent, the range gone */
{
    if (tli.on) {                                   /* ((fork, INSERT) open: the gap, as KNOB 1 */
        tli_knob(0u, s, 0);
        return;
    }
    tlr.bar = (uint16_t)clamp((int32_t)tlr.bar + s, 0, (int32_t)tl_song_bars());
    tlr.anchor = 0;
    tl_entry_follow();
}
static int tlr_shift(int32_t s)                      /* SHIFT + PRESETS: the range from where the cursor was; 1 */
{
    if (tli.on)
        return 1;
    if (!tlr.anchor)
        tlr.anchor = (uint16_t)(tlr.bar + 1u);
    tlr.bar = (uint16_t)clamp((int32_t)tlr.bar + s, 0, (int32_t)tl_song_bars());
    tl_entry_follow();
    return 1;
}
static void tl_entry_moved(void)                    /* KNOB 1 on SONG: the cursor to the entry's first bar */
{
    tl_clip_t *c = tl_cb;
    uint32_t k = song.sel % NTRK, n, i, end, e = sg.entry % NENT;
    n = tl_clips(k, c, &end);
    for (i = 0; i < n; i++)
        if (e >= c[i].e0 && e <= c[i].e1) {
            tlr.bar = (uint16_t)((c[i].at + ent_at48(k, e) - ent_at48(k, c[i].e0)) / TL_BAR);
            tlr.anchor = 0;
            return;
        }
}

/* ---- the edits ---- */
static void tl_bars_say(const char *what, uint32_t lo, uint32_t hi)
{
    char b[24], n[6];
    uint32_t l;
    str_cpy(b, what, sizeof b);
    l = str_len(b);
    fmt_int(n, (int32_t)lo + 1);
    str_cpy(b + l, lo == hi ? " BAR " : " BARS ", sizeof b - l);
    l = str_len(b);
    str_cpy(b + l, n, sizeof b - l);
    if (lo != hi) {
        l = str_len(b);
        b[l] = '-';
        fmt_int(b + l + 1u, (int32_t)hi + 1);
    }
    ui_message(b);
}
/* a refusal: what and where ("T3: NO CUT AT BAR 18") */
/* ((fork) the pass of a pattern that t (48ths) falls inside on track k, from the lists: its start and end in *a, *b.
 * 0: none (t on an edge, in a gap, past the list). Clobbers tlw (a refusal's: the edit is over) */
static int tl_pass_at(uint32_t k, uint32_t t, uint32_t *a, uint32_t *b)
{
    uint32_t i, z, pos = 0, L, span, o, j, c;
    if (tl_load(k))
        return 0;
    for (i = 0; i < tlw_n; i = z + 1u, pos += span) {
        z = tl_bend(i);
        L = tl_bpass(i, z);
        span = L * tlw[z].reps - tl_bsh(i, z);
        if (t < pos || t >= pos + span)
            continue;
        if (!tlw[i].pat)
            return 0;
        o = (t - pos) % L;                          /* (into the round) */
        for (c = 0, j = i; j <= z; c += tlp_len(&tlw[j]), j++)
            if (o < c + tlp_len(&tlw[j])) {
                *a = t - (o - c);
                *b = *a + tlp_len(&tlw[j]);
                return o != c;
            }
        return 0;
    }
    return 0;
}
/* ((fork) a refusal: why, and what to do instead, together (ui.c ui_no)) */
static void tl_refuse(uint32_t k, int rc, uint32_t t)
{
    char b[32], w[32], n[6];
    uint32_t a, z;
    b[0] = 'T';
    b[1] = (char)('1' + k % NTRK);
    b[2] = 0;
    fmt_int(n, (int32_t)(t / TL_BAR) + 1);
    if (rc == 3) {                                  /* "T3: BAR 13 MID-PATTERN", "USE BAR 12 OR 16" */
        str_cpy(b + 2, ": BAR ", sizeof b - 2u);
        str_cpy(b + str_len(b), n, sizeof b - str_len(b));
        str_cpy(b + str_len(b), " MID-PATTERN", sizeof b - str_len(b));
        w[0] = 0;
        if (tl_pass_at(k, t, &a, &z)) {             /* (the pattern's edges, the bars they fall in) */
            str_cpy(w, "USE BAR ", sizeof w);
            fmt_int(w + str_len(w), (int32_t)(a / TL_BAR) + 1);
            if ((z + TL_BAR - 1u) / TL_BAR != a / TL_BAR) {
                str_cpy(w + str_len(w), " OR ", sizeof w - str_len(w));
                fmt_int(w + str_len(w), (int32_t)((z + TL_BAR - 1u) / TL_BAR) + 1);
            }
        }
        ui_no(b, w);
    } else if (rc == 5) {
        str_cpy(b + 2, ": 16 ENTRIES FULL", sizeof b - 2u);
        ui_no(b, "REC + EDIT: DELETE ONE");
    } else if (rc == 6) {
        str_cpy(b + 2, ": NO REST FITS", sizeof b - 2u);
        ui_no(b, "ONLY ON A 16TH STEP");
    } else {
        str_cpy(b + 2, ": TOO MANY PARTS", sizeof b - 2u);
        ui_no(b, "");
    }
}
/* before an edit: stopped, every track's steps kept as their patterns (the lists name them all), the lists copied */
static int tl_begin(void)
{
    if (transport_busy()) {
        ui_no("STOP TO EDIT", "");
        return 1;
    }
    if (keep_all() == 2) {
        ui_no("PATTERNS FULL", WAY_PATTERNS);
        return 1;
    }
    memcpy(tl_was, &lists, sizeof lists);
    return 0;
}
/* after: refused, the lists back; done, the undo copy (the lists before) and each track on its entry at the cursor */
static void tl_end(int ok, const char *label)
{
    uint32_t i;
    if (!ok) {
        fm1_irq_off();
        memcpy(&lists, tl_was, sizeof lists);
        fm1_irq_on();
        return;
    }
    for (i = 0; i < sizeof lists; i++) {            /* (lists_undo copies the lists: the old ones, for a moment) */
        uint8_t x = ((uint8_t *)&lists)[i];
        ((uint8_t *)&lists)[i] = tl_was[i];
        tl_was[i] = x;
    }
    lists_undo(label);
    memcpy(&lists, tl_was, sizeof lists);
    tl_seek((uint32_t)tlr.bar * TL_BAR);            /* (each track on its entry at the cursor) */
    bk.gen++;
    tl_entry_follow();
}
/* 0 copied; ((fork) half bars) the range ending inside a pattern's pass, on a step: to there, an END. cut (CUT's):
 * starting inside one, 2: not copied, the cut goes on */
static int tl_copy(int cut)
{
    uint32_t lo, hi, a, b, k, ia, ib, T, n = 0, j, w, none = 0;
    int rc;
    if (tli.on)                                     /* ((fork, INSERT) open: OCT+ or HOME first) */
        return 1;
    tl_range(&lo, &hi);
    a = lo * TL_BAR;
    b = (hi + 1u) * TL_BAR;
    for (k = 0; k < NTRK; k++) {
        if ((rc = tl_load(k)) != 0) {
            tl_refuse(k, rc, a);
            tlr.cbars = 0;
            return 1;
        }
        if (!(T = tl_total())) {
            tlr.cn[k] = 255u;
            continue;
        }
        tlr.cn[k] = 0;
        if (a >= T) {                               /* (past its list: silence the range's length) */
            ia = ib = tlw_n;
        } else {
            if ((rc = tl_cut2(a, b, T, &ia, &ib, &w, 0, 1)) != 0) {
                if (cut && rc == 3 && w == a) {     /* (it would start part-way into a pattern: no START yet) */
                    none = 1;
                    continue;
                }
                tl_refuse(k, rc, w);
                tlr.cbars = 0;
                return 1;
            }
        }
        for (j = ia; j < ib; j++) {
            if (n >= TLC_N) {
                ui_no("TOO MUCH TO COPY", "A SHORTER RANGE");
                tlr.cbars = 0;
                return 1;
            }
            tlr.clip[n] = tlw[j];
            tlr.clip[n].src = 0;
            if (j == ia && !tlw[j].s0)              /* (the sound in force where it starts) */
                tl_snd_before(ia, &tlr.clip[n].s0);
            n++;
            tlr.cn[k]++;
        }
        if (b > T && n < TLC_N) {                   /* (the list ends inside it: the rest of it silence) */
            tlr.clip[n] = (tlp_t){b - (a > T ? a : T), 0, 0, 0, 0, 1};
            n++;
            tlr.cn[k]++;
        }
    }
    if (none) {
        tlr.cbars = 0;
        return 2;
    }
    tlr.cbars = (uint16_t)(hi - lo + 1u);
    tl_bars_say("COPIED", lo, hi);
    return 0;
}
/* the clipboard at the cursor's bar, what was there moved on */
static void tl_paste(void)
{
    uint32_t t = (uint32_t)tlr.bar * TL_BAR, C = (uint32_t)tlr.cbars * TL_BAR, k, i, T, at, first = 0, cn;
    uint8_t s[2];
    int rc = 0;
    if (tli.on)
        return;
    if (!tlr.cbars) {
        ui_no("NOTHING COPIED", "SHIFT + OCT-: COPY");
        return;
    }
    if (tl_begin())
        return;
    for (k = 0; k < NTRK; first += cn == 255u ? 0u : cn, k++) {
        static tlp_t ins[TLC_N];
        cn = tlr.cn[k];
        if ((rc = tl_load(k)) != 0)
            break;
        T = tl_total();
        if ((cn == 255u || !cn) && T <= t)          /* (nothing of its own to paste, its list over by then: as it was) */
            continue;
        if (T < t) {                                /* (its list over before the cursor: RESTs up to it) */
            tlp_t g = {t - T, 0, 0, 0, 0, 1};
            if ((rc = tl_splice(tlw_n, 0, &g, 1)) != 0)
                break;
        }
        if ((rc = tl_cut(t, &at, 0)) != 0)
            break;
        if (at < tlw_n && !tlw[at].s0) {            /* (what follows: the sound it had) */
            tl_snd_before(at, s);
            tlw[at].s0 = s[0];
            tlw[at].s1 = s[1];
        }
        if (cn == 255u) {                           /* (no list where it was copied: silence) */
            ins[0] = (tlp_t){C, 0, 0, 0, 0, 1};
            cn = 1;
            rc = tl_splice(at, 0, ins, 1);
            cn = 255u;
        } else {
            for (i = 0; i < cn; i++)
                ins[i] = tlr.clip[first + i];
            rc = tl_splice(at, 0, ins, cn);
        }
        if (rc || (rc = tl_store(k)) != 0)
            break;
    }
    if (rc)
        tl_refuse(k, rc, t);
    tl_end(!rc, "PASTE");
    if (!rc) {
        char b[24];
        tl_bars_say("PASTED", tlr.bar, tlr.bar + tlr.cbars - 1u);
        str_cpy(b, ui.msg, sizeof b);
        ui_message(b);
    }
}
/* the range cut out, what follows moved back; copied first */
static void tl_cutout(void)
{
    uint32_t lo, hi, a, b, k, T, ia, ib, w;
    int rc = 0, cp;
    if (tli.on)
        return;
    tl_range(&lo, &hi);
    a = w = lo * TL_BAR;
    b = (hi + 1u) * TL_BAR;
    if (tl_begin())
        return;
    if ((cp = tl_copy(1)) == 1) {
        tl_end(0, "CUT");
        return;
    }
    for (k = 0; k < NTRK; k++) {
        uint8_t s[2];
        if ((rc = tl_load(k)) != 0)
            break;
        T = tl_total();
        if (T <= a)
            continue;
        if ((rc = tl_cut2(a, b, T, &ia, &ib, &w, 1, 0)) != 0)   /* ((fork) from part-way into a pass: END there) */
            break;
        tl_snd_before(ib, s);                       /* (what follows: the sound it had) */
        if (ib < tlw_n && !tlw[ib].s0) {
            tlw[ib].s0 = s[0];
            tlw[ib].s1 = s[1];
        }
        if ((rc = tl_splice(ia, ib - ia, tlw, 0)) != 0)
            break;
        tl_seam(ia);
        if ((rc = tl_store(k)) != 0)
            break;
    }
    if (rc)
        tl_refuse(k, rc, w);
    else {
        tlr.bar = (uint16_t)lo;                     /* (the cursor where the range began, before tl_end puts the tracks
                                                     * there) */
        tlr.anchor = 0;
    }
    tl_end(!rc, "CUT");
    if (!rc) {
        tl_bars_say("CUT", lo, hi);
        if (cp == 2)                                /* ((fork) cut, the copy refused: said with it) */
        {
            char d[24];
            str_cpy(d, ui.msg, sizeof d);
            ui_warn(d, "NOT COPIED: MID-PATTERN");
        }
    }
}
/* every track on its entry at 48ths at (bank.c song_from's way, with a chain's repeats as the timeline counts them):
 * a list shorter than that, round from its start (it loops); sl_at[k] its steps into it (played: part-way) */
static void tl_seek(uint32_t at)
{
    tl_clip_t *c = tl_cb;
    uint32_t j, i, n, end, o, e;
    for (j = 0; j < NTRK; j++) {
        sl_at[j] = at;
        n = tl_clips(j, c, &end);
        if (!end)
            continue;
        o = at % end;
        for (i = 0; i < n && o >= TL_CEND(&c[i]); i++)
            ;
        if (i == n)
            continue;
        o -= c[i].at;
        chain_rep[j] = (uint8_t)(o / c[i].len);     /* (the repeats made: a chain's; one pattern's, the steps below) */
        if (c[i].e1 > c[i].e0) {
            o %= c[i].len;
            for (e = c[i].e0; e < c[i].e1 && o >= ent_len48(j, e); e++)
                o -= ent_len48(j, e);
        } else {
            e = c[i].e0;
            chain_rep[j] = 0;
        }
        (void)ent_go(j, e);
        sl_at[j] = o;
    }
}
/* SHIFT + PLAY on SONG: the song from the cursor's bar ((fork, INSERT) or from bar `bar`) */
static void tl_play_at(uint32_t bar)
{
    uint32_t at = bar * TL_BAR, j;
    char b[8];
    if (song.g[G_CLOCK]) {
        ui_no("CLOCK EXTERNAL", "MENU > MIDI > CLOCK");
        return;
    }
    transport_stop_now();
    for (j = 0; j < NTRK; j++)
        launch_q[j].armed = 0;
    bank_poll();
    tl_seek(at);
    song_end = 0;
    fm1_irq_off();
    sl_pos = at / 12u;
    sl_on = 1;
    transport_req = 1;
    fm1_irq_on();
    fmt_int(b, (int32_t)bar + 1);
    ui_say("FROM BAR ", b);
}
static void tl_play_from(void) { tl_play_at(tlr.bar); }

/* ---- (fork) a track's entry out, those after it pulled in: REC + EDIT on SONG ---- */
/* the picked entry (a chain: all of it) taken out of the selected track's list, what follows it moved back; the rest of
 * the song stays (SAVE held puts it back) */
static void tl_del_entry(void)
{
    uint32_t k = song.sel % NTRK, e = sg.entry % NENT, b0, b1, a, b, ia, ib, w;
    uint8_t s[2];
    char t[12];
    int rc;
    (void)ent_block(k, e, &b0, &b1);
    ent_tag(t, k, b0);
    if (!ent_len48(k, b0)) {                        /* (past the list's end) */
        ui_say(t, " EMPTY");
        return;
    }
    if (tl_begin())
        return;
    a = w = ent_at48(k, b0);
    b = a + ent_span48(k, b0);
    if (!(rc = tl_load(k)) && !(rc = tl_cut2(a, b, tl_total(), &ia, &ib, &w, 0, 0))) {
        tl_snd_before(ib, s);                       /* (what follows: the sound it had) */
        if (ib < tlw_n && !tlw[ib].s0) {
            tlw[ib].s0 = s[0];
            tlw[ib].s1 = s[1];
        }
        if (!(rc = tl_splice(ia, ib - ia, tlw, 0))) {
            tl_seam(ia);
            rc = tl_store(k);
        }
    }
    if (rc)
        tl_refuse(k, rc, w);
    else {
        tlr.bar = (uint16_t)(a / TL_BAR);
        tlr.anchor = 0;
    }
    tl_end(!rc, "DELETE");
    if (!rc) {
        sg.entry = (uint8_t)b0;                     /* (on what came after it, now there) */
        ui_say(t, " DELETED");
    }
}

/* ---- (fork) INSERT: OCT+ held on SONG (ui.c tli) ---- */
/* KNOB 1 picks a gap between the track's entries (its start, its list's end too), KNOB 2 what goes in (NEW, REST, a
 * pattern), KNOB 3 its LENGTH (by passes; SHIFT: by steps), KNOB 4 whether the other tracks are pushed too (PUSHES
 * TRACK / ALL). It is in the lists while open (tl_was the lists before, as for an edit), so it is drawn and PLAY plays
 * it (from the bar before); OCT+ keeps it (one undo, SAVE held), OCT- or HOME takes it out again, as does leaving the
 * page. NEW is silence till OCT+ makes
 * the pattern (the track's LEN and DIV, empty). A REST counts in bars. Every track: a gap as long on each other track
 * at the same place (a pass there not cut: refused, said) */
static uint32_t tli_unit(uint32_t *d)              /* the steps of a pass of what goes in, *d their 48ths; 0 none */
{
    const track_t *t = &trk[tli.k % NTRK];
    uint32_t p = tli.pick;
    *d = 12u;
    if (p == PAT_REST)
        return 16u;                                 /* (a bar of sixteenths) */
    if (p == SPICK_NEW) {
        *d = DIV_48[(uint32_t)t->p[P_SDIV] % (sizeof DIV_48 / sizeof DIV_48[0])];
        return (uint32_t)t->p[P_SLEN];
    }
    if (!p || p > NPAT || !pool_used(p - 1u))
        return 0;
    *d = DIV_48[pool_div(p - 1u)];
    return pool_len(p - 1u);
}
/* the gap on track k (the lists as they are) at t or the first after it, then s gaps on (its start .. its list's end);
 * its time */
static uint32_t tli_gap(uint32_t k, uint32_t t, int32_t s)
{
    uint32_t i, z = 0, n, pos, c = 0xFFFFu, j;
    if (tl_load(k))
        return t;
    for (i = 0, n = 0, pos = 0;; i = z + 1u, n++) {
        if (c == 0xFFFFu && pos >= t)
            c = n;
        if (i >= tlw_n)
            break;
        z = tl_bend(i);
        pos += tl_bpass(i, z) * tlw[z].reps - tl_bsh(i, z);
    }
    if (c == 0xFFFFu)
        c = n;
    j = (uint32_t)clamp((int32_t)c + s, 0, (int32_t)n);
    for (i = 0, pos = 0; j--; i = z + 1u) {
        z = tl_bend(i);
        pos += tl_bpass(i, z) * tlw[z].reps - tl_bsh(i, z);
    }
    return pos;
}
/* what goes in, put in at tli.t (the lists: as they were); 0 done, else tl_store's rc (tli.rk: the track), 7 no
 * pattern */
static int tli_put(void)
{
    uint32_t k = tli.k % NTRK, i, z, j, d, U, L, pos = 0;
    tlp_t p;
    int rc;
    tli.rk = (uint8_t)k;
    if ((rc = tl_load(k)) != 0)
        return rc;
    for (i = 0; i < tlw_n && pos < tli.t; i = z + 1u) {
        z = tl_bend(i);
        pos += tl_bpass(i, z) * tlw[z].reps - tl_bsh(i, z);
    }
    tli.at = pos;
    if (!(U = tli_unit(&d)))
        return 7;
    L = ((tli.reps - 1u) * U + (tli.end ? tli.end : U)) * d;
    memset(&p, 0, sizeof p);
    p.reps = 1;
    if (tli.pick == PAT_REST || tli.pick == SPICK_NEW)
        p.gap = L;                                  /* (NEW: silence till OCT+) */
    else {
        p.pat = tli.pick;
        p.reps = tli.reps;
        p.end = tli.end;
        p.d = (uint16_t)d;
    }
    if ((rc = tl_splice(i, 0, &p, 1)) != 0 || (rc = tl_store(k)) != 0)
        return rc;
    tli.len = L;
    tli.blk = 0;
    for (j = 0; tli.all && j < NTRK; j++) {        /* (every track: as long a gap at the same place; one mid-pattern
                                                     * there: noted, the others still looked at, so all are said) */
        if (j == k)
            continue;
        if ((rc = tl_load(j)) != 0) {
            tli.rk = (uint8_t)j;
            return rc;
        }
        if (tl_total() <= pos)                      /* (its list over by then: as it was) */
            continue;
        memset(&p, 0, sizeof p);
        p.gap = L;
        p.reps = 1;
        if ((rc = tl_cut(pos, &i, 0)) == 3) {
            tli.blk |= (uint8_t)(1u << j);
            continue;
        }
        if (rc || (rc = tl_splice(i, 0, &p, 1)) != 0 || (rc = tl_store(j)) != 0) {
            tli.rk = (uint8_t)j;
            return rc;
        }
    }
    return tli.blk ? 3 : 0;
}
/* why it can't go in, as the header says it while it can't (ui_blocks.c draw_head_blocks): "T1 MID-PATTERN AT BAR 13",
 * "T1 T3 ..", "3 TRACKS .."; "T2: 16 ENTRIES FULL" ..; 0: it can */
static const char *tli_why(void)
{
    static char b[32];
    uint32_t j, n = 0;
    char t[4] = {'T', 0, ' ', 0};
    if (!tli.on || !tli.rc)
        return 0;
    b[0] = 0;
    if (tli.rc == 3u && tli.blk) {
        for (j = 0; j < NTRK; j++)
            n += (tli.blk >> j) & 1u;
        if (n > 2u) {
            fmt_int(b, (int32_t)n);
            str_cpy(b + str_len(b), " TRACKS ", sizeof b - str_len(b));
        } else
            for (j = 0; j < NTRK; j++)
                if ((tli.blk >> j) & 1u) {
                    t[1] = (char)('1' + j);
                    str_cpy(b + str_len(b), t, sizeof b - str_len(b));
                }
        str_cpy(b + str_len(b), "MID-PATTERN AT BAR ", sizeof b - str_len(b));
        fmt_int(b + str_len(b), (int32_t)(tli.at / TL_BAR) + 1);
        return b;
    }
    if (tli.rc == 7u)
        return "NO SUCH PATTERN";
    t[1] = (char)('1' + tli.rk % NTRK);
    t[2] = 0;
    str_cpy(b, t, sizeof b);
    str_cpy(b + 2, tli.rc == 5u ? ": 16 ENTRIES FULL" : tli.rc == 6u ? ": NO REST FITS" : ": TOO MANY PARTS",
            sizeof b - 2u);
    return b;
}
static void tli_base(void)                          /* the lists as they were when it opened */
{
    fm1_irq_off();
    memcpy(&lists, tl_was, sizeof lists);
    fm1_irq_on();
}
/* the lists again with it in (refused: as they were, said); the entry picked on it, the bar cursor at it */
static void tli_apply(void)
{
    uint32_t k = tli.k % NTRK, e;
    int rc;
    tli_base();
    tli.len = 0;
    rc = tli_put();
    if (rc == 3 && tli.blk) {                       /* (every track, some mid-pattern: its own track's alone, drawn and
                                                     * heard; OCT+ off, the header says why) */
        uint8_t blk = tli.blk;
        int r2;
        tli_base();
        tli.all = 0;
        r2 = tli_put();
        tli.all = 1;
        tli.blk = r2 ? 0u : blk;
        if (r2)
            rc = r2;
    }
    tli.rc = (uint8_t)rc;
    if (rc && !tli.blk) {                           /* (refused: as it was; the header says why, as long as it is so) */
        tli_base();
        tli.len = 0;
    } else {
        for (e = 0; e < NENT && !(ent_len48(k, e) && ent_at48(k, e) == tli.at); e++)
            ;
        if (e < NENT)
            sg.entry = (uint8_t)e;
    }
    tlr.bar = (uint16_t)(tli.at / TL_BAR);
    tlr.anchor = 0;
    bk.gen++;
}
static void tli_play(void)                          /* PLAY in INSERT: from the bar before it */
{
    uint32_t b = tli.at / TL_BAR;
    tl_play_at(b ? b - 1u : 0u);
}
static void tli_redo(void)                          /* a change: in again; playing, heard again from the bar before */
{
    int pl = song.playing || seq_counting();
    if (pl)
        transport_stop_now();
    tli_apply();
    if (pl && !tli.rc)
        tli_play();
}
static void tli_open(void)
{
    uint32_t k = song.sel % NTRK, e = sg.entry % NENT, b0, b1, p = song_pick();
    if (tli.on || tl_begin())
        return;
    memset(&tli, 0, sizeof tli);
    tli.on = 1;
    tli.k = (uint8_t)k;
    tli.e0 = (uint8_t)e;
    tli.bar0 = tlr.bar;
    tli.reps = 1;
    tli.pick = (uint8_t)(p == SPICK_NEW || p == PAT_REST || (p && p <= NPAT) ? p : PAT_REST);   /* (KNOB 2's pick,
                                                     * else a REST: a wait) */
    (void)ent_block(k, e, &b0, &b1);
    tli.t = ent_len48(k, b0) ? ent_at48(k, b0) : ent_at48(k, NENT);   /* (before the entry's block; past: the end) */
    sg.pick = 0;
    tli_apply();
    if (!tli.rc)
        ui_message("INSERT");
}
/* HOME, or the page left: taken out again, the entry and the bar cursor where they were */
static void tli_close(const char *why)
{
    if (!tli.on)
        return;
    tli.on = 0;
    if (song.playing || seq_counting())
        transport_stop_now();
    tl_end(0, 0);
    sg.entry = tli.e0;
    tlr.bar = tli.bar0;
    tlr.anchor = 0;
    tl_seek((uint32_t)tlr.bar * TL_BAR);
    bk.gen++;
    if (why)
        ui_message(why);
}
/* OCT+: kept (NEW: the pattern made now), one undo */
static void tli_commit(void)
{
    uint32_t k = tli.k % NTRK, n, e;
    char b[24];
    if (song.playing || seq_counting())
        transport_stop_now();
    if (tli.rc || !tli.len)                         /* (it can't: the header says why, OCT+ is off) */
        return;
    if (tli.pick == SPICK_NEW) {
        bank_poll();
        rec_empty(bk_rec, &trk[k]);
        if ((n = pool_alloc()) == NPAT || pat_keep_now(n, bk_rec)) {
            ui_no("PATTERNS FULL", WAY_PATTERNS);
            return;
        }
        tli.pick = (uint8_t)(n + 1u);
        tli_apply();
        if (tli.rc)
            return;
    }
    e = sg.entry;
    tli.on = 0;
    tl_end(1, "INSERT");
    sg.entry = (uint8_t)e;
    ent_tag(b, k, e);
    str_cpy(b + str_len(b), " INSERTED", sizeof b - str_len(b));
    ui_message(b);
}
static void tli_oct(uint32_t oct)                   /* OCT+ keep, OCT- out again (as HOME) */
{
    if (oct & 2u)
        tli_commit();
    else
        tli_close("INSERT CANCELLED");
}
/* the knobs while it is open: 1 the gap, 2 what goes in, 3 its length (fine: SHIFT, a step a detent), 4 PUSHES: this
 * track (left), every track (right) */
static void tli_knob(uint32_t slot, int32_t s, int fine)
{
    uint32_t U, d, T, R = tli.reps, E = tli.end, v, m;
    if (!s || slot > 3u || (slot == 3u && (s > 0) == tli.all))
        return;
    tli_base();
    if (slot == 3u)
        tli.all = (uint8_t)(s > 0);
    else if (slot == 0u)
        tli.t = tli_gap(tli.k, tli.t, s);
    else if (slot == 1u) {                          /* (NEW, REST, the patterns there are) */
        v = tli.pick == SPICK_NEW ? 1u : tli.pick == PAT_REST ? 2u : tli.pick + 2u;
        for (; s; s += s > 0 ? -1 : 1) {
            m = v;
            do
                m = s > 0 ? m + 1u : m - 1u;
            while (m >= 3u && m < NPAT + 3u && !pool_used(m - 3u));
            if (m < 1u || m >= NPAT + 3u)
                break;
            v = m;
        }
        tli.pick = (uint8_t)(v == 1u ? SPICK_NEW : v == 2u ? PAT_REST : v - 2u);
        if ((U = tli_unit(&d)) != 0u && tli.end >= U)
            tli.end = 0;
    } else {
        if (!(U = tli_unit(&d)))
            U = 1u;
        if (fine) {
            T = (R - 1u) * U + (E ? E : U);
            T = (uint32_t)clamp((int32_t)T + accel(EN_K3, s, (int32_t)(16u * U)), 1, (int32_t)(16u * U));
            R = (T + U - 1u) / U;
            E = T - (R - 1u) * U;
            if (E >= U)
                E = 0;
        } else {
            if (E && s > 0) {                       /* (x1.5: up x2, down x1, as on an entry) */
                E = 0;
                s--;
            } else if (E && R > 1u) {
                E = 0;
                R--;
                s++;
            } else if (E)
                s = 0;
            R = (uint32_t)clamp((int32_t)R + s, 1, 16);
        }
        tli.reps = (uint8_t)R;
        tli.end = (uint16_t)E;
    }
    tli_redo();
}
/* each pass: the page left: out again; another track picked (ALGORITHM): it goes there, at the same place or the
 * next gap */
static void tli_poll(void)
{
    if (!tli.on)
        return;
    if (cur_page()->graph != GR_SONG || ui.home || ui.menu) {
        tli_close("INSERT CANCELLED");
        return;
    }
    if (song.sel % NTRK != tli.k) {
        uint32_t d;
        tli_base();
        tli.k = (uint8_t)(song.sel % NTRK);
        tli.t = tli_gap(tli.k, tli.t, 0);
        if (tli.pick == SPICK_NEW && tli.end >= tli_unit(&d))
            tli.end = 0;
        tli_redo();
    }
}
