/* SPDX-License-Identifier: GPL-3.0-only
 * Skiff: HOME's panel, the tracks at a glance (DESIGN.md rule 10). Included by ui_graph.c (draw_graph). ((Skiff U3, N1)
 * all six: the selected one at today's size, the others compact; phase 6 showed four with a scroll bar)
 * A lane per track: its number (never the colour alone), its sound's name over its engine's, and the bar its sequencer
 * is in: 16 cells in fours, a note or a hit filled in the track's colour, a tie half filled; the step playing marked.
 * STYLE BLOCKS (direction B): each lane a tile on BG, the number big in the track's colour, an empty step a block of
 * LINE, the step playing a line before its cell; the selected track a band of its colour, all on it INK (its empty
 * steps the colour half way to INK). Else in the panel: the number on its cushion, an empty step a stub, the step
 * playing a bar under its cell, the selected track a RAISE row. A muted track's cells DIM. HOME tapped on HOME shows
 * the scope instead (ui.home_scope). Redrawn only when what it shows changes (home_sig), not every other frame. */
#define HL_H 26                                       /* a lane (the relayout): six of them and HL_GAP between fill the panel */
#define HL_GAP 2
#define HL_NUM_X 9                                    /* the number's ink (BLOCKS), the cushion's cell */
#define HL_NAME_X 28                                  /* the sound's name (M) over its engine's (S), to the steps */
#define HL_NAME_CY 5                                  /* their capitals' tops in the lane: 5..11, 15..21 */
#define HL_ENG_CY 15
#define HL_STEP_X 100                                 /* the 16 cells: 6 px, 2 between, 2 more between the fours */
#define HL_CELL_W 6
#define HL_CELL_H 18
static void sound_name(const track_t *t, char *b);   /* (ui_draw.c) */
static int32_t hl_cell_x(uint32_t i) { return HL_STEP_X + (int32_t)i * (HL_CELL_W + 2) + (int32_t)(i / 4u) * 2; }

/* the bar track k shows: the one its sequencer is in (from its first step), and how many of its cells exist */
static uint32_t hl_bar(const track_t *t, uint32_t *n)
{
    uint32_t len = t->p[P_SLEN] > 0 ? (uint32_t)t->p[P_SLEN] : 16u, first = (t->seq_idx % len) / 16u * 16u;
    *n = len - first > 16u ? 16u : len - first;
    return first;
}

/* what the overview shows: a change of it redraws the panel (draw_graph's signature) */
static uint32_t home_sig(void)
{
    uint32_t h = 2166136261u ^ song.sel * 7919u ^ (uint32_t)song.playing * 104729u ^ ux.gen * 131u, k, i, n;
    for (k = 0; k < NTRK; k++) {
        const track_t *t = &trk[k];
        const step_t *s = t->step;
        uint32_t first = hl_bar(t, &n);
        h = (h ^ (first + 977u * n + 7u * (uint32_t)t->p[P_MUTE] + 31u * t->eng_req + 257u * t->preset + 65537u * t->user +
                  (uint32_t)midi_mark(k) * 0x40000000u + ((song.rec >> k) & 1u) * 0x10000000u + (snd_missing(t, &i) ? 0x20000000u : 0u))) * 16777619u;
        if (song.playing)
            h = (h ^ (t->seq_idx + 1u)) * 16777619u;
        for (i = 0; i < n; i++)
            h = (h ^ (s[first + i].n | (uint32_t)s[first + i].hit << 8 | (uint32_t)s[first + i].time << 16)) * 16777619u;
    }
    return h;
}

/* (Skiff U3, the review's N1; design/mock_u3.py, the user's pick A) every track at once: the selected one's lane as
 * before (HL_H, its name over its engine's), the others compact (HL_C_H: the number in M, the name in S, the cells
 * HL_C_CELL_H); where all fit at today's size (four tracks) all as before */
#define HL_C_H 18
#define HL_C_CELL_H 12
static void graph_tracks(void)
{
    uint32_t k, i, n;
    int six = (int32_t)NTRK * (HL_H + HL_GAP) - HL_GAP > (int32_t)graph_h();
    int32_t y = six ? ((int32_t)graph_h() - (HL_H + ((int32_t)NTRK - 1) * (HL_C_H + 3))) / 2 :
              ((int32_t)graph_h() - (int32_t)NTRK * (HL_H + HL_GAP) + HL_GAP) / 2;
    cv_rect(0, 0, 240, (int32_t)graph_h(), T_BG);      /* (over the panel: the lanes are its tiles) */
    for (k = 0; k < NTRK; k++) {
        const track_t *t = &trk[k];
        const step_t *s = t->step;
        uint32_t first = hl_bar(t, &n), play = t->seq_idx % 16u;
        int sel = k == song.sel, muted = t->p[P_MUTE] != 0, big = sel || !six;
        int32_t h = big ? HL_H : HL_C_H, ch = big ? HL_CELL_H : HL_C_CELL_H, b[4];
        int ib = sel;                                 /* (the selected lane a band, INK on it) */
        uint16_t col = muted ? T_DIM : T_TRK(k), lane = sel ? col : T_SURF;
        uint16_t ink = ib ? T_INK : T_TEXT, on = ib ? T_INK : col, off = ib ? ux_mix(col, T_INK, 55) : T_LINE;
        char name[20], d[2] = {(char)('1' + k), 0};
        int nos;
        cv_rect(3, y, 234, h, lane);
        text_ink(big ? &AF_V : &AF_M, d, b);             /* the number itself: the colour on SURF, INK on the band */
        if ((song.rec >> k) & 1u) {                   /* ((the review's P5, the user's pick) armed: the REC circle in
                                                       * the number's place, centred on it (filled: recording, playing;
                                                       * outlined: armed, stopped), so you see which track records */
            uint32_t rid = song.playing ? ICON_X_REC : ICON_X_REC_O, rs = 16u;   /* (no 12 px REC) */
            int32_t ib4[4];
            icon_ink(rs, rid, ib4);
            cv_icon_in(HL_NUM_X + (b[2] - b[0]) / 2 - (ib4[0] + ib4[2]) / 2, y, 0, h, rs, rid, ib ? T_INK : T_REC, lane);   /* (on the band INK, as the rest) */
        } else {
            GFX_HOOK_ALIGN(0, y, 0, y + h, AL_V, "home lane number on its middle");
            cv_text_on(HL_NUM_X - b[0], y + (big ? CAP_IN(V, HL_H) : CAP_IN(M, HL_C_H)), big ? &AF_V : &AF_M, d,
                       ib ? T_INK : col, lane);
        }
        if (midi_mark(k))                             /* ((Skiff U4, F4) MIDI IN playing it: a mark after the number) */
            cv_rect(HL_NUM_X + (big ? 14 : 10), y + h / 2 - 2, 4, 4, ib ? T_INK : T_THEME);
        sound_name(t, name);
        nos = snd_missing(t, &i) != 0;                /* ((fork) its sample gone, a sine plays: said where it is */
        if (big) {
            cv_free_text(HL_NAME_X, y + HL_NAME_CY - AF_M_CAP_Y, &AF_M, name[0] ? name : "--", muted && !sel ? T_DIM : ink,
                         lane, HL_STEP_X - 4 - HL_NAME_X);
            cv_free_text(HL_NAME_X, y + HL_ENG_CY - AF_S_CAP_Y, &AF_S, nos ? "NO SAMPLE" : ENGINES[t->eng_req % NENGINES]->name,
                         ib ? T_INK : nos ? T_REC : T_MID, lane, HL_STEP_X - 4 - HL_NAME_X);
        } else {
            GFX_HOOK_ALIGN(0, y, 0, y + h, AL_V, "home compact lane name on its middle");
            cv_free_text(HL_NAME_X, y + CAP_IN(S, HL_C_H), &AF_S, nos ? "NO SAMPLE" : name[0] ? name : "--",
                         nos ? T_REC : muted ? T_DIM : T_TEXT, lane, HL_STEP_X - 4 - HL_NAME_X);
        }
        for (i = 0; i < n; i++) {                     /* (past the track's length: nothing) */
            const step_t *st = &s[first + i];
            int32_t x = hl_cell_x(i), cy = y + (h - ch) / 2;
            if (step_on(st) || st->hit) {
                cv_rect(x, cy, HL_CELL_W, ch, on);
            } else {
                cv_rect(x, cy, HL_CELL_W, ch, off);
                if (step_tie(st))               /* a tie: the note held on, half the cell */
                    cv_rect(x, cy + ch / 4, HL_CELL_W, ch / 2, on);
            }
            if (song.playing && i == play && t->seq_idx / 16u * 16u == first)   /* the step playing: a line before it */
                cv_rect(x - 2, y + 2, 1, h - 4, sel ? T_INK : T_TEXT);
        }
        y += h + (six ? 3 : HL_GAP);
    }
}
