/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Felucca UI: the keys as buttons, drawn where they are on the unit (included by ui_graph.c;
 * research/07-firmware/design/key-actions, round 5).
 *
 * Where the 27 keys (F3 .. G5) are buttons (NAME, the layers' maps, the DRUM grid, SHIFT's map), the screen draws
 * them as keys: the black keys a row above the white ones, half a key over, each key its job. A map fills ka[] (a job
 * and a state a key) and draws it with one of:
 *   ka_span      white places p0 .. p1 at a pitch, their black keys over them: an octave a row (F .. E, 7 white
 *                keys, 34 px), so every row has the same shape; the black keys' printed labels (OP1 .. POLY) in a
 *                3 x 5 pixel font over them (ka_print)
 *   ka_strip     the whole keyboard to scale, 15 px a white key (SHIFT's map); ka_strip_at: at any pitch, under a
 *                grid's own columns (the DRUM grid)
 *   ka_group     one key holding a list (EDIT's engines, SEL's scales): one button, its items in it, tap again: down it
 * The same ka[] gives the key LEDs (ka_leds): the LED says the same as the cell.
 * Every key has one state (the grammar of the SHIFT map's cells):
 *   KS_DEAD  no job here: an outline, nothing in it (the key does nothing, and is silent); LED dark
 *   KS_IDLE  a job: a SURF tile, its word in TEXT; LED at the mid level
 *   KS_ON    a state that is on (a hit, a muted track, the cycling letter): THEME, INK; LED lit
 *   KS_HOT   the one active thing (the selected lane, the root, a held effect): ACCENT; LED lit
 *   KS_DIM   a job that can't be done now: SURF, DIM; LED glowing */
enum { KS_DEAD, KS_IDLE, KS_ON, KS_HOT, KS_DIM };
#define KA_IC_SPACE 0xE8u                                /* drawn here: a space's bracket */
#define KA_IC_BKSP 0xE9u                                 /* drawn here: delete-back (a tag pointing left, an x in it) */
#define KA_IC_COPY 0xEAu                                 /* drawn here: two sheets */
#define KA_IC_PASTE 0xEBu                                /* drawn here: a sheet into a tray */
#define KA_IC_LAST KA_IC_PASTE
/* the labels printed on the FM-1's black keys, left to right (the 11th has none) */
static const char *const KA_PRINT[11] = {"OP1", "OP2", "OP3", "OP4", "OP5", "OP6", "PIT", "GLO", "MONO", "POLY", ""};
static uint8_t ka_print;                                 /* 1: ka_span draws them over the black keys */
typedef struct {
    const char *w;                                       /* its word (0: none) */
    uint8_t ic;                                          /* its icon (ICON_NONE: none) */
    uint8_t st;                                          /* KS_* */
    uint8_t trk;                                         /* 1 + a track: the word in the track's colour */
} kact_t;
static kact_t ka[27];
static uint8_t ka_tick;                                  /* a key with no job: a tick, not a cell */
static uint8_t ka_side;                                  /* a short cell: the icon beside the word */
static uint8_t ka_num;                                   /* a cell with a track: its number big over the word */
static int32_t ka_bw;                                    /* ka_span's black keys this wide (0: 3/4 of a key) */
static uint8_t ka_big;                                   /* a tall cell: a fixed box for the icon (or number), the word
                                                         * under it on one baseline (a row's words on one line) */
static uint8_t ka_keep;                                  /* ka_span keeps its black row's room with no black key */
/* a 3 x 5 pixel font for the printed labels (OP1 .. POLY): 3 bits a row, 5 rows */
static void ka_micro(int32_t cx, int32_t y, const char *t, uint16_t ink)   /* centred on cx */
{
    static const char CH[] = "OPITGLMNY0123456";
    static const uint8_t G[16][5] = {{7, 5, 5, 5, 7}, {7, 5, 7, 4, 4}, {7, 2, 2, 2, 7}, {7, 2, 2, 2, 2}, {7, 4, 5, 5, 7},
                                     {4, 4, 4, 4, 7}, {5, 7, 7, 5, 5}, {6, 5, 5, 5, 5}, {5, 5, 2, 2, 2}, {7, 5, 5, 5, 7},
                                     {2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7}, {5, 5, 7, 1, 1}, {7, 4, 7, 1, 7},
                                     {7, 4, 7, 5, 7}};
    int32_t n = (int32_t)str_len(t), x = cx - (4 * n - 1) / 2, i, r, c;
    for (i = 0; i < n; i++, x += 4) {
        int32_t f = -1, j;
        for (j = 0; CH[j]; j++)
            if (CH[j] == t[i])
                f = j;
        if (f < 0)
            continue;
        for (r = 0; r < 5; r++)
            for (c = 0; c < 3; c++)
                if ((G[f][r] >> (2 - c)) & 1u)
                    cv_rect(x + c, y + r, 1, 1, ink);
    }
}
static void ka_clear(void)
{
    uint32_t k;
    for (k = 0; k < 27u; k++)
        ka[k] = (kact_t){0, ICON_NONE, KS_DEAD, 0};
}
static void ka_set(uint32_t k, const char *w, uint32_t ic, uint32_t st)
{
    if (k < 27u)
        ka[k] = (kact_t){w, (uint8_t)ic, (uint8_t)st, 0};
}
static uint32_t ka_white(uint32_t p)                     /* white place 0..15 -> key id */
{
    static const uint8_t W[16] = {0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26};
    return W[p & 15u];
}
static uint32_t ka_black(uint32_t q)                     /* black place 0..10 -> key id */
{
    static const uint8_t B[11] = {1, 3, 5, 8, 10, 13, 15, 17, 20, 22, 25};
    return B[q < 11u ? q : 10u];
}
static uint16_t ka_fill(uint32_t st, uint16_t *ink)
{
    switch (st) {
    case KS_HOT: *ink = T_BG; return T_ACCENT;
    case KS_ON: *ink = T_INK; return T_THEME;
    case KS_IDLE: *ink = T_TEXT; return cv_bg == T_SURF ? T_RAISE : T_SURF;   /* (a tile: on a SURF panel, RAISE) */
    case KS_DIM: *ink = T_DIM; return cv_bg == T_SURF ? T_RAISE : T_SURF;
    default: *ink = T_DIM; return T_BG;
    }
}
static void ka_glyph(int32_t x, int32_t y, uint32_t ic, uint16_t ink)   /* the two drawn glyphs, 11 x 9 at x, y */
{
    if (ic == KA_IC_COPY) {
        cv_frame(x, y, 7, 7, ink);
        cv_frame(x + 4, y + 2, 7, 7, ink);
        return;
    }
    if (ic == KA_IC_PASTE) {
        cv_frame(x + 1, y, 9, 9, ink);
        cv_rect(x + 3, y - 1, 5, 2, ink);
        cv_rect(x + 3, y + 4, 5, 1, ink);
        cv_rect(x + 3, y + 6, 4, 1, ink);
        return;
    }
    if (ic == KA_IC_SPACE) {
        cv_rect(x, y + 4, 1, 4, ink);
        cv_rect(x, y + 7, 11, 1, ink);
        cv_rect(x + 10, y + 4, 1, 4, ink);
    } else {
        cv_line(x, y + 4, x + 3, y + 1, ink);
        cv_line(x, y + 4, x + 3, y + 7, ink);
        cv_rect(x + 3, y + 1, 9, 1, ink);
        cv_rect(x + 3, y + 7, 9, 1, ink);
        cv_rect(x + 11, y + 1, 1, 7, ink);
        cv_line(x + 5, y + 2, x + 8, y + 5, ink);
        cv_line(x + 8, y + 2, x + 5, y + 5, ink);
    }
}
/* one key's cell: x, y, w, h; its word if it fits, else its icon, else its letters stacked (as high as the cell
 * allows), else the word cut. tall: the icon over the word when both fit */
static void ka_cell(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t k)
{
    const kact_t *a = &ka[k];
    uint16_t ink, fill = ka_fill(a->st, &ink);
    uint16_t wink = a->trk && a->st == KS_IDLE ? T_TRK(a->trk - 1u) : ink;
    int32_t ww = a->w ? text_w(&AF_S, a->w) : 0, has_ic = a->ic != ICON_NONE;
    uint32_t isz = w >= 24 && h >= 34 ? 16u : 12u;     /* (a big cell: the 16 px icon, where there is one) */
    if (has_ic && a->ic < KA_IC_SPACE) {               /* (an icon with no drawing at this size: none) */
        has_ic = icon_cell(&isz, a->ic) >= 0;
        if (!has_ic && w >= 25 && h >= 25) {           /* (only a 24 px one, as FX's: alone, the word dropped) */
            isz = 24u;
            has_ic = icon_cell(&isz, a->ic) >= 0 && isz == 24u;
            if (has_ic)
                ww = 999;
        }
    }
    if (a->st == KS_DEAD) {
        cv_frame(x, y, w, h, T_LINE);
        return;
    }
    cv_rrect(x, y, w, h, w < 18 ? 2 : 3, fill, cv_bg);
    if (ka_big && h >= 36) {                           /* (ka_big) the box: from y + 3 to 3 px over the word; the word's
                                                        * capitals 4 px off the foot, every cell the same */
        int32_t ly = y + h - 4 - AF_S_CAP_H, by = y + 3, bh = ly - 3 - by;
        if (ka_num && a->trk) {
            char d[2] = {(char)('0' + a->trk), 0};
            cv_text_in(x, by + CAP_IN(M, bh), w, &AF_M, d, a->st == KS_IDLE ? T_TRK(a->trk - 1u) : ink, fill);
        } else if (a->ic >= KA_IC_SPACE && a->ic <= KA_IC_LAST) {
            ka_glyph(x + (w - 11) / 2, by + (bh - 9) / 2, a->ic, ink);
        } else if (a->ic != ICON_NONE) {
            uint32_t sz = bh >= 24 && w >= 26 ? 24u : 16u;
            if (icon_cell(&sz, a->ic) < 0 || (sz == 12u && bh >= 16)) {   /* (no 24: the 16, else the 12) */
                sz = 16u;
                if (icon_cell(&sz, a->ic) < 0)
                    sz = 0u;
            }
            if (sz)
                cv_icon_in(x, by, w, bh, sz, a->ic, ink, fill);
        }
        if (a->w) {
            if (text_w(&AF_S, a->w) <= w - 2)
                cv_text_in(x, ly - AF_S_CAP_Y, w, &AF_S, a->w, ka_num ? ink : wink, fill);
            else
                cv_text_fit(x + 1, ly - AF_S_CAP_Y, &AF_S, a->w, wink, fill, w - 2);
        }
        return;
    }
    if (ka_num && a->trk && a->w && h >= 30) {         /* the track's number (M) over the word: never colour alone */
        char d[2] = {(char)('0' + a->trk), 0};
        int32_t t = y + (h - AF_M_CAP_H - 4 - AF_S_CAP_H) / 2;
        cv_text_in(x, t - AF_M_CAP_Y, w, &AF_M, d, a->st == KS_IDLE ? T_TRK(a->trk - 1u) : ink, fill);
        cv_text_in(x, t + AF_M_CAP_H + 4 - AF_S_CAP_Y, w, &AF_S, a->w, ink, fill);
        return;
    }
    if (ka_side && has_ic && isz == 12u && a->w && h < 26 && 12 + 2 + ww <= w - 2) {   /* icon beside word */
        int32_t x0 = x + (w - 14 - ww) / 2;
        if (a->ic >= KA_IC_SPACE && a->ic <= KA_IC_LAST)
            ka_glyph(x0, y + (h - 9) / 2, a->ic, ink);
        else
            cv_icon_in(x0, y, 12, h, 12, a->ic, ink, fill);
        cv_text_on(x0 + 14, y + CAP_IN(S, h), &AF_S, a->w, wink, fill);
        return;
    }
    if (has_ic && a->w && ww <= w && h >= 26) {    /* icon over word */
        int32_t is = (int32_t)isz, t = y + (h - is - 3 - AF_S_CAP_H) / 2;
        if (a->ic >= KA_IC_SPACE && a->ic <= KA_IC_LAST)
            ka_glyph(x + (w - 11) / 2, t + 2, a->ic, ink);
        else
            cv_icon_in(x, t, w, is, isz, a->ic, ink, fill);
        cv_text_in(x, t + is + 3 - AF_S_CAP_Y, w, &AF_S, a->w, wink, fill);
    } else if (a->w && ww <= w) {
        cv_text_in(x, y + CAP_IN(S, h), w, &AF_S, a->w, wink, fill);
    } else if (has_ic) {
        if (a->ic >= KA_IC_SPACE && a->ic <= KA_IC_LAST)
            ka_glyph(x + (w - 11) / 2, y + (h - 9) / 2, a->ic, ink);
        else
            cv_icon_in(x, y, w, h, isz, a->ic, ink, fill);
    } else if (a->w) {
        uint32_t n = str_len(a->w), i, rows = (uint32_t)(h - 2) / 9u;
        if (n <= rows) {                               /* stacked, a letter a row */
            int32_t t = y + (h - 9 * (int32_t)n + 2) / 2 - AF_S_CAP_Y;
            for (i = 0; i < n; i++) {
                char c[2] = {a->w[i], 0};
                cv_text_in(x, t + 9 * (int32_t)i, w, &AF_S, c, wink, fill);
            }
        } else {
            cv_text_fit(x + 1, y + CAP_IN(S, h), &AF_S, a->w, wink, fill, w - 2);
        }
    }
}

/* the strip: white place p at x 15 p (14 wide), the black keys centred on the gap between their two white keys,
 * 13 wide, a row above (hb high); the white row hw high, 2 px under it */
#define KA_STRIP_W 15
static void ka_strip(int32_t y, int32_t hb, int32_t hw)
{
    uint32_t k;
    for (k = 0; k < 27u; k++) {
        if (key_black(k)) {
            int32_t cx = KA_STRIP_W * ((int32_t)key_place(k - 1u) + 1);
            if (!(ka_tick && ka[k].st == KS_DEAD))
                ka_cell(cx - 7, y, 13, hb, k);
        } else if (ka_tick && ka[k].st == KS_DEAD) {
            cv_rect(KA_STRIP_W * (int32_t)key_place(k) + 2, y + hb + hw - 2, 10, 2, T_LINE);
        } else {
            ka_cell(KA_STRIP_W * (int32_t)key_place(k), y + hb + 2, 14, hw, k);
        }
    }
}
/* the strip at any pitch (pw px a white key from x0), so it can sit under a grid's own columns */
static void ka_strip_at(int32_t x0, int32_t pw, int32_t y, int32_t hb, int32_t hw)
{
    uint32_t k;
    for (k = 0; k < 27u; k++)
        if (key_black(k))
            ka_cell(x0 + pw * ((int32_t)key_place(k - 1u) + 1) - (pw - 2) / 2 - 1, y, pw - 2, hb, k);
        else
            ka_cell(x0 + pw * (int32_t)key_place(k), y + hb + 2, pw - 1, hw, k);
}
/* white places p0..p1 from x, kw apart (kw - 2 wide, hw high); over them the black keys between two
 * of them (3/4 kw wide, hb high). p0..p1 = F..E: one octave, the same shape in every row. ka_tick: a key with no job
 * is a 2 px tick (white) or nothing (black), and a row of black keys with no job takes no room. Returns the height */
static int32_t ka_span(int32_t x, int32_t y, int32_t kw, int32_t hb, int32_t hw, uint32_t p0, uint32_t p1)
{
    uint32_t k;
    int32_t bw = ka_bw ? ka_bw : kw * 3 / 4, any = 0, top, pr = ka_print ? 7 : 0;
    for (k = 0; k < 27u; k++)
        if (key_black(k) && key_place(k - 1u) >= p0 && key_place(k - 1u) < p1 && ka[k].st != KS_DEAD)
            any = 1;
    if (pr)                                             /* the printed labels, every black key of the span: */
        for (k = 0; k < 27u; k++)                      /* the ones with a job MID, the others DIM (landmarks) */
            if (key_black(k) && key_place(k - 1u) >= p0 && key_place(k - 1u) < p1)
                ka_micro(x + kw * ((int32_t)(key_place(k - 1u) - p0) + 1) - 1, y, KA_PRINT[key_place(k)],
                         ka[k].st != KS_DEAD ? T_MID : T_LINE);
    y += pr;
    top = any || !ka_tick || ka_keep ? hb + 2 : 0;
    for (k = 0; k < 27u; k++) {
        if (key_black(k)) {
            uint32_t wp = key_place(k - 1u);
            if (wp < p0 || wp >= p1 || (ka_tick && ka[k].st == KS_DEAD))
                continue;
            ka_cell(x + kw * ((int32_t)(wp - p0) + 1) - 1 - bw / 2, y, bw, hb, k);
        } else {
            uint32_t p = key_place(k);
            int32_t xx = x + kw * (int32_t)(p - p0);
            if (p < p0 || p > p1)
                continue;
            if (ka_tick && ka[k].st == KS_DEAD)
                cv_rect(xx + 2, y + top + hw - 2, kw - 6, 2, T_LINE);
            else
                ka_cell(xx, y + top, kw - 2, hw, k);
        }
    }
    return pr + top + hw;
}
/* one key that holds a list (tap again: down it) as ONE button, its items inside it: x y w h, n items
 * (a word each, an icon each or 0), cur the item now (-1: another key's), dim a mask of items that can't be had now.
 * The key now: an ACCENT edge, its item ACCENT filled; the others (the next a tap away too: (fork, the owner's note
 * from the FM-1) its ACCENT ink read as a second "now") TEXT. Rows: 3 always, so the buttons of a map line up */
static void ka_group(int32_t x, int32_t y, int32_t w, int32_t h, uint32_t n, const char *const *nm, const uint8_t *ic,
                     int cur, uint32_t dim)
{
    uint16_t fill = cv_bg == T_SURF ? T_RAISE : T_SURF;
    int32_t rh = (h - 6) / 3, i;
    if (cur >= 0) {
        cv_rrect(x, y, w, h, 4, T_ACCENT, cv_bg);
        cv_rrect(x + 2, y + 2, w - 4, h - 4, 3, fill, T_ACCENT);
    } else {
        cv_rrect(x, y, w, h, 4, fill, cv_bg);
    }
    for (i = 0; i < (int32_t)n; i++) {
        int32_t ry = y + 3 + rh * i, on = i == cur;
        uint16_t f = on ? T_ACCENT : fill, ink = on ? T_BG : (dim >> i) & 1u ? T_DIM : T_TEXT;
        if (on)
            cv_rrect(x + 4, ry + 1, w - 8, rh - 2, 2, T_ACCENT, fill);
        else if (i && i - 1 != cur)                   /* a hairline between two items */
            cv_rect(x + 8, ry, w - 16, 1, T_LINE);
        if (ic && ic[i] != ICON_NONE && rh >= 26) {   /* the icon over the word */
            int32_t t = ry + (rh - 12 - 3 - AF_S_CAP_H) / 2;
            cv_icon_in(x, t, w, 12, 12, ic[i], ink, f);
            cv_text_in(x, t + 15 - AF_S_CAP_Y, w, &AF_S, nm[i], ink, f);
        } else {
            cv_text_in(x, ry + CAP_IN(S, rh), w, &AF_S, nm[i], ink, f);
        }
    }
}
/* the key LEDs of the map in ka[] (ui_input.c ui_leds), bit k = key k: ON / HOT lit, IDLE at the mid level, DIM
 * glowing, DEAD dark */
static void ka_leds(uint32_t *lit, uint32_t *mid, uint32_t *glow)
{
    uint32_t k;
    *lit = *mid = *glow = 0;
    for (k = 0; k < 27u; k++) {
        uint32_t st = ka[k].st;
        *lit |= (uint32_t)(st == KS_ON || st == KS_HOT) << k;
        *mid |= (uint32_t)(st == KS_IDLE) << k;
        *glow |= (uint32_t)(st == KS_DIM) << k;
    }
}
