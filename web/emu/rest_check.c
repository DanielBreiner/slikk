/* SPDX-License-Identifier: GPL-3.0-only */
/* (fork, model C) a REST of its own length (core.h rest_ld) through the device's own loop, as song_check.c:
 *   a: T1's list A (16 steps, a bar), a REST of 8 sixteenths (half a bar: not A's length), B (a bar), SONG on, PLAY:
 *      the REST comes in after A's bar with LEN 8 at 1/16, B half a bar later (a REST of the track's length: a bar
 *      later), A again after B; STOP, the autosave writes the project. The flash to FILE.
 *   b: a fresh device on FILE: the REST of its own length still there.
 *   cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/emu/rest_check web/emu/rest_check.c -lm
 *   build/emu/rest_check a FILE && build/emu/rest_check b FILE */
#include "felucca_web.c"

static int fails;
static void check(const char *what, int ok)
{
    printf("rest_check: %-90s %s\n", what, ok ? "ok" : "FAIL");
    fails += !ok;
}
static void render(uint32_t ms)
{
    uint32_t n = ms * 441u / 10u, k;
    for (k = 0; k < n; k += 128u)
        web_render(n - k < 128u ? n - k : 128u);
}
static void tap(uint32_t b)
{
    web_buttons(1u << b);
    render(60);
    web_buttons(0);
    render(60);
}
static void fill(uint32_t k, uint8_t n)
{
    uint32_t i;
    for (i = 0; i < NSTEP; i++)
        step_clear(&trk[k].step[i]);
    for (i = 0; i < 16u; i += 4u)
        put_step(&trk[k], i, 1, &n, ST_NOTE, 0);
}

static int run_a(FILE *f)
{
    uint32_t t, cur, at[8] = {0}, to[8] = {0}, n = 0, bar, len_ok = 0, made = 1;
    web_nor_erase();
    web_boot();
    render(600);
    trk[0].p[P_SLEN] = 16;
    trk[0].p[P_SDIV] = 2;
    fill(0, 60);
    made &= bank_put(0, 0, 0) == 0;                 /* A */
    trk_pid[0] = 0;
    fill(0, 64);
    made &= bank_put(0, 2, 0) == 0;                 /* B */
    lists.ent[0][1][0] = (uint8_t)(PAT_REST + 8u);  /* a REST of half a bar */
    made &= ent_go(0, 0) == 0;
    lists.song = 1;
    check("T1: A, a REST of 8 sixteenths, B", made && rest_own(lists.ent[0][1][0]) == 8u);
    bar = 4u * 60000u / (uint32_t)song.g[G_BPM];
    tap(B_PLAY);
    check("PLAY", song.playing);
    for (t = 0, cur = lists.cur[0]; t < 4u * bar && n < 8u; t += 5u) {
        render(5);
        if (lists.cur[0] != cur) {
            cur = lists.cur[0];
            at[n] = t;
            to[n++] = cur;
            if (cur == 1u)
                len_ok = trk[0].p[P_SLEN] == 8 && trk[0].p[P_SDIV] == 2 && !trk[0].step[0].n;
        }
    }
    printf("rest_check: a bar %u ms; T1 moved to", bar);
    for (t = 0; t < n; t++)
        printf(" %c at %u ms", 'A' + (int)to[t], at[t]);
    printf("\n");
    check("the REST after A's bar, silent, LEN 8 at 1/16", n >= 1u && to[0] == 1u && len_ok);
    check("B half a bar after it (not a bar)", n >= 2u && to[1] == 2u &&
          (int32_t)(at[1] - at[0]) > (int32_t)(bar / 2u) - 60 && at[1] - at[0] < bar / 2u + 60u);
    check("A again after B's bar", n >= 3u && to[2] == 0u && at[2] - at[1] > bar - 60u && at[2] - at[1] < bar + 60u);
    tap(B_PLAY);
    check("STOP", !song.playing);
    render(16000);
    check("the autosave's round: the project written", as.writes >= 1u && as.saved == autosave_sig());
    fwrite(nor, 1, sizeof nor, f);
    return fails;
}

static int run_b(FILE *f)
{
    if (fread(nor, 1, sizeof nor, f) != sizeof nor)
        return 2;
    web_boot();
    render(600);
    check("a fresh device on that flash: the REST of its own length loaded",
          lists.song == 1u && lists.ent[0][1][0] == PAT_REST + 8u && ent_len48(0, 1) == 8u * 12u);
    return fails;
}

int main(int argc, char **argv)
{
    FILE *f;
    int rc;
    if (argc < 3 || (argv[1][0] != 'a' && argv[1][0] != 'b') || !(f = fopen(argv[2], argv[1][0] == 'a' ? "wb" : "rb")))
        return 2;
    rc = argv[1][0] == 'a' ? run_a(f) : run_b(f);
    fclose(f);
    return rc != 0;
}
