/* SPDX-License-Identifier: GPL-3.0-only */
/* (fork, model C stage 2) SEQ > SONG's bar ranges (firmware/src/song_tl.c) on the composing research's example song
 * (tests/ui_render.c tl_lists): copy, paste, cut on the lists as a timeline; what can't be cut is refused and leaves
 * the lists as they were; a cut pasted back is the song again; the undo copy holds the lists before.
 * Built: cc -w -Ibuild/gen -Ifirmware/src -Itests -o build/song_tl_test tests/song_tl_test.c -lm */
#define UI_TEST_NO_MAIN 1
#include "ui_test.c"

static int nbad;
static void ok(const char *what, int c)
{
    printf("%s %s\n", c ? "  ok  " : "  FAIL", what);
    nbad += !c;
}
/* the example: INTRO 4 bars, A 16, B 16, A 16, OUTRO 4; patterns 4 bars (64 steps at 1/16) */
static void example(void)
{
    static uint8_t r[BK_REC];
    static const uint8_t T1[] = {0xFF, 5, 6, 7, 8, 9, 10, 11, 12, 5, 6, 7, 8, 5}, T2[] = {0xFF, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 0xFF},
                         T4[] = {25, 25, 26, 27, 28, 29, 30, 31, 32, 25, 26, 27, 28};
    static const uint8_t T3[][2] = {{1, 1}, {1, 4}, {1, 3}, {3, 1}, {1, 4}, {0xFF, 1}};
    uint32_t k, e;
    song.playing = 0;
    lists_clear();
    TSEL->p[P_SLEN] = 64;
    for (k = 0; k < 32u; k++)
        if (k != 1u && bk_pack(r, TSEL))
            pool_put(k, r);
#define TL_PUT(k, e, id, reps) (lists.ent[k][e][0] = (id) == 0xFF ? PAT_REST : (id), lists.ent[k][e][1] = (uint8_t)((reps) - 1u))
    for (e = 0; e < sizeof T1; e++)
        TL_PUT(0, e, T1[e], 1u);
    for (e = 0; e < sizeof T2; e++)
        TL_PUT(1, e, T2[e], 1u);
    for (e = 0; e < sizeof T3 / sizeof T3[0]; e++)
        TL_PUT(2, e, T3[e][0], T3[e][1]);
    for (e = 0; e < sizeof T4; e++)
        TL_PUT(3, e, T4[e], 1u);
    for (k = 0; k < 4u; k++)
        if (k != 2u)
            for (e = 0; e + 1u < NENT; e++) {
                uint8_t id = lists.ent[k][e][0];
                if (id != PAT_NONE && id != PAT_REST && (id - 5u) % 4u != 3u && lists.ent[k][e + 1u][0] == id + 1u)
                    lists.ent[k][e][1] = REPS_CHAIN;
            }
#undef TL_PUT
    lists.song = 1;
    sel_set(1);
    memset(&tlr, 0, sizeof tlr);
}
/* track k's list as text: "R 5-8 9-12 5-8 5" (a chain first-last, xN its REPS) */
static const char *lst(uint32_t k)
{
    static char b[160];
    uint32_t e, b0, b1, n = 0;
    b[0] = 0;
    for (e = 0; e < NENT; e = b1 + 1u) {
        (void)ent_block(k, e, &b0, &b1);
        if (!lists.ent[k][b0][0])
            continue;
        if (n)
            b[n++] = ' ';
        if (lists.ent[k][b0][0] == PAT_REST)
            n += (uint32_t)sprintf(b + n, "R");
        else if (lists.ent[k][b0][0] > PAT_REST && b1 == b0)   /* (a REST of its own length: R2b bars, R3s sixteenths) */
            n += (uint32_t)(rest_own(lists.ent[k][b0][0]) % 16u ? sprintf(b + n, "R%us", (unsigned)rest_own(lists.ent[k][b0][0]))
                                                               : sprintf(b + n, "R%ub", (unsigned)rest_own(lists.ent[k][b0][0]) / 16u));
        else if (b1 > b0)
            n += (uint32_t)sprintf(b + n, "%d-%d", lists.ent[k][b0][0], lists.ent[k][b1][0]);
        else
            n += (uint32_t)sprintf(b + n, "%d", lists.ent[k][b0][0]);
        if (ent_reps(k, b1) > 1u)
            n += (uint32_t)sprintf(b + n, "x%u", (unsigned)ent_reps(k, b1));
        if (lists.end[k][b1])                       /* ((fork) half bars: e32, its END) */
            n += (uint32_t)sprintf(b + n, "e%u", (unsigned)lists.end[k][b1]);
    }
    return b;
}
static uint32_t bars(uint32_t k) { return tl_load(k) ? 999u : tl_total() / TL_BAR; }   /* (ent_at48: a chain's REPS per part) */
static int is(uint32_t k, const char *want)
{
    if (!strcmp(lst(k), want))
        return 1;
    printf("        T%u: \"%s\", wanted \"%s\"\n", (unsigned)k + 1u, lst(k), want);
    return 0;
}
static void range(uint32_t lo, uint32_t hi)        /* bars from 1, as on screen */
{
    tlr.bar = (uint16_t)(lo - 1u);
    tlr.anchor = 0;
    if (hi != lo) {
        tlr.anchor = (uint16_t)lo;
        tlr.bar = (uint16_t)(hi - 1u);
    }
}

int main(void)
{
    static uint8_t orig[sizeof lists];
    static __typeof__(lists) ol;
    setvbuf(stdout, NULL, _IONBF, 0);
    ui_power_on();

    example();
    memcpy(orig, &lists, sizeof lists);
    ok("the example reads as written",
       is(0, "R 5-8 9-12 5-8 5") && is(1, "R 13-16 17-20 21-24 R") && is(2, "1 1x4 1x3 3 1x4 R") && is(3, "25 25-28 29-32 25-28"));
    ok("its lengths: 56 bars (T4 52)", bars(0) == 56u && bars(1) == 56u && bars(2) == 56u && bars(3) == 52u);
    ok("the song is 56 bars to the cursor", tl_song_bars() == 56u);

    /* cut B (bars 21-36) */
    range(21, 36);
    tl_cutout();
    ok("cut B: the A after it moves back",
       is(0, "R 5-8 5-8 5") && is(1, "R 13-16 21-24 R") && is(2, "1 1x4 1x4 R") && is(3, "25 25-28 25-28"));
    ok("cut B: 40 bars", bars(0) == 40u && bars(3) == 36u);
    ok("cut B: the clipboard holds 16 bars", tlr.cbars == 16u);
    ok("cut B: the cursor on bar 21", tlr.bar == 20u && !tlr.anchor);
    ok("cut B: the undo copy holds the lists before", !memcmp(undo.step, orig, sizeof lists) && undo.what == UNDO_LISTS);
    /* .. and pasted back where it was */
    tl_paste();
    ok("B pasted back at bar 21: the song as it was", !memcmp(&lists, orig, sizeof lists) ||
       (is(0, "R 5-8 9-12 5-8 5") && is(1, "R 13-16 17-20 21-24 R") && is(2, "1 1x4 1x3 3 1x4 R") && is(3, "25 25-28 29-32 25-28")));

    /* copy A (bars 5-20), paste it at bar 21: A A B A OUTRO, T1 and T2 over 16 entries: their A twice as x2 */
    example();
    range(5, 20);
    tl_copy(0);
    ok("copied A: 16 bars", tlr.cbars == 16u);
    range(21, 21);
    tl_paste();
    ok("A pasted at bar 21: A twice, a chain x2 where 16 entries would not hold it",
       is(0, "R 5-8x2 9-12 5-8 5") && is(1, "R 13-16x2 17-20 21-24 R") && is(3, "25 25-28x2 29-32 25-28"));
    ok("A pasted: T3 with its own entries", is(2, "1 1x4 1x4 1x3 3 1x4 R") || is(2, "1 1x8 1x3 3 1x4 R"));
    ok("A pasted: 72 bars", bars(0) == 72u && bars(1) == 72u && bars(2) == 72u);

    /* (fork) a refusal: why and the way out together, held till a key once read, never turned into its second part */
    {
        uint32_t f;
        int k1, k2, k3, k4;
        ui_message("NOTE");
        ui_no("PATTERNS FULL", "SAVE > PATTERNS: CLEAR");
        ui_then("HOLD [SAVE]: UNDO");
        k1 = ui.msg_k == MSG_NO && !strcmp(ui.msg2, "SAVE > PATTERNS: CLEAR") && ui.msg_t == MSG_NO_T;
        ui_msg_input(1);
        k2 = ui.msg_t == MSG_NO_T;                   /* (the gesture that was refused, going on) */
        for (f = 0; f < MSG_NO_MIN; f++)
            msg_tick();
        k3 = ui.msg_t && !strcmp(ui.msg, "PATTERNS FULL");
        ui_msg_input(0);
        k3 &= ui.msg_t != 0;
        ui_msg_input(1);
        k4 = !ui.msg_t;
        ok("refusal: said with its way out; a note's second part does not come over it", k1);
        ok("  .. a key within its first second leaves it; after, ends it; no input keeps it", k2 && k3 && k4);
        ui_no("PATTERNS FULL", "SAVE > PATTERNS: CLEAR");
        for (f = 0; f < MSG_NO_T; f++)
            msg_tick();
        ok("  .. 10 s at most, and its way out is not said again alone after it", !ui.msg_t);
        ui_no("PATTERNS FULL", "SAVE > PATTERNS: CLEAR");
        ui_message("LOADED");
        ok("  .. a newer message comes over it, a note again", ui.msg_k == MSG_NOTE && !ui.msg2[0]);
        ui.msg_t = 0;
    }

    /* a cut inside a pattern's pass: refused, nothing changed */
    example();
    memcpy(orig, &lists, sizeof lists);
    range(7, 7);
    tl_cutout();
    ok("bar 7 alone (inside 05's pass): refused", !memcmp(&lists, orig, sizeof lists));
    ok("  .. refused, with the way: T1: BAR 7 MID-PATTERN, USE BAR 5 OR 9 (05's pass is bars 5-8)",
       !strcmp(ui.msg, "T1: BAR 7 MID-PATTERN") && !strcmp(ui.msg2, "USE BAR 5 OR 9") && ui.msg_k == MSG_NO);

    /* a chain's part cut out: bars 21-24 (B's first part, T3's first pass of 01x3) */
    example();
    range(21, 24);
    tl_cutout();
    ok("bars 21-24 cut: B's first part gone, T3's 01 one pass less",
       is(0, "R 5-8 10-12 5-8 5") && is(1, "R 13-16 18-20 21-24 R") && is(2, "1 1x4 1x2 3 1x4 R") && is(3, "25 25-28 30-32 25-28"));

    /* a cut across a chain's repeats: T4 only 25-28 x3 (bars 1-48), bars 21-24 (26) out of its second pass */
    example();
    memset(lists.ent[3], 0, sizeof lists.ent[3]);
    lists.ent[3][0][0] = 25, lists.ent[3][1][0] = 26, lists.ent[3][2][0] = 27, lists.ent[3][3][0] = 28;
    lists.ent[3][0][1] = lists.ent[3][1][1] = lists.ent[3][2][1] = REPS_CHAIN;
    lists.ent[3][3][1] = 2;
    range(21, 24);
    tl_cutout();
    ok("a chain x3 cut in its second pass: (fork, LENGTH) x2 ending after 25 (64 steps into the round), its parts after, x1",
       is(3, "25-28x2e64 27-28 25-28"));
    ok("  .. 44 bars", bars(3) == 44u);
    /* .. the same in the example: T4 over 16 entries, refused */
    example();
    memcpy(orig, &lists, sizeof lists);
    lists.ent[3][4][1] = 2;
    memcpy(orig, &lists, sizeof lists);
    range(25, 28);
    tl_cutout();
    ok("the same with T4's other entries: over 16, refused", !memcmp(&lists, orig, sizeof lists));
    ok("  .. its message: T4: 16 ENTRIES FULL", !strcmp(ui.msg, "T4: 16 ENTRIES FULL"));

    /* a cut inside a repeat: T3's 01 x4 (bars 5-20) less bars 9-12, its two ends one again */
    example();
    range(9, 12);
    tl_cutout();
    ok("bars 9-12 cut: T3's 01 x4 one 01 x3, not 01 + 01 x2", is(2, "1 1x3 1x3 3 1x4 R"));

    /* copy past T4's end (it is 52 bars): its part of the clipboard silence */
    example();
    range(53, 56);
    tl_copy(0);
    ok("copied bars 53-56", tlr.cbars == 4u);
    range(1, 1);
    tl_paste();
    ok("pasted at bar 1: T1's OUTRO first, T4 4 bars of rest first",
       is(0, "5 R 5-8 9-12 5-8 5") && is(3, "R 25 25-28 29-32 25-28"));
    ok("  .. T2's REST and its REST: one", is(1, "R R 13-16 17-20 21-24 R"));

    /* (rests of their own length) T2 alone: 2 of its OUTRO REST's 4 bars cut out: a REST of 2 bars, and its first
     * REST (which takes the length the list ends on, round from its end) one of its own 4 bars */
    example();
    for (uint32_t k = 0; k < NTRK; k++)
        if (k != 1u)
            memset(lists.ent[k], 0, sizeof lists.ent[k]);
    range(53, 54);
    tl_cutout();
    ok("2 bars of a 4-bar REST cut: R2b at the end, the first REST R4b", is(1, "R4b 13-16 17-20 21-24 R2b"));
    ok("  .. 54 bars", bars(1) == 54u);
    ok("  .. each REST as long as drawn (ent_len48)", ent_len48(1, 0) == 4u * TL_BAR && ent_len48(1, 13) == 2u * TL_BAR);
    (void)ent_go(1, 13);
    ok("  .. on it the track plays 32 steps of 1/16", trk[1].p[P_SLEN] == 32 && trk[1].p[P_SDIV] == 2);
    (void)ent_go(1, 0);
    ok("  .. on the first 64 of 1/16", trk[1].p[P_SLEN] == 64 && trk[1].p[P_SDIV] == 2);
    /* .. a REST at the start, 1 bar cut out of it: 3 bars of its own; the rest as it was */
    example();
    for (uint32_t k = 1; k < NTRK; k++)
        memset(lists.ent[k], 0, sizeof lists.ent[k]);
    range(2, 2);
    tl_cutout();
    ok("bar 2 cut out of T1's first REST: R3b, the rest as it was", is(0, "R3b 5-8 9-12 5-8 5"));
    /* .. 10 bars of silence pasted after a 4-bar pattern: R10b, not 2 REST x2 + 2 bars */
    example();
    for (uint32_t k = 1; k < NTRK; k++)
        memset(lists.ent[k], 0, sizeof lists.ent[k]);
    memset(&tlr, 0, sizeof tlr);
    tlr.cbars = 10;
    tlr.cn[0] = 1;
    tlr.clip[0] = (tlp_t){10u * TL_BAR, 0, 0, 0, 0, 1, 0};
    for (uint32_t k = 1; k < NTRK; k++)
        tlr.cn[k] = 255u;
    range(21, 21);
    tl_paste();
    ok("10 bars of silence pasted at bar 21: R10b", is(0, "R 5-8 R10b 9-12 5-8 5"));
    ok("  .. 66 bars", bars(0) == 66u);
    /* .. the lengths a REST of its own can have */
    ok("own lengths: 1..64 sixteenths, even to 128, by 4 to 188",
       rest_own(PAT_REST + 1u) == 1u && rest_own(PAT_REST + 64u) == 64u && !rest_own(PAT_REST + 65u) &&
       rest_own(PAT_REST + 66u) == 66u && !rest_own(PAT_REST + 130u) && rest_own(PAT_REST + 188u) == 188u &&
       !rest_own(PAT_REST + 190u));

    /* (fork) half bars: an entry's last pass ending after step END (patterns of 4 bars: 64 steps at 1/16) */
#define HB_ONE(id, reps) (example(), memset(lists.ent, 0, sizeof lists.ent), memset(lists.end, 0, sizeof lists.end), \
                          lists.ent[0][0][0] = (id), lists.ent[0][0][1] = (uint8_t)((reps) - 1u))
    HB_ONE(5, 2);
    ok("half bars: 05 x2, 8 bars", bars(0) == 8u);
    range(7, 8);
    tl_cutout();
    ok("bars 7-8 cut out of 05 x2: 05 x2 ending after step 32, 6 bars", is(0, "5x2e32") && bars(0) == 6u &&
       ent_at48(0, NENT) == 6u * TL_BAR && ent_end(0, 0) == 32u && ent_sh48(0, 0) == 2u * TL_BAR);
    ok("  .. said: CUT BARS 7-8, NOT COPIED (it starts part-way into a pass)",
       !strcmp(ui.msg, "CUT BARS 7-8") && !strcmp(ui.msg2, "NOT COPIED: MID-PATTERN") &&
       ui.msg_k == MSG_WARN && !tlr.cbars);
    range(1, 6);
    ok("  .. bars 1-6 copied", !tl_copy(0) && tlr.cbars == 6u);
    range(7, 7);
    tl_paste();
    ok("  .. pasted after it: two of them, 12 bars (not one 05 x4: an END between)", is(0, "5x2e32 5x2e32") && bars(0) == 12u);
    HB_ONE(5, 2);
    range(1, 2);
    ok("05 x2: bars 1-2 copied (the range ends part-way into the pass: an END)", !tl_copy(0) && tlr.cbars == 2u);
    range(9, 9);
    tl_paste();
    ok("  .. pasted at its end: 05 x2, 05 ending after step 32", is(0, "5x2 5e32") && bars(0) == 10u);
    HB_ONE(5, 2);
    range(3, 4);
    tl_cutout();
    ok("bars 3-4 cut out of 05 x2: 05 ending after step 32, then 05", is(0, "5e32 5") && bars(0) == 6u);
    HB_ONE(5, 2);
    memcpy(orig, &lists, sizeof lists);
    range(3, 3);
    tl_cutout();
    ok("bar 3 alone: refused (bar 4 would start part-way into 05), as it was",
       !memcmp(&lists, orig, sizeof lists) && !strcmp(ui.msg, "T1: BAR 3 MID-PATTERN") &&
       !strcmp(ui.msg2, "USE BAR 1 OR 5"));
    HB_ONE(5, 3);
    lists.end[0][0] = 32;
    ok("05 x3 ending after step 32: 10 bars", bars(0) == 10u);
    memcpy(orig, &lists, sizeof lists);
    range(5, 6);
    tl_cutout();
    ok("  .. bars 5-6 out: refused (bar 7 would start part-way into a pass)", !memcmp(&lists, orig, sizeof lists));
    range(5, 8);
    tl_cutout();
    ok("  .. bars 5-8 out (a pass): 05 x2 ending after 32", is(0, "5x2e32") && bars(0) == 6u);
    HB_ONE(5, 3);
    lists.end[0][0] = 32;
    range(9, 10);
    tl_cutout();
    ok("  .. its last 2 bars out: 05 x2", is(0, "5x2") && bars(0) == 8u);
    HB_ONE(5, 1);                                   /* (a chain: 05 then 06, twice: 16 bars) */
    lists.ent[0][0][1] = REPS_CHAIN;
    lists.ent[0][1][0] = 6;
    lists.ent[0][1][1] = 1;
    range(15, 16);
    tl_cutout();
    ok("chain 05-06 x2: bars 15-16 out: 05-06 x2 ending 96 steps into its round (06's step 32)", is(0, "5-6x2e96") &&
       bars(0) == 14u);
    HB_ONE(5, 1);
    lists.ent[0][0][1] = REPS_CHAIN;
    lists.ent[0][1][0] = 6;
    lists.ent[0][1][1] = 1;
    range(11, 16);
    tl_cutout();
    ok("chain 05-06 x2: bars 11-16 out: x2 ending inside 05 (its step 32)", is(0, "5-6x2e32") && bars(0) == 10u &&
       ent_span48(0, 0) == 10u * TL_BAR && ent_at48(0, NENT) == 10u * TL_BAR);
    range(1, 10);
    ok("  .. bars 1-10 copied, pasted at 11: twice", !tl_copy(0));
    range(11, 11);
    tl_paste();
    ok("  .. 20 bars", is(0, "5-6x2e32 5-6x2e32") && bars(0) == 20u);
    HB_ONE(5, 1);
    lists.ent[0][0][1] = REPS_CHAIN;
    lists.ent[0][1][0] = 6;
    range(3, 4);
    tl_cutout();
    ok("chain 05-06: bars 3-4 out (inside 05): 05 ending after 32, then 06", is(0, "5e32 6") && bars(0) == 6u);
    HB_ONE(5, 2);
    lists.end[0][0] = 70;                           /* (past its LEN: the whole pass) */
    ok("an END past the pattern's LEN: the whole pass", bars(0) == 8u && !ent_end(0, 0) && ent_at48(0, NENT) == 8u * TL_BAR);
    {
        static uint8_t r[BK_REC];
        int16_t dv = TSEL->p[P_SDIV];
        HB_ONE(5, 2);
        TSEL->p[P_SDIV] = 9;                        /* (a pattern of 4-bar steps, two: no step at bar 3) */
        TSEL->p[P_SLEN] = 2;
        (void)bk_pack(r, TSEL);
        pool_put(40u, r);
        TSEL->p[P_SDIV] = dv;
        TSEL->p[P_SLEN] = 64;
    }
    lists.ent[0][0][0] = 41;
    lists.ent[0][0][1] = 0;
    memcpy(orig, &lists, sizeof lists);
    range(3, 8);
    tl_cutout();
    ok("a pattern of 4-bar steps: bars 3-8 out refused (no step at bar 3)", bars(0) == 8u && !memcmp(&lists, orig, sizeof lists));
    HB_ONE(5, 1);                                   /* ((fork, LENGTH) KNOB 3, SHIFT + KNOB 3 on a chain 05-06 x1 */
    lists.ent[0][0][1] = REPS_CHAIN;
    lists.ent[0][1][0] = 6;
    sel_set(0);
    sg.entry = 0;
    song_len_fine(1);
    ok("LENGTH: SHIFT + KNOB 3 a step on: x1 and 1 step (05's first, the next round)",
       lists.ent[0][1][1] == 1u && lists.end[0][1] == 1u && !strcmp(ui.msg, "T1 1ST x1+1") && bars(0) == 8u);
    song_len_fine(-2);
    ok("  .. two back: one round less a step, inside 06", lists.ent[0][1][1] == 0u && lists.end[0][1] == 127u);
    sg.entry = 1;
    song_knob(2, 1);
    ok("  .. KNOB 3 on: the whole pass, x1", lists.ent[0][1][1] == 0u && !lists.end[0][1] && bars(0) == 8u);
    song_knob(2, 1);
    ok("  .. on again: x2", lists.ent[0][1][1] == 1u && bars(0) == 16u);
    lists.end[0][1] = 64;
    song_knob(2, -1);
    ok("  .. at x1.5, KNOB 3 back: x1", lists.ent[0][1][1] == 0u && !lists.end[0][1]);
#undef HB_ONE

    /* ((fork) REC + EDIT: an entry out, those after it pulled in; INSERT: OCT+ held, an entry put in between two */
    example();
    sel_set(0);
    sg.entry = 5;                                   /* (T1's 09-12) */
    memcpy(&ol, &lists, sizeof lists);
    tl_del_entry();
    ok("delete: T1's 09-12 out, what follows pulled in, the other tracks as they were",
       is(0, "R 5-8 5-8 5") && bars(0) == 40u && !memcmp(lists.ent[1], ol.ent[1], sizeof lists.ent[1] * 3u) &&
       !strcmp(ui.msg, "T1 6TH DELETED") && sg.entry == 5u);
    sg.entry = 1;
    tl_del_entry();
    ok("  .. a chain (picked on a part): all of it", is(0, "R 5-8 5") && bars(0) == 24u);
    example();
    sel_set(0);
    sg.entry = 5;
    tli_open();
    ok("INSERT: opened before the entry, a bar's REST to start (a wait), the rest pushed on",
       tli.on && is(0, "R 5-8 R1b 9-12 5-8 5") && bars(0) == 57u && tli.at == 20u * TL_BAR && tli.len == TL_BAR &&
       is(1, "R 13-16 17-20 21-24 R"));
    tli_knob(2u, 1, 0);
    ok("  .. KNOB 3: two bars", is(0, "R 5-8 R2b 9-12 5-8 5") && bars(0) == 58u);
    tli_knob(1u, 1, 0);
    ok("  .. KNOB 2 on: pattern 01 (x2 kept: 8 bars), the entry picked on it", is(0, "R 5-8 1x2 9-12 5-8 5") &&
       bars(0) == 64u && sg.entry == 5u);
    tli_knob(2u, -1, 1);
    ok("  .. SHIFT + KNOB 3 back a step: x1 and 63", is(0, "R 5-8 1x2e63 9-12 5-8 5"));
    tli_knob(2u, 1, 0);
    ok("  .. KNOB 3 on: the whole pass again, x2", is(0, "R 5-8 1x2 9-12 5-8 5"));
    tli_knob(0u, -1, 0);
    ok("  .. KNOB 1 back: the gap before 05-08", is(0, "R 1x2 5-8 9-12 5-8 5") && tli.at == 4u * TL_BAR);
    tli_knob(0u, 1, 0);
    tli_knob(3u, 1, 0);
    ok("  .. KNOB 4 right: every track pushed 8 bars at bar 21", tli.all && bars(0) == 64u && bars(1) == 64u &&
       is(1, "R 13-16 Rx2 17-20 21-24 R") && bars(3) == 60u);
    tli_oct(2u);
    ok("  .. OCT+: kept, said; SAVE held would put it back", !tli.on && is(0, "R 5-8 1x2 9-12 5-8 5") &&
       !strcmp(ui.msg, "T1 6TH INSERTED") && bars(1) == 64u);
    example();
    sel_set(0);
    sg.entry = 5;
    memcpy(&ol, &lists, sizeof lists);
    tli_open();
    tli_knob(1u, 3, 0);
    tli_knob(3u, 1, 0);
    tli_knob(3u, 1, 0);
    ok("  .. KNOB 4 right twice: still ALL", tli.all && tli.on);
    tli_oct(1u);
    ok("  .. OCT-: out again (as HOME), every list as it was, the entry where it was",
       !tli.on && !memcmp(lists.ent, ol.ent, sizeof lists.ent) && !memcmp(lists.end, ol.end, sizeof lists.end) &&
       sg.entry == 5u && !strcmp(ui.msg, "INSERT CANCELLED"));
    lists.ent[0][14][0] = 6;                       /* (not 05 again: three in a row would merge, x3) */
    lists.ent[0][15][0] = 7;
    memcpy(&ol, &lists, sizeof lists);
    tli_open();
    ok("  .. 16 entries: refused, said, nothing in", tli.on && tli.rc == 5u && !tli.len &&
       !memcmp(lists.ent, ol.ent, sizeof lists.ent) && tli_why() && !strcmp(tli_why(), "T1: 16 ENTRIES FULL"));
    tli_oct(2u);
    ok("  .. OCT+ then: still open, nothing kept", tli.on && !memcmp(lists.ent, ol.ent, sizeof lists.ent));
    tli_close(0);
    ok("  .. closed: nothing to say", !tli_why());
    /* ((fork) every track, some mid-pattern where it goes in: all of them noted, its own track's alone in (drawn,
     * heard), OCT+ off, the header's why */
    example();
    lists.ent[2][0][0] = (uint8_t)(PAT_REST + 32u);   /* (T3, T4 from a 2-bar REST: mid-pattern at bar 5) */
    lists.ent[2][0][1] = 0;
    lists.ent[3][0][0] = (uint8_t)(PAT_REST + 32u);
    sel_set(0);
    sg.entry = 1;                                   /* (T1's 05-08, from bar 5) */
    tli_open();
    memcpy(&ol, &lists, sizeof lists);
    tli_knob(3u, 1, 0);
    ok("every track, T3 and T4 mid-pattern at bar 5: both noted, said; T1's alone in, the others as they were",
       tli.on && tli.all && tli.rc == 3u && tli.blk == 12u && tli_why() &&
       !strcmp(tli_why(), "T3 T4 MID-PATTERN AT BAR 5") && is(0, "R R1b 5-8 9-12 5-8 5") && tli.len == TL_BAR &&
       !memcmp(lists.ent[1], ol.ent[1], sizeof lists.ent[1] * 3u));
    tli_oct(2u);
    ok("  .. OCT+: nothing (it can't), still open", tli.on && is(0, "R R1b 5-8 9-12 5-8 5"));
    ((__typeof__(lists) *)tl_was)->ent[1][0][0] = (uint8_t)(PAT_REST + 32u);   /* (T2 too, in the lists as they were) */
    tli_knob(2u, 1, 0);
    ok("  .. three tracks: counted", tli.blk == 14u && !strcmp(tli_why(), "3 TRACKS MID-PATTERN AT BAR 5") &&
       is(0, "R R2b 5-8 9-12 5-8 5"));
    tli_knob(3u, -1, 0);
    ok("  .. KNOB 4 left (this track): it can, nothing to say", !tli.rc && !tli.blk && !tli_why());
    tli_close(0);

    /* (zoom) the window: 16 bars to start, moved only at the edges (2 bars' margin), a page on while playing */
    {
        uint32_t w0, wn, T = 56u * TL_BAR;
        memset(&tlv, 0, sizeof tlv);
        tl_view(T, 0, 0, 0, &w0, &wn);
        ok("zoom: 16 bars to start, from bar 1", w0 == 0u && wn == 16u * TL_BAR);
        tl_view(T, 12, 0, 0, &w0, &wn);
        ok("  .. the cursor on bar 13: the window stays", w0 == 0u);
        tl_view(T, 14, 0, 0, &w0, &wn);
        ok("  .. on bar 15 (2 from the edge): one bar on", w0 == 1u * TL_BAR);
        tl_view(T, 40, 0, 0, &w0, &wn);
        ok("  .. on bar 41: bars 28-43", w0 == 27u * TL_BAR);
        tl_view(T, 28, 0, 0, &w0, &wn);
        ok("  .. back to bar 29: bars 27-42", w0 == 26u * TL_BAR);
        tl_view(T, 55, 0, 0, &w0, &wn);
        ok("  .. on the last bar: the last 16", w0 == 40u * TL_BAR);
        tl_view(T, 2, 0, 0, &w0, &wn);
        tl_view(T, 2, 1, 14u * TL_BAR + 5u, &w0, &wn);
        ok("  .. playing, the position on bar 15: a page on (bars 13-28)", w0 == 12u * TL_BAR);
        tl_view(T, 2, 1, 20u * TL_BAR, &w0, &wn);
        ok("  .. on bar 21: the window stays", w0 == 12u * TL_BAR);
        tl_view(T, 2, 1, 1u * TL_BAR, &w0, &wn);
        ok("  .. round to bar 2: back to the start", w0 == 0u);
        tl_zoom(-1);
        tl_view(T, 2, 0, 0, &w0, &wn);
        ok("  .. zoomed out: 32 bars", wn == 32u * TL_BAR && !strcmp(ui.msg, "ZOOM: 32 BARS"));
        tl_zoom(-1), tl_zoom(-1), tl_zoom(-1);
        tl_view(T, 2, 0, 0, &w0, &wn);
        ok("  .. out to the end: the whole song", w0 == 0u && wn == T && !strcmp(ui.msg, "ZOOM: WHOLE SONG"));
        for (int i = 0; i < 9; i++)
            tl_zoom(1);
        tl_view(T, 30, 0, 0, &w0, &wn);
        ok("  .. in to the end: 4 bars round the cursor", wn == 4u * TL_BAR && w0 == 27u * TL_BAR);
        memset(&tlv, 0, sizeof tlv);
        tl_view(10u * TL_BAR, 3, 0, 0, &w0, &wn);
        ok("  .. a 10-bar song at 16: all of it", w0 == 0u && wn == 10u * TL_BAR);
    }

    printf(nbad ? "song_tl: %d FAILED\n" : "song_tl: all passed\n", nbad);
    return nbad != 0;
}
