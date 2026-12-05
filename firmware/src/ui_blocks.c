/* SPDX-License-Identifier: GPL-3.0-only
 * Skiff: STYLE BLOCKS' header, knob card and dialog (DESIGN.md, direction B). Included by ui_draw.c; draw_head,
 * draw_column and draw_confirm draw through them. */

/* the header: the transport left, the state right. Left: the play state (stop, play, the song's disc; counting in, play
 * in the accent) or, a track armed, the REC mark in its place (filled: the selected track; outlined: another); (the
 * owner's V11, research/07-firmware/design/header-position) four beat pips, the clock's beat (head_pips); the BPM (M,
 * the accent while it is being changed, its pen after the pips) and "BPM" (S) on its baseline. Along the bottom rows
 * the strip: where in what is playing, a song's or else the selected track's loop (head_strip). A message: (the
 * relayout) the whole line to the battery, the position and the BPM hidden (while the BPM turns: from HB_MSG_X or
 * past the BPM). Right: a layer's label (the octave and the battery give way); else the octave or the song
 * row (head_group, shortened or dropped when the title leaves no room before the BPM: #70) and the battery. No
 * metronome, no BPM LOCK mark (a turn says BPM LOCKED), no rolling digits. The selected track is
 * the footer's (its cushion before the engine). Redrawn when the beat, its flash or the strip's bar moves. */
#define HB_POS_X 22                                   /* the pips' pen, a message's */
#define HB_PIPS_W 34                                  /* the pips: 7 + 3 x 5, 3 px apart */
#define HB_BPM_X (HB_POS_X + 1 + HB_PIPS_W + 3)       /* the BPM's pen */
#define HB_MSG_X 106                                  /* a message while the BPM turns: from here, 130 px to the edge */
/* (Skiff phase 5) before the title, in the selected track's colour: on SONG, playing with SONG on, "SONG ON"; on a SEQ
 * page that edits the pattern, which one: the entry the track is on, the pattern's number, how many entries name it
 * when more than one ("C \xB7 06 \xB7 2x", the mockup's; b: 16 bytes); ((2.0, #44) on a chain: its entries, the
 * part's number: "A-B \xB7 02", the join sheet's). 0: nothing to say */
static int head_mark(char *b)
{
    const page_t *pg = cur_page();
    uint32_t k = song.sel % NTRK, id = trk_pat(k), e = bank_cur(k), n = 0, t, j, b0, b1;
    b[0] = 0;
    if (ui.home || pg->fam != FAM_SEQ)
        return 0;
    if (pg->graph == GR_SONG) {
        if (song.playing && lists.song) {          /* ((2.5, the user's 2B) BAR n OF N: where the song is) */
            uint32_t at, n = song_at(&t, &at);
            if (n) {
                str_cpy(b, "BAR ", 16);
                fmt_int(b + 4, (int32_t)(at / 192u) + 1);
                str_cpy(b + str_len(b), " OF ", 16u - str_len(b));
                fmt_int(b + str_len(b), (int32_t)((n + 191u) / 192u));
            } else
                str_cpy(b, lists.song == SONG_ONCE ? "SONG ONCE" : "SONG ON", 16);
        }
        return b[0] != 0;
    }
    if (id == PAT_NONE)
        return 0;
    if (e < NENT && ent_block(k, e, &b0, &b1)) {
        ent_name(b, b0);                         /* ("A-B · 05", (fork) "1ST-2ND · E") */
        str_cpy(b + str_len(b), "-", 16 - str_len(b));
        ent_name(b + str_len(b), b1);
        str_cpy(b + str_len(b), " \xB7 ", 16 - str_len(b));
        pat_num(b + str_len(b), id);
        return 1;
    }
    if (e < NENT) {
        ent_name(b, e);
        str_cpy(b + str_len(b), " \xB7 ", 16 - str_len(b));
    }
    pat_num(b + str_len(b), id);
    for (t = 0; t < NTRK; t++)
        for (j = 0; j < NENT; j++)
            n += lists.ent[t][j][0] == id + 1u;
    if (n > 1u) {
        str_cpy(b + str_len(b), " \xB7 ", 16 - str_len(b));
        fmt_int(b + str_len(b), (int32_t)n);
        str_cpy(b + str_len(b), "x", 16 - str_len(b));
    }
    return 1;
}
/* (2.2, YouTube) a mark that does not fit, shorter: its count goes ("B \xB7 02 \xB7 2x" -> "B \xB7 02"), then its
 * entry ("02"); 0 when nothing is left to take (it went before: some marks said nothing where they were long) */
static int head_mark_short(char *b)
{
    uint32_t n = str_len(b), i;
    if (b[0] == 'B' && b[1] == 'A' && b[2] == 'R' && b[3] == ' ') {                 /* (V11: the pips' room) SONG's "BAR 1 OF 8": "1 OF 8" */
        str_cpy(b, b + 4, 16);
        return 1;
    }
    if (n && b[n - 1u] == 'x') {
        for (i = n - 1u; i > 2u && b[i] != ' '; i--)
            ;
        if (i > 2u) {
            b[i - 2u] = 0;                             /* (" \xB7 " before the count) */
            return 1;
        }
    }
    for (i = 0; i + 2u < n; i++)
        if ((uint8_t)b[i + 1u] == 0xB7u && b[i] == ' ') {
            str_cpy(b, b + i + 3u, 16);                /* (the entry and its " \xB7 ") */
            return 1;
        }
    return 0;
}
/* the title at the header's right: SHIFT's map; ((the review's P5) MIDI LEARN, in the accent: a knob turned assigns,
 * it doesn't change the sound; (2.5) a FREE TAKE's picker; HOME: the project's name (pn); the page's */
static const char *head_title(const char *pn)
{
    return ui.shift ? "SHIFT" : ui.ml.on ? "LEARN" : fr.on ? "FREE TAKE" : ui.home ? pn : page_head();
}
/* ((fork) a problem holds the whole top bar (the owner: black on red was too loud; red words, a red rule): a refusal
 * (MSG_NO) its why in REC's red, the way out after it in the text's; MSG_WARN what was done, then what was not in red.
 * Always in S (the owner: M when it fit read as bold, its size said nothing) */
static void head_problem(const char *a, const char *b, uint32_t k)
{
    char w[48];
    int32_t gap, x, y;
    uint32_t sig;
    const aafont_t *f;
    kc_words(w, sizeof w, b, 1);
    gap = w[0] ? 12 : 0;
    f = &AF_S;
    sig = str_hash(str_hash(0x9B0Bu + k * 7u, a), w);
    if (!ui.force && sig == ui.head_sig)
        return;
    ui.head_sig = sig;
    cv_begin(240, H_HEAD, T_BG);
    y = HEAD_SY;
    GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
    x = cv_free_text(6, y, f, a, k == MSG_WARN ? T_TEXT : T_REC, T_BG, 228);
    if (w[0] && x + gap < 228) {
        GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
        cv_free_text(x + gap, y, f, w, k == MSG_WARN ? T_REC : T_TEXT, T_BG, 234 - x - gap);
    }
    cv_rect(0, H_HEAD - 2, 240, 2, T_REC);
    cv_blit(0, Y_HEAD);
}
static int head_nosample(void) { uint32_t c; return snd_missing(TSEL, &c) != 0; }
/* ((the review's P5, the user's pick) BPM LOCK OFF on HOME: SELECT turns the tempo there, the unusual state (LOCK ON is
 * the default, so it is the one marked, not ON) */
static int head_bpm_free(void) { return ui.home && !song.g[G_CLOCK] && !(ui_prefs & PREF_BPM_LOCK); }
/* (V11) the beat's first 16th, its flash: the clock's (internal or external), or the count-in's first quarter beat */
static int head_hit(void)
{
    if (seq_counting())
        return cin_pos < click_beat_len() / 4u;
    return song.playing && (clk_pos == CLK_START || clk_step % 4u == 0u);
}
/* (V11) four beat pips from x, the clock's beat (click_beat_now: the click's, the count-in's), never a track's step:
 * the bar's first wider and taller; filled up to the beat (TEXT), the rest DIM; a beat's first 16th its pip in the
 * accent, the downbeat's all four; stopped all DIM; counting in, filling in the accent */
static void head_pips(int32_t x, int32_t beat, int hit)
{
    int32_t i;
    for (i = 0; i < 4; i++) {
        int32_t w = i ? 5 : 7, h = i ? 8 : 12;
        uint16_t c = beat < 0 || i > beat ? T_DIM : seq_counting() ? T_ACCENT : T_TEXT;
        if (hit && (i == beat || beat == 0) && !seq_counting())
            c = T_ACCENT;
        cv_rect(x, (H_HEAD - h) / 2, w, h, c);
        x += w + 3;
    }
}
/* (V11) where the strip is: in 48ths of a beat (192 a bar), *pos in *len. A song playing: the song's (song_at, *k its
 * track: the notches are its entries' ends); else the selected track's loop, in real bars (its steps x its DIV), a
 * chain counted on (as NOTES: step_off), *k = NTRK. 0: no strip (stopped, or a loop of a bar or less) */
static uint32_t head_strip_at(uint32_t *pos, uint32_t *k)
{
    uint32_t all, off, u, len;
    if (!song.playing)
        return 0u;
    if (lists.song && (len = song_at(k, pos)) != 0u)
        return len;
    off = step_off(&all, 1);
    u = DIV_48[(uint32_t)TSEL->p[P_SDIV] % 10u];
    *k = NTRK;
    *pos = (off + seq_at(TSEL)) * u;
    len = all * u;
    return len > 192u ? len : 0u;
}
/* (2.5, the user's 2B; V11: the loop too, one meaning) the strip on the header's bottom rows: filled to the end of the
 * bar playing; a notch at each song entry's end, or at each bar's (every 2nd, 4th.. when a bar has under 6 px) */
static void head_strip(uint32_t pos, uint32_t len, uint32_t k)
{
    uint32_t e, x, j, f = (pos / 192u + 1u) * 192u, every = 1u;
    if (f > len) f = len;
    cv_rect(0, H_HEAD - 3, 240, 3, T_LINE);
    cv_rect(0, H_HEAD - 3, (int32_t)(240u * f / len), 3, T_THEME);
    if (k < NTRK) {
        for (e = 0; e + 1u < NENT; e++)
            if (ent_len48(k, e) && (x = 240u * ent_at48(k, e + 1u) / len) > 0u && x < 240u)
                cv_rect((int32_t)x - 1, H_HEAD - 3, 2, 3, T_BG);
        return;
    }
    while (240u * 192u * every / len < 6u)
        every *= 2u;
    for (j = 192u * every; j < len; j += 192u * every)
        cv_rect((int32_t)(240u * j / len) - 1, H_HEAD - 3, 2, 3, T_BG);
}
static void draw_head_blocks(void)
{
    uint32_t rec = (song.rec >> song.sel) & 1u ? 2u : song.rec != 0u, id, sig;
    int msg = ui.msg_t || ui.layer;
    char b[8], pn[16], mk[16];
    uint32_t s_k, s_at, s_n = head_strip_at(&s_at, &s_k);   /* (V11) the strip: the song's or the loop's */
    int32_t x, lx, beat = click_beat_now(), hit = head_hit();
    uint16_t ic;
    int mark = head_mark(mk);                        /* ((Skiff phase 5) SONG ON, the pattern edited) */
    project_cur_name(pn);                            /* (HOME's title) */
    fmt_int(b, song.g[G_BPM]);
    if (seq_counting())
        id = ICON_X_PLAY, ic = T_ACCENT;
    else if (rec)
        id = rec == 2u ? ICON_X_REC : ICON_X_REC_O, ic = T_REC;
    else
        id = song.playing ? ICON_X_PLAY : ICON_X_STOP, ic = song.playing ? T_THEME : T_MID;
    if (ui.msg_t && ui.msg_k != MSG_NOTE) {           /* ((fork) a refusal: the whole bar, ui.c ui_no) */
        head_problem(ui.msg, ui.msg2, ui.msg_k);
        return;
    }
    if (SKIFF_TL && !ui.msg_t && tli_why()) {        /* ((fork) something can't be done, as long as it can't (INSERT
                                                      * blocked): the whole bar says why till it can; a message comes
                                                      * over it, then it is back */
        head_problem(tli_why(), "", MSG_NO);
        return;
    }
    sig = str_hash(id * 31u + ic + (uint32_t)(beat + 2) * 0x101u + (uint32_t)hit * 0x55u, b) + (ui.msg_t ? str_hash(7u, ui.msg) : ui.layer * 7919u +
          (uint32_t)layer_locked() * 3u + (ui.layer == LAYER_PERF ? launch_mode() * 131u : 0u)) + (ui.bpm_t != 0) * 31u +
          (uint32_t)(song.octave + 8) * 11u +
          (uint32_t)batt_shown() * 7777u + 0xB10C5u +
          str_hash(9u + (uint32_t)ui.home, head_title(pn)) +   /* (the title) */
          (mark ? str_hash(3u + song.sel, mk) : 0u) + project_mark() * 104729u +
          (uint32_t)ui.clk_wait * 0x51u + (uint32_t)head_bpm_free() * 0x9E37u + (uint32_t)song.g[G_CLOCK] * 0x3Bu + (uint32_t)head_nosample() * 0x2E5u +
          (s_n ? s_n * 31u + s_at / 192u * 7919u + s_k : 0u);   /* (the strip moves a bar at a time) */
    ui.roll_bpm = song.g[G_BPM];                      /* (no rolling digits: none left to finish in another style) */
    ui.roll[ROLL_BPM].from[0] = 0;
    if (!ui.force && sig == ui.head_sig)
        return;
    ui.head_sig = sig;
    cv_begin(240, H_HEAD, T_BG);
    cv_icon_mid(4, H_HEAD / 2, 16, id, ic, T_BG);
    if (ui.msg_t && !ui.bpm_t) {                      /* ((the relayout) a message: the whole line from the play state
                                                       * to the battery, the position and the BPM hidden while it shows */
        draw_battery(HEAD_BAT_X);
        head_msg(HB_POS_X, HEAD_BAT_X - 6 - HB_POS_X);
        goto strip;
    }
    head_pips(HB_POS_X + 1, beat, hit);
    GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
    if (ui.clk_wait)                                  /* ((the review's P5) PLAY found no pulses: WAIT in the BPM's
                                                       * place, so the red "USB" after it reads as what it waits for,
                                                       * not as the tempo's unit */
        str_cpy(b, "WAIT", sizeof b);
    x = cv_text(HB_BPM_X, HEAD_MY, &AF_M, b, ui.clk_wait ? T_REC : ui.bpm_t ? T_ACCENT : T_THEME);
    GFX_HOOK_ALIGN(0, 0, 0, HEAD_MY + AF_M.asc, AL_B, "BPM on its value's baseline");
    x = cv_text(x + 3, HEAD_MY + AF_M.asc - AF_S.asc, &AF_S, song.g[G_CLOCK] ? (song.g[G_CLOCK] == 1 ? "USB" : "TRS") :
                "BPM", ui.clk_wait ? T_REC : T_MID);  /* ((fork) the clock it follows; red: PLAY found no pulses */
    if (head_bpm_free())                              /* ((the review's P5) BPM LOCK OFF on HOME: the knob after it, */
        x += 2 + cv_icon_mid(x + 2, H_HEAD / 2, 16, ICON_X_KNOB, T_MID, T_BG);   /* SELECT turns the tempo */
    lx = x;                                            /* (where the transport's half ends) */
    if (msg && !ui.msg_t) {                           /* a layer: its title at the right, as the mockup's PERFORM BAR, */
        char h[24];                                    /* in words ([GLO] SET: GLO SET); PERFORM: when a switch comes */
        if (ui.layer == LAYER_PERF) {                  /* in (LAUNCH); locked: the lock before it */
            str_cpy(h, "PERFORM ", sizeof h);
            str_cpy(h + 8, LAUNCH_NAME[launch_mode()], sizeof h - 8u);
        } else {
            kc_words(h, sizeof h, layer_head(), 0);
            if (layer_locked() && ui.layer != LAYER_FX) {   /* ((Skiff U2) locked: says so, as FX LATCH does; its
                                                             * button closes it, the footer says DONE) */
                char *sp = h;
                while (*sp && *sp != ' ')
                    sp++;
                str_cpy(sp, " LOCKED", sizeof h - (uint32_t)(sp - h));
            }
        }
        GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
        x = cv_text_r(234, HEAD_SY, &AF_S, h, layer_locked() ? T_THEME : T_MID, T_BG);
        if (layer_locked())
            cv_icon_mid(x - 18, H_HEAD / 2, 16, ICON_X_LOCK, T_THEME, T_BG);
    } else if (msg) {
        x = x + 9 > HB_MSG_X ? x + 9 : HB_MSG_X;
        head_msg(x, 236 - x);
    } else {                                           /* the page's title at the right, as the mockup's (HOME: the */
        int32_t r = HEAD_BAT_X - 4;                     /* project's name); the battery after it, at every level (#5), */
        char h[16];                                     /* the octave or the song row before it while they matter */
        draw_battery(HEAD_BAT_X);
        text_fit(h, sizeof h, head_title(pn), &AF_S, r - (lx + 8) - (project_mark() ? 22 : 0) -
                 (head_nosample() ? 22 : 0));   /* ((U5) SHIFT's map; V11: a long name cut, never on the BPM's knob) */
        x = r;
        if (h[0]) {
            GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
            x = cv_text_r(r, HEAD_SY, &AF_S, h, ui.ml.on && !ui.shift ? T_ACCENT : T_MID, T_BG) - 8;
        }
        if ((id = project_mark()) != 0u) {            /* ((Skiff U3, A2) the project: its letter in a box before the
                                                        * title, a dot on its corner while it changed since saved or
                                                        * loaded) */
            char pl[2] = {(char)(id & 0xFFu), 0};
            x -= 14;
            cv_frame(x, (H_HEAD - 15) / 2, 14, 15, id >> 9 ? T_REC : T_MID);   /* ((fork) red: RAM only */
            GFX_HOOK_ALIGN(x, 0, x + 14, H_HEAD, AL_HV, "header project letter in its box");
            cv_text_in(x, HEAD_SY, 14, &AF_S, pl, T_TEXT, T_BG);
            if (id & 0x100u)                           /* ((the review's B1) changed: bit 8 alone, not RAM-only's 9) */
                cv_rect(x + 11, (H_HEAD - 15) / 2 - 2, 5, 5, id >> 9 ? T_REC : T_THEME);
            x -= 8;
        }
        if (head_nosample()) {                         /* ((fork) the selected track plays a sine: its sample is gone */
            x -= 16;
            cv_icon_mid(x, H_HEAD / 2, 16, ICON_X_NOFILE, T_REC, T_BG);
            x -= 6;
        }
        while (mark && x - text_w(&AF_S, mk) - (song.octave ? text_w(&AF_S, "OCT") + 4 + text_w(&AF_M, "+3") + 8 : 0) <
               lx + 8)
            mark = head_mark_short(mk);                 /* ((2.2) shorter, not gone) */
        if (mark) {                                     /* ((Skiff phase 5) where it fits) */
            GFX_HOOK_ALIGN(0, 0, 0, H_HEAD, AL_V, "header text on its middle");
            x = cv_text_r(x, HEAD_SY, &AF_S, mk, T_TRK(song.sel), T_BG) - 8;
        }
        if (song.octave)
            head_group(x, lx + 8);                     /* (#70) stay clear of the BPM */
    }
strip:
    if (s_n)
        head_strip(s_at, s_n, s_k);
    cv_blit(0, Y_HEAD);
}

/* the knob card: a tile per knob: the label (S; M on MENU > LARGE's list pages where it fits) top left; the value big in V (M, then S,
 * where V lacks a glyph or the value is too wide) and its unit (S) set to the tile's right edge, both on one baseline;
 * the gauge a 3 px bar of the track's colour along the bottom edge, nothing under it. The knob just turned: the whole
 * tile the accent, all on it INK. A value MOTION drives: the motion icon right on the label's row (a label that leaves
 * no room for it: the label in the theme colour); the parameters' own icons are left out, the value says it, but a
 * track's cushion stays (GLO's LEVEL cards: the card is that track's, its gauge that track's colour). Values snap
 * (draw_column): no rolling digits, as on MENU > LARGE's tall cards. */
#define BK_L 4                                        /* the ink's margins in the tile: left, right */
#define BK_R 3
#define BK_LY 3                                       /* the label's line: S capitals rows 7..13 */
#define BK_BASE 34                                    /* the value's and the unit's baseline: V capitals rows 20..33 */
#define BK_GAP 3                                      /* the value's ink to the unit's */
#define BK_GH 3                                       /* the gauge: the tile's last 3 rows */

/* ((the relayout) the review's P7) a card's label too wide for its tile: its short name, one per word, the same on
 * every card (menus, messages and the header keep the full one); 0: none (the label is ellipsised, the lint says so) */
static const char *const CARD_SHORT[][2] = {
    {"VELOCITY", "VELO"}, {"FEEDBACK", "FDBK"}, {"PRIORITY", "PRIO"}, {"QUANTIZE", "QUANT"}, {"POLARITY", "POLAR"},
    {"ENV SYNC", "ENV SYN"}, {"KEY SYNC", "KEY SYN"}, {"COUNT-IN", "CNT-IN"}, {"CLICK LVL", "CLK LVL"},
    {"ALGORITHM", "ALGO"},
};
static const char *card_short(const char *label)
{
    uint32_t i;
    for (i = 0; i < sizeof CARD_SHORT / sizeof CARD_SHORT[0]; i++)
        if (str_eq(label, CARD_SHORT[i][0]))
            return CARD_SHORT[i][1];
    return 0;
}

/* ((the review's P4, as the user asked) one face for every card's value: M, as every value of every knob fits it (S
 * only for one that would not: the lint reports a value cut). The big V face set a few values large, most in M, so
 * a card's size said nothing and turning a knob could change it */
static void draw_column_blocks(uint32_t c, const char *label, const char *val, const char *unit, uint16_t vc,
                               int32_t ratio, uint32_t icon, int hot, int mot, int32_t kid)
{
    uint16_t fill = hot ? T_ACCENT : T_SURF;
    uint32_t tk = icon - ICON_TRK < NTRK ? icon - ICON_TRK : song.sel;   /* whose card: a cushion's track, else the selected */
    int32_t room = COL_W - BK_L - BK_R;
    cv_begin(COL_W, COL_H, T_BG);
    if (!label[0] && !val[0] && kid < 0) {           /* ((the review's P14, the user's pick A) no knob here: the tile,
                                                      * quieter (halfway to BG), so it reads as an empty slot */
        cv_rect(0, 0, COL_W, COL_H, ux_mix(T_SURF, T_BG, 50));
        cv_blit((uint32_t)CARD_X(c), Y_LABEL);
        return;
    }
    cv_rect(0, 0, COL_W, COL_H, fill);
    if (label[0]) {
        const aafont_t *lf = &AF_S;
        int32_t ly = BK_LY, cy = ly + (lf == &AF_M ? AF_M_CAP_Y : AF_S_CAP_Y);
        int32_t ch = lf == &AF_M ? AF_M_CAP_H : AF_S_CAP_H, lx = BK_L, lw = room;
        uint16_t lc = hot ? T_INK : T_MID;
        if (icon - ICON_TRK < NTRK) {                 /* the track's cushion before the label (DIM: the track silent) */
            GFX_HOOK_ALIGN(0, cy, 0, cy + ch, AL_V, "card icon on its label's line");
            lx += cv_icon_in(BK_L, cy, 0, ch, ICON_CELL, icon, vc == T_DIM ? T_DIM : hot ? T_ACCENT : T_THEME, fill) + ICON_GAP;
            lw -= lx - BK_L;
        }
        if (mot && FELUCCA_ICONS && text_w(lf, label) + ICON_GAP + ICON_CELL <= lw) {
            GFX_HOOK_ALIGN(0, cy, 0, cy + ch, AL_V, "card icon on its label's line");
            cv_icon_in(COL_W - BK_R - ICON_CELL, cy, 0, ch, ICON_CELL, ICON_X_MOTION, hot ? T_INK : T_THEME, fill);
            lw -= ICON_GAP + ICON_CELL;
        } else if (mot && !hot) {
            lc = T_THEME;
        }
        if (text_w(lf, label) > lw && card_short(label))
            label = card_short(label);
        cv_text_fit(lx, ly, lf, label, lc, fill, lw);
    }
    if (kid >= 0) {                                   /* "[OCT+]": the keycap on the value's band (on the hot tile
                                                       * inverted: INK, its word the tile's) */
        int32_t kb[4];                                /* ((Skiff) a word, as the mockup writes keys: the value's, in M */
        const char *kl = KC[(uint32_t)kid < KC_COUNT ? (uint32_t)kid : 0u].label;   /* on its baseline) */
        text_ink(&AF_M, kl, kb);
        cv_text_on(BK_L - kb[0], BK_BASE - AF_M.asc, &AF_M, kl, hot ? T_INK : vc == T_ACCENT || vc == T_DIM ? vc : T_THEME,
                   fill);
    } else if (val[0]) {
        const aafont_t *vf = &AF_M;
        int32_t ub[4] = {0, 0, 0, 0}, vb[4], vr = room;
        if (unit[0]) {
            text_ink(&AF_S, unit, ub);
            vr -= ub[2] - ub[0] + BK_GAP;
        }
        if (ink_w(vf, val) > vr)
            vf = &AF_S;
        text_ink(vf, val, vb);
        if (vf == &AF_S && vb[2] - vb[0] > vr)        /* (a value always fits: the lint reports one cut) */
            cv_text_fit(BK_L, BK_BASE - vf->asc, vf, val, hot ? T_INK : vc, fill, vr);
        else
            cv_text_on(BK_L - vb[0], BK_BASE - vf->asc, vf, val, hot ? T_INK : vc, fill);
        if (unit[0]) {
            GFX_HOOK_ALIGN(0, 0, 0, BK_BASE, AL_B, "card unit on its value's baseline");
            cv_text_on(COL_W - BK_R - ub[2], BK_BASE - AF_S.asc, &AF_S, unit, hot ? T_INK : T_MID, fill);
        }
    }
    if (ratio >= 0) {
        int bi = ratio >= RATIO_BI;                  /* ((the review's P3) bipolar: from a centre tick, 500 its 0 */
        int32_t r = bi ? ratio - RATIO_BI : ratio;
        if (hot) {                                   /* ((the review's B2) the hot tile: an INK gauge on its foot read as a
                                                      * notch cut out of it: inside the tile, 2 px, clear of its edges, */
            int32_t gw = COL_W - BK_L - BK_R, gx = r * gw / 1000, gc = gw / 2;   /* its track shown, so it reads as a
                                                                                 * gauge, low, so not as an underline) */
            cv_rect(BK_L, COL_H - 4, gw, 2, ux_mix(T_ACCENT, T_INK, 30));
            if (bi) {
                cv_rect(BK_L + (gx < gc ? gx : gc), COL_H - 4, gx < gc ? gc - gx : gx - gc, 2, T_INK);
                cv_rect(BK_L + gc, COL_H - 6, 1, 4, T_INK);
            } else
                cv_rect(BK_L, COL_H - 4, gx < 2 ? 2 : gx, 2, T_INK);
        } else {
            int32_t fx = r * COL_W / 1000, xc = COL_W / 2;
            uint16_t gc = vc == T_DIM ? T_DIM : T_TRK(tk);
            if (bi) {
                cv_rect(fx < xc ? fx : xc, COL_H - BK_GH, fx < xc ? xc - fx : fx - xc, BK_GH, gc);
                cv_rect(xc, COL_H - BK_GH - 2, 1, BK_GH + 2, T_MID);
            } else
                cv_rect(0, COL_H - BK_GH, fx < 3 ? 3 : fx, BK_GH, gc);
        }
    }
    if (card_warn) {                                  /* ((fork) VR_WARN: outlined in REC's red, 2 px) */
        cv_frame(0, 0, COL_W, COL_H, T_REC);
        cv_frame(1, 1, COL_W - 2, COL_H - 2, T_REC);
    }
    cv_blit((uint32_t)CARD_X(c), Y_LABEL);
}

/* the OCT- / OCT+ dialog (ui_draw.c draw_confirm draws through it): a SURF tile on the cleared page; the question (M,
 * S where M is too wide); what it is about (S, MID: its name, or a sequence's steps and notes); whether SAVE held
 * undoes it (else, in REC's colour, that it can't be undone); CANCEL filled, the look of the safe choice, and the
 * action outlined in REC's colour, each over its key (OCT- cancels, OCT+ does it: ui_input.c) */
#define BD_X 8                                        /* the tile: x 8..231 ((the relayout v3) wider: its lines fit) */
#define BD_Y (H_HEAD + (240 - H_HEAD - BD_H) / 2)
#define BD_W 224
#define BD_H 141
#define BD_BY 80                                      /* the buttons: 96 x 29, their keys under them */
#define BD_BW 96
#define BD_BH 29
static void confirm_text(char *a, char *b);            /* (ui_draw.c) */
static void draw_frame(void);
static void draw_columns(void);
static void draw_foot(void);
/* the page under the dialog, as the B mockup's: drawn again with every colour 70 % of the way to BG (the header stays
 * itself: REC shows over a dialog); the lint takes it as a fill, a backdrop never read */
static void confirm_backdrop(void)
{
    __typeof__(ux) keep = ux;
    uint16_t *c[] = {&ux.surf, &ux.text, &ux.theme, &ux.accent, &ux.mid, &ux.dim, &ux.line, &ux.sel, &ux.tint, &ux.ink,
                     &ux.rec, &ux.raise, &ux.key, &ux.lane, &ux.grid};
    uint32_t i;
    for (i = 0; i < sizeof c / sizeof c[0]; i++)
        *c[i] = ux_mix(*c[i], ux.bg, 70);
    for (i = 0; i < UI_NTRK; i++)                     /* (every track's colour) */
        ux.trk[i] = ux_mix(ux.trk[i], ux.bg, 70);
    ux.gen++;                                         /* (the text ramps: the dimmed ones) */
    draw_frame();
    draw_columns();
    draw_graph();
    lcd_fill(0, foot_y(), 240, foot_h(), T_BG);       /* ((the relayout) the review's B6: no page hints under the
                                                       * dialog, its keys are its own) */
    ui.foot_sig = 0;
    ux = keep;
    GFX_HOOK_BACKDROP(0, H_HEAD, 240, 240 - H_HEAD);
}
static void draw_confirm_blocks(void)
{
    static const char *const VERB[CF_COUNT] = {     /* by ui.confirm (ui.c CF_*) */
        [CF_CLEAR_SEQ] = "CLEAR", [CF_OVR_PROJ] = "OVERWRITE", [CF_OVR_USER] = "OVERWRITE",
        [CF_INIT_SOUND] = "RESET",   /* ((P10, the owner's yes) */
        [CF_CLEAR_MOTION] = "CLEAR", [CF_ERASE_USER] = "DELETE",   /* ((the review's P10) as a project's */
        [CF_ERASE_BANK] = "DELETE", [CF_CLEAR_ENTRY] = "CLEAR", [CF_LOAD_PROJ] = "LOAD",
        [CF_STORE_SCENE] = "OVERWRITE", [CF_RESET_SET] = "RESET",
        [CF_ERASE_PROJ] = "DELETE", [CF_NEW_PROJ] = "NEW", [CF_EMPTY_BANK] = "CLEAR", [CF_CLEAR_UNUSED] = "DELETE",
        [CF_CLEAR_SONG] = "CLEAR", [CF_CLEAR_TRKS] = "CLEAR"};   /* ((2.5, 3A) SAVE > PROJECT's KNOB 3) */
    static const uint8_t KEY[2] = {KC_OCTDN, KC_OCTUP};
    char a[24], b[40];
    const aafont_t *tf = &AF_M;
    uint32_t k = ui.confirm, i;
    /* ((the review's P10) one template: the question (VERB OBJECT?), what goes or stays (MID, up to 3 rows), then always
     * whether it can be undone: "hold SAVE: undo" (MID) or "can't be undone" (REC's red), as it is */
    char l[4][40];
    uint32_t rows = 0, r;
    int undoable = k == CF_CLEAR_SEQ || k == CF_INIT_SOUND || k == CF_CLEAR_MOTION || k == CF_CLEAR_SONG ||
                   k == CF_CLEAR_ENTRY;               /* (CLEAR TRACKS: its undo cleared, tracks_wipe; ENTRY: lists_undo,
                                                       * not when its pattern goes with it) */
    const char *hint;
    confirm_text(a, b);
    if (k == CF_CLEAR_SEQ && !b[0]) {                 /* what goes: the steps, the notes among them */
        const track_t *t = &trk[ui.confirm_trk % NTRK];
        uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 0u, n = 0;
        for (i = 0; i < len && i < NSTEP; i++)
            n += (uint32_t)step_on(&t->step[i]);
        say_count(b, sizeof b, len, " STEP");
        say_count(b, sizeof b, n, " NOTE");
        lower_words(b);                               /* ("16 steps, 9 notes"; a name keeps its capitals) */
    }
    if (k == CF_CLEAR_ENTRY) {                        /* (Skiff phase 5) SONG: the pattern's fate, who uses it, the
                                                       * track that goes empty */
        char e3[3][32];
        int gone;
        uint32_t n = song_clear_text(ui.confirm_trk, e3, &gone);
        for (r = 0; r < n && r < 3u; r++)
            str_cpy(l[rows++], e3[r], sizeof l[0]);
        undoable = !gone;
    } else {
        char *p = b, *q;                              /* b: a row, or two split at '|' */
        while (*p && rows < 3u) {
            for (q = p; *q && *q != '|'; q++)
                ;
            str_cpy(l[rows], p, (uint32_t)(q - p) + 1u < sizeof l[0] ? (uint32_t)(q - p) + 1u : sizeof l[0]);
            rows++;
            p = *q ? q + 1 : q;
        }
    }
    hint = undoable ? "hold SAVE: undo" : "can't be undone";
    confirm_backdrop();
    ui.head_sig = ~0u;
    cv_begin(BD_W, BD_H, T_SURF);
    if (text_w(tf, a) > BD_W - 16)
        tf = &AF_S;
    GFX_HOOK_ALIGN(0, 0, BD_W, 0, AL_H, "dialog question centred");
    cv_text_in(0, (rows >= 3u ? 24 : 30) - tf->asc, BD_W, tf, a, T_TEXT, T_SURF);
    {                                                 /* the rows, then the undo line, centred between the question
                                                       * and the buttons, 14 apart (4 rows: 12, the question higher) */
        static const uint8_t ROW_Y[4][4] = {{57, 0, 0, 0}, {50, 64, 0, 0}, {44, 58, 72, 0}, {40, 52, 64, 76}};
        uint32_t n = rows + 1u;
        for (r = 0; r < n; r++) {
            int32_t y = ROW_Y[n - 1u][r] - AF_S.asc;
            if (r < rows) {
                char f[40];
                text_fit(f, sizeof f, l[r], &AF_S, BD_W - 16);   /* (a name: free text) */
                GFX_HOOK_ALIGN(0, 0, BD_W, 0, AL_H, "dialog detail centred");
                cv_text_flags(ink_in(&AF_S, f, BD_W), y, &AF_S, f, T_MID, T_SURF, 8u | (f[str_len(f) - 1u] == ELLIPSIS));
            } else {                                  /* (centred as the header centres a message: head_hint_w) */
                cv_free_hint(HALF_UP(BD_W - head_hint_w(hint, BD_W)), y, hint, undoable ? T_MID : T_REC, T_SURF, BD_W);
            }
        }
    }
    for (i = 0; i < 2u; i++) {                        /* CANCEL (OCT-), the action (OCT+) */
        int32_t x = i ? BD_W - 12 - BD_BW : 12;
        const char *w = i ? VERB[k < CF_COUNT && VERB[k] ? k : CF_CLEAR_SEQ] : "CANCEL";
        const aafont_t *wf = text_w(&AF_M, w) <= BD_BW - 8 ? &AF_M : &AF_S;
        if (i)
            cv_frame(x, BD_BY, BD_BW, BD_BH, T_REC);
        else
            cv_rect(x, BD_BY, BD_BW, BD_BH, T_TEXT);
        GFX_HOOK_ALIGN(x, BD_BY, x + BD_BW, BD_BY + BD_BH, AL_HV, "dialog button word");
        cv_text_in(x, BD_BY + (wf == &AF_M ? CAP_IN(M, BD_BH) : CAP_IN(S, BD_BH)), BD_BW, wf, w, i ? T_REC : T_INK,
                   i ? T_SURF : T_TEXT);
        GFX_HOOK_ALIGN(x, 0, x + BD_BW, 0, AL_H, "dialog key under its button");
        cv_keycap(x + ink_in(&AF_S, KC[KEY[i]].label, BD_BW), BD_BY + BD_BH + 3, KEY[i], T_KEY, T_INK, T_SURF);   /* (its
                                                       * ink centred) */
    }
    cv_blit(BD_X, BD_Y);
}
