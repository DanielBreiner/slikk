/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Felucca UI: NAME, naming a user preset or a project on the device (included by ui_input.c).
 *
 * Where: SAVE > USER, SAVE (KNOB 4, OCT+) and SAVE > PROJECT, SAVE: after the OVERWRITE? dialog when the slot is
 * used, the NAME screen opens before anything is written; OCT+ writes, OCT- cancels (back to the page, nothing
 * written). EDIT on those pages renames the selected slot (only its name is written). The name is prefilled:
 * USER the sound's own (the user preset it came from) or the automatic one ("DIGITAL 14"), PROJECT the current
 * project's (as loaded or last saved; none: "PROJECT A"), so SAVE, OCT+, OCT+ saves with the default name.
 * Writing needs the transport stopped (STOP TO SAVE; the screen stays).
 *
 * The keys type and never sound, record or send MIDI (seq.c keyboard_block: song.grid 2). Upper case, at most 12.
 * (design/key-actions, round 5) The keys are a phone's keypad: its 12 keys on F .. A# of two octaves, each group of
 * six its black keys over its white ones, as the screen draws them and the hand meets them:
 *   F#3 G#3 A#3 (OP1 OP2 OP3)   1 -._/#+   2 ABC   3 DEF
 *   F3 G3 A3                    4 GHI      5 JKL   6 MNO
 *   F#4 G#4 A#4 (OP6 PIT GLO)   7 PQRS     8 TUV   9 WXYZ
 *   F4 G4 A4                    ABC / 123  SPACE   DELETE      (a phone's * 0 #)
 *   ABC          a tap types the key's first character, another tap of the same key within 0.8 s the next one
 *                (cycling); another key, POLY (it keeps the letter, the cursor past it) or 0.8 s without a tap keeps
 *                it and moves on.
 *   123          one tap, one digit: 1 .. 9 on the keypad, 0 on SPACE's key.
 *   MONO POLY    the cursor left / right (C#5 D#5: the arrows on every map; held: they repeat, as DELETE does,
 *                the character before the cursor). The other keys do nothing (silent).
 *   KNOB 1       the cursor; KNOB 2 the character at the cursor (SPACE A..Z 0..9 - . _ / # +; at the end: a new one).
 *   LEDs         (ui_keys.c ka_leds) the keypad and the arrows at the mid level, the key whose letters are being
 *                cycled breathes (the one to press next); the rest dark.
 * Spaces at either end are dropped when it is written; an empty name: USER the automatic one, PROJECT none. */
enum { NK_NONE, NK_USER_SAVE, NK_USER_RENAME, NK_PROJ_SAVE, NK_PROJ_RENAME };
#define NM_LEN 12u
#define NM_TAP_MS 800u                                 /* multi-tap: the next letter within this */
#define NM_REP_MS 450u                                 /* a held arrow / DELETE repeats after this, */
#define NM_RATE_MS 90u                                 /* .. every this */
enum { NB_LEFT, NB_SPACE, NB_RIGHT, NB_DEL, NB_MODE, NB_NONE };
enum { NP_MODE = 9, NP_SPACE, NP_DEL, NP_N };          /* the keypad: 1 .. 9 (0 .. 8), then the phone's bottom row */
static const uint8_t NP_KEY[NP_N] = {1, 3, 5, 0, 2, 4, 13, 15, 17, 12, 14, 16};   /* a phone key's key (F3 = 0) */
#define NM_LEFT 20u                                    /* MONO, C#5 */
#define NM_RIGHT 22u                                   /* POLY, D#5 */
static const char *const NM_ABC[9] = {"-._/#+", "ABC", "DEF", "GHI", "JKL", "MNO", "PQRS", "TUV", "WXYZ"};
static const char NM_SET[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._/#+";   /* KNOB 2 */
static struct {
    uint8_t kind;                                      /* NK_*: NK_NONE = closed */
    uint8_t slot;
    uint8_t len, cur;                                  /* the name's length; the cursor 0..len */
    uint8_t num;                                       /* the keypad: 0 ABC, 1 123 */
    uint8_t key;                                       /* the phone key (0 .. 8, + 1) of the letter being cycled, 0 none */
    uint8_t tap;                                       /* .. that letter's index in its group */
    uint8_t rep;                                       /* the key (+ 1) of a held arrow / DELETE, 0 none */
    uint32_t t, rep_t;                                 /* fm1_ms of the last tap; of the next repeat */
    uint32_t sig;                                      /* drawn-state cache */
    char s[NM_LEN + 1u];
    char ph[NM_LEN + 1u];                              /* what an empty name saves as / shows ("PROJECT A") */
} nm __attribute__((section(".pool")));                /* (zero-initialised; main loop only: off the audio code's .bss) */

static int name_on(void) { return nm.kind != NK_NONE; }
static void name_close(void)
{
    if (nm.kind)
        ui.force = 1;
    nm.kind = NK_NONE;
}
/* the keys: 2 = NAME's (silent), 1 = the DRUM grid, 0 = notes (seq.c keyboard_block reads song.grid) */
static uint32_t keys_mode(void) { return name_on() ? 2u : (uint32_t)grid_on(); }

static const char *nm_group(uint32_t i)                /* phone key i's characters (1 .. 9, SPACE's in 123: 0) */
{
    static char one[2];
    if (!nm.num && i < 9u)
        return NM_ABC[i];
    one[0] = i < 9u ? (char)('1' + i) : '0';
    return one;
}
static uint32_t nm_pkey(uint32_t k)                    /* key k's phone key, NP_N none */
{
    uint32_t i;
    for (i = 0; i < NP_N && NP_KEY[i] != k; i++)
        ;
    return i;
}
static uint32_t nm_fn(uint32_t k)                      /* key k's editing function, NB_NONE: it types, or nothing */
{
    uint32_t i = nm_pkey(k);
    return k == NM_LEFT ? NB_LEFT : k == NM_RIGHT ? NB_RIGHT : i == NP_DEL ? NB_DEL : i == NP_MODE ? NB_MODE :
           i == NP_SPACE && !nm.num ? NB_SPACE : NB_NONE;
}

static void name_open(uint32_t kind, uint32_t slot)
{
    char b[16];
    nm.kind = (uint8_t)kind;
    nm.slot = (uint8_t)slot;
    nm.num = nm.key = nm.rep = 0;
    b[0] = 0;
    if (kind == NK_USER_SAVE || kind == NK_USER_RENAME) {
        uint32_t e = kind == NK_USER_RENAME ? up_engine(slot) : TSEL->eng_req;
        up_auto_name(nm.ph, e, slot);
        if (kind == NK_USER_RENAME)
            up_name(slot, b);
        else if (user_of(TSEL) < UP_SLOTS)             /* the sound's own name */
            up_name(user_of(TSEL), b);
        else
            str_cpy(b, nm.ph, sizeof b);
    } else {
        str_cpy(nm.ph, "PROJECT A", sizeof nm.ph);
        nm.ph[8] = (char)('A' + (slot & 3u));
        if (kind == NK_PROJ_RENAME)
            project_name(slot, b);
        else
            project_cur_name(b);
    }
    str_cpy(nm.s, b, sizeof nm.s);
    nm.len = nm.cur = (uint8_t)str_len(nm.s);
    ui.force = 1;
}

/* SAVE > USER / PROJECT, EDIT: rename the selected slot */
static void name_rename(void)
{
    int user = cur_page()->graph == GR_USER;
    uint32_t k = user ? ui.uslot : (uint32_t)song.g[G_SLOT] - 1u;
    if (!(user ? up_used(k) : project_used(k) && !proj_old(k)))
        ui_no((user ? up_old(k) : proj_old(k)) ? "OLD FORMAT" : "EMPTY SLOT", "");   /* ((2.0) kept, not renamed) */
    else if (transport_busy())
        ui_no("STOP TO RENAME", "");
    else
        name_open(user ? NK_USER_RENAME : NK_PROJ_RENAME, k);
}

static void nm_commit(void)                            /* the letter being cycled is kept: the cursor past it */
{
    if (nm.key) {
        nm.key = 0;
        nm.cur++;
    }
}
static int nm_insert(char c)                           /* at the cursor (it stays on it); 0 = full */
{
    uint32_t i;
    if (nm.len >= NM_LEN) {
        ui_no("NAME FULL", "");
        return 0;
    }
    for (i = nm.len; i > nm.cur; i--)
        nm.s[i] = nm.s[i - 1u];
    nm.s[nm.cur] = c;
    nm.s[++nm.len] = 0;
    return 1;
}
static void nm_type(uint32_t p)                         /* phone key p (1 .. 9; 123: and 0) */
{
    const char *g = nm_group(p);
    uint32_t n = str_len(g);
    if (nm.key == p + 1u && fm1_ms - nm.t < NM_TAP_MS) {   /* the same key again: its next character */
        nm.tap = (uint8_t)((nm.tap + 1u) % n);
        nm.s[nm.cur] = g[nm.tap];
        nm.t = fm1_ms;
        return;
    }
    nm_commit();
    if (!nm_insert(g[0]))
        return;
    if (n > 1u) {
        nm.key = (uint8_t)(p + 1u);
        nm.tap = 0;
        nm.t = fm1_ms;
    } else {
        nm.cur++;
    }
}
static void nm_do(uint32_t f)                          /* a black key's function */
{
    uint32_t i;
    nm_commit();
    switch (f) {
    case NB_LEFT:
        if (nm.cur)
            nm.cur--;
        break;
    case NB_RIGHT:
        if (nm.cur < nm.len)
            nm.cur++;
        break;
    case NB_SPACE:
        if (nm_insert(' '))
            nm.cur++;
        break;
    case NB_DEL:
        if (!nm.cur)
            break;
        for (i = --nm.cur; i < nm.len; i++)
            nm.s[i] = nm.s[i + 1u];
        nm.len--;
        break;
    case NB_MODE:
        nm.num ^= 1u;
        break;
    default:
        break;
    }
}
static void nm_knob(uint32_t k, int32_t s)             /* KNOB 1 the cursor, KNOB 2 the character there */
{
    int32_t i, n = (int32_t)sizeof NM_SET - 1;
    nm_commit();
    if (k == 0u) {
        nm.cur = (uint8_t)clamp((int32_t)nm.cur + s, 0, nm.len);
        return;
    }
    if (nm.cur == nm.len && !nm_insert(' '))           /* at the end: a new character (from SPACE) */
        return;
    for (i = 0; i < n && NM_SET[i] != nm.s[nm.cur]; i++)
        ;
    i = i < n ? i : 0;
    nm.s[nm.cur] = NM_SET[((i + s) % n + n) % n];
}

/* OCT+: the name (spaces at its ends dropped) is written; the screen stays while that is refused (playing) */
static void name_ok(void)
{
    char b[NM_LEN + 1u];
    uint32_t a = 0, z;
    nm_commit();
    for (z = nm.len; z && nm.s[z - 1u] == ' '; z--)
        ;
    while (a < z && nm.s[a] == ' ')
        a++;
    for (z -= a, b[z] = 0; z--;)
        b[z] = nm.s[a + z];
    if (transport_busy()) {
        ui_no(nm.kind == NK_USER_RENAME || nm.kind == NK_PROJ_RENAME ? "STOP TO RENAME" : "STOP TO SAVE", "");
        return;
    }
    switch (nm.kind) {
    case NK_USER_SAVE:
        up_ui_named(2, nm.slot, b);
        break;
    case NK_USER_RENAME:
        up_ui_named(3, nm.slot, b);
        break;
    case NK_PROJ_SAVE:
        project_save_as(nm.slot, b);
        break;
    default:
        project_rename(nm.slot, b);
        break;
    }
    name_close();
}

/* one UI frame of NAME (ui_input.c): note edges, OCT taps (bit 0 OCT-, bit 1 OCT+) */
static void name_input(uint32_t notes, uint32_t oct)
{
    uint32_t k;
    int32_t s;
    song.grid = 2;                                     /* (already: keys_mode) */
    if (nm.key && fm1_ms - nm.t >= NM_TAP_MS)          /* 0.8 s without a tap: the letter is kept */
        nm_commit();
    for (k = 0; k < 27u; k++) {
        uint32_t f = nm_fn(k), p = nm_pkey(k);
        if (!((notes >> k) & 1u))
            continue;
        if (p < 9u || (p == NP_SPACE && nm.num)) {
            nm_type(p);
            continue;
        }
        if (f == NB_RIGHT && nm.key) {                 /* POLY while a letter cycles: it is kept, the cursor past it */
            nm_commit();
            continue;
        }
        if (f == NB_NONE)                              /* (a key with no job: nothing) */
            continue;
        nm_do(f);
        if (f == NB_LEFT || f == NB_RIGHT || f == NB_DEL) {
            nm.rep = (uint8_t)(k + 1u);
            nm.rep_t = fm1_ms + NM_REP_MS;
        }
    }
    if (nm.rep && !((fm1_in.notes >> (nm.rep - 1u)) & 1u))
        nm.rep = 0;
    else if (nm.rep && (int32_t)(fm1_ms - nm.rep_t) >= 0) {
        nm_do(nm_fn(nm.rep - 1u));
        nm.rep_t = fm1_ms + NM_RATE_MS;
    }
    for (k = 0; k < 2u; k++)
        if ((s = panel_enc(EN_K1 + k)) != 0)
            nm_knob(k, s);
    enc_drop();                                        /* the other knobs do nothing here */
    if (oct & 2u)
        name_ok();
    else if (oct & 1u)
        name_close();                                  /* cancel: nothing written, back to the page */
}

/* the keys' map (ui_keys.c ka[]): the keypad and the arrows a job each (IDLE), the key whose letters are cycling ON */
static void nm_map(void)
{
    uint32_t i;
    ka_clear();
    for (i = 0; i < NP_N; i++)
        ka_set(NP_KEY[i], 0, ICON_NONE, nm.key == i + 1u ? KS_ON : KS_IDLE);
    ka_set(NM_LEFT, 0, ICON_X_LEFT, KS_IDLE);
    ka_set(NM_RIGHT, 0, ICON_X_RIGHT, KS_IDLE);
}
/* the key LEDs (ui_input.c key_leds): as the map; the key whose letters are cycling breathes (*br: the one to press
 * next, never a blink) */
static uint32_t name_leds(uint32_t *br, uint32_t *mid, uint32_t *glow)
{
    uint32_t lit, cyc = nm.key ? 1u << NP_KEY[nm.key - 1u] : 0u;
    nm_map();
    ka_leds(&lit, mid, glow);
    if (br)
        *br |= cyc;
    return lit & ~cyc;
}

/* ----------------------------------------------------------- drawing --- */
/* The header stays. The card band is the name field: a SURF card, "SAVE U07" / "NAME PROJECT A" and the length,
 * then 12 cells (M): the cursor an ACCENT box, the letter being cycled a THEME cell (INK), a space a DIM dot, an
 * empty name its placeholder in DIM. The panel: the keypad, 4 rows of 3 as the keys lie (each group its black
 * keys' row over its white keys' row, half a key to the right, the black keys' printed labels in their corner): ABC
 * the letters (M), 123 the digits; the cycling key THEME, the letter typed now boxed, the next ACCENT; SPACE's
 * bracket, the mode (both words, the one in use ACCENT), DELETE's tag. At the right the cursor's arrows over their
 * labels, MONO POLY. The footer: OCT+ / OCT-, then the knobs and the keys */
#define NM_CX(i) (12 + 18 * (int32_t)(i))              /* cell i: 18 x 22 at y 18 of the card */
static void nm_title(char *b)
{
    str_cpy(b, nm.kind == NK_USER_SAVE || nm.kind == NK_PROJ_SAVE ? "SAVE " : "NAME ", 8);
    if (nm.kind <= NK_USER_RENAME)
        up_slot_label(b + 5, nm.slot);
    else
        str_cpy(b + 5, nm.ph, 12);                     /* "PROJECT A" */
}
/* (the relayout) NAME keeps its own rows, not the pages' bands: the field 44 tall under the header, the keys, the
 * footer's two lines */
#define NM_FIELD_H 44
#define NM_PANEL_Y 74
#define NM_PANEL_H 128
#define NM_FOOT_Y 204
#define NM_FOOT_H 36
static void nm_draw_field(void)
{
    char b[24];
    uint32_t i, empty = nm.len == 0u;
    cv_begin(240, NM_FIELD_H, T_BG);
    cv_rrect(3, 0, 234, NM_FIELD_H, 4, T_SURF, T_BG);
    nm_title(b);
    cv_text_on(9, 2, &AF_S, b, T_MID, T_SURF);
    fmt_int(b, nm.len);
    str_cpy(b + str_len(b), "/12", 4);
    cv_text_r(231, 2, &AF_S, b, nm.len >= NM_LEN ? T_THEME : T_DIM, T_SURF);
    for (i = 0; i < NM_LEN; i++) {
        int32_t x = NM_CX(i);
        char c[2] = {empty ? nm.ph[i] : i < nm.len ? nm.s[i] : 0, 0};
        uint16_t bg = T_SURF, fg = empty ? T_DIM : T_TEXT;
        if (i == nm.cur && nm.key) {                   /* the letter being cycled */
            cv_rrect(x, 18, 18, 22, 3, T_THEME, T_SURF);
            bg = T_THEME;
            fg = T_INK;
        } else if (i == nm.cur) {                      /* the cursor: a box */
            cv_rrect(x, 18, 18, 22, 4, T_ACCENT, T_SURF);
            cv_rrect(x + 2, 20, 14, 18, 2, T_SURF, T_ACCENT);
        }
        if (!c[0] || (c[0] == ' ' && i >= nm.len)) {
            if (i != nm.cur)
                cv_rrect(x + 4, 37, 10, 2, 1, T_RAISE, T_SURF);   /* an empty cell */
        } else if (c[0] == ' ') {
            cv_rect(x + 8, 28, 2, 2, bg == T_THEME ? T_INK : T_DIM);   /* a space */
        } else {
            GFX_HOOK_ALIGN(x, 18, x + 18, 40, AL_HV, "name field letter in its cell");
            cv_text_in(x, 18 + CAP_IN(M, 22), 18, &AF_M, c, fg, bg);   /* its ink across, the capitals' band up and down */
        }
    }
    if (nm.cur >= NM_LEN)                              /* full, the cursor past the end: a bar */
        cv_rrect(NM_CX(NM_LEN) + 1, 18, 3, 22, 1, T_ACCENT, T_SURF);
    cv_blit(0, Y_LABEL);
}
#define NM_KW 60                                       /* a keypad key: 60 x 29, 64 apart; a black row 16 px over */
#define NM_KH 29
static void nm_key(uint32_t i)                         /* phone key i, where it lies */
{
    static const int32_t RY[4] = {0, 31, 67, 98};      /* (the groups 6 px apart) */
    uint32_t r = i < 9u ? i / 3u : 3u, c = i % 3u, blk = !(r & 1u);
    int32_t x = 2 + 64 * (int32_t)c + (blk ? 16 : 0), y = RY[r], w = NM_KW, h = NM_KH;
    int on = nm.key == i + 1u;
    uint16_t f = on ? T_THEME : T_SURF, ink = on ? T_INK : T_TEXT;
    cv_rrect(x, y, w, h, 3, f, T_BG);
    if (blk)                                           /* the printed label: OP1 .. OP3, OP6 PIT GLO */
        ka_micro(x + 8, y + 3, KA_PRINT[key_place(NP_KEY[i])], on ? T_INK : T_DIM);
    if (i < 9u && !nm.num) {                           /* the letters, the one typed boxed, the next ACCENT */
        const char *g = NM_ABC[i];
        int32_t n = (int32_t)str_len(g), j, gw = 0, sp = 4, xx, ty = y + 11;
        for (j = 0; j < n; j++) {
            char ch[2] = {g[j], 0};
            gw += text_w(&AF_M, ch);
        }
        if (gw + sp * (n - 1) > w - 8)                 /* (six marks: closer) */
            sp = (w - 8 - gw) / (n - 1);
        gw += sp * (n - 1);
        xx = x + (w - gw) / 2;
        for (j = 0; j < n; j++) {
            char ch[2] = {g[j], 0};
            int32_t cw = text_w(&AF_M, ch);
            uint16_t ci = ink, cb = f;
            if (on && j == (int32_t)nm.tap) {
                cv_rrect(xx - 2, ty - 3, cw + 4, AF_M_CAP_H + 6, 1, T_INK, f);
                ci = T_THEME, cb = T_INK;
            } else if (on && j == ((int32_t)nm.tap + 1) % n) {
                ci = T_ACCENT;
            }
            cv_text_on(xx, ty - AF_M_CAP_Y, &AF_M, ch, ci, cb);
            xx += cw + sp;
        }
    } else if (i < 9u || (i == NP_SPACE && nm.num)) {  /* 123: the digit */
        cv_text_in(x, y + CAP_IN(M, h), w, &AF_M, nm_group(i), ink, f);
    } else if (i == NP_SPACE) {
        ka_glyph(x + (w - 11) / 2, y + (h - 9) / 2, KA_IC_SPACE, ink);
    } else if (i == NP_MODE) {                         /* both words, the one in use ACCENT */
        int32_t wa = text_w(&AF_S, "ABC"), x0 = x + (w - 2 * wa - 9) / 2, ty = y + CAP_IN(S, h);
        cv_text_on(x0, ty, &AF_S, "ABC", nm.num ? T_DIM : T_ACCENT, f);
        cv_text_on(x0 + wa + 9, ty, &AF_S, "123", nm.num ? T_ACCENT : T_DIM, f);
    } else {
        ka_glyph(x + (w - 12) / 2, y + (h - 9) / 2, KA_IC_BKSP, ink);
    }
}
static void nm_draw_panel(void)
{
    uint32_t i;
    cv_begin(240, NM_PANEL_H, T_BG);
    cv_bg = T_BG;
    for (i = 0; i < NP_N; i++)
        nm_key(i);
    nm_map();                                          /* the cursor's arrows: MONO POLY, at the right */
    ka_micro(224, 1, "MONO", T_MID);
    ka_cell(211, 8, 27, 22, NM_LEFT);
    ka_micro(224, 34, "POLY", T_MID);
    ka_cell(211, 41, 27, 22, NM_RIGHT);
    cv_blit(0, NM_PANEL_Y);
}
static void nm_draw_foot(void)
{
    khint_t a[2], b[3];
    int ok = !transport_busy();
    a[0] = (khint_t){KC_OCTUP, nm.kind == NK_USER_SAVE || nm.kind == NK_PROJ_SAVE ? "SAVE" : "RENAME"};
    a[1] = (khint_t){KC_OCTDN, "CANCEL"};
    b[0] = (khint_t){KC_K1, "MOVE"};
    b[1] = (khint_t){KC_K2, "CHAR"};
    b[2] = (khint_t){KC_KEYS, "TYPE"};
    cv_begin(240, NM_FOOT_H, T_BG);
    cv_key_row(8, 232, 2, a, 2, ok ? 3u : 2u, T_BG);
    cv_key_row(8, 232, 21, b, 3, 7u, T_BG);
    cv_blit(0, NM_FOOT_Y);
}
static void name_draw(void)
{
    uint8_t st[7] = {nm.kind, nm.slot, nm.len, nm.cur, nm.num, nm.key, nm.tap};
    uint32_t sig = fnv(fnv(2166136261u, st, sizeof st), nm.s, sizeof nm.s) + ux.gen * 7919u +
                   (uint32_t)transport_busy() * 104729u;
    if (ui.force) {
        draw_frame();
        lcd_fill(0, Y_LABEL, 240, NM_PANEL_Y - Y_LABEL, T_BG);   /* (NAME's own rows: what lies between them) */
        lcd_fill(0, NM_PANEL_Y + NM_PANEL_H, 240, NM_FOOT_Y - NM_PANEL_Y - NM_PANEL_H, T_BG);
        nm.sig = ~sig;
    }
    draw_head();
    if (sig != nm.sig) {
        nm.sig = sig;
        nm_draw_field();
        nm_draw_panel();
        nm_draw_foot();
    }
    msg_tick();
    if (ui.bpm_t)
        ui.bpm_t--;
    ui.force = 0;
}
