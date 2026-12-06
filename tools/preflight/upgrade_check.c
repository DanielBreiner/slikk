/* SPDX-License-Identifier: GPL-3.0-only */
/* Preflight's upgrade check: does a unit's flash, as one Skiff build leaves it, come up the same under another?
 * Built natively from either tree (as web/emu/song_check.c: the device's own code through felucca_web.c), so the
 * same file compiles against the base and the new firmware:
 *   cc -O2 -ffp-contract=off -w -I TREE/build/gen -I TREE/firmware/src -I TREE/web/emu \
 *      -o upgrade_check tools/preflight/upgrade_check.c -lm
 *   upgrade_check write NOR FP    a fresh unit: four projects saved (names, steps, every track parameter), patterns
 *                                 and song lists, settings changed and saved, a user preset; the autosave's round;
 *                                 then a power cycle on that flash, and what this build reads back to FP (the
 *                                 reference). The flash to NOR.
 *   upgrade_check read NOR FP [AFTER]  a power cycle on NOR, what this build reads back to FP; AFTER: the flash as
 *                                 that boot left it (what a first boot rewrites: flashmap.py --diff NOR AFTER).
 *   upgrade_check fresh FP        a blank flash (a new unit): it boots, what it reads to FP.
 * The fingerprint is text, one fact a line ("key = value"), keyed by what the flash format keys by (a parameter's
 * stored id, its label in [] only to read) or by name (menu rows), so builds that add or move a parameter still
 * compare; preflight.py diffs two of them.
 * Only functions both trees have are used (project_save_as, project_load, project_name, bank_put, ent_go, up_store,
 * up_used, up_name, menu_get, menu_put, settings_save, p_sid, web_*): keep it so. */
#include "felucca_web.c"

static void render(uint32_t ms)
{
    uint32_t n = ms * 441u / 10u, k;
    for (k = 0; k < n; k += 128u)
        web_render(n - k < 128u ? n - k : 128u);
}

static uint32_t h32(uint32_t h, uint32_t v) { return (h ^ v) * 16777619u; }   /* FNV-1a, a word at a time */

static uint32_t pf_steps(const track_t *t)
{
    uint32_t i, j, h = 2166136261u;
    for (i = 0; i < NSTEP; i++) {
        const step_t *s = &t->step[i];
        h = h32(h, s->n);
        for (j = 0; j < s->n && j < 4u; j++)
            h = h32(h, s->note[j]);
        h = h32(h, s->n ? s->vel : 0u);
        h = h32(h, s->hit);
    }
    return h;
}

static void fp_track(FILE *f, const char *who, uint32_t k)
{
    uint32_t p;
    fprintf(f, "%s T%u steps = %08x\n", who, k + 1, pf_steps(&trk[k]));
    for (p = 0; p < P_COUNT; p++)             /* "sid N [LABEL]": the value is keyed by N; the label is for reading */
        fprintf(f, "%s T%u sid %u [%s] = %d\n", who, k + 1, p_sid(p), TP[p].label ? TP[p].label : "", trk[k].p[p]);
}

static void fingerprint(FILE *f)
{
    uint32_t k, e, s;
    char b[32];
    fprintf(f, "boot playing = %u\n", (uint32_t)song.playing);
    for (k = 0; k < MI_COUNT; k++)
        fprintf(f, "setting %s = %u\n", MI_NAME[k], menu_get(k));
    for (k = 0; k < UP_SLOTS; k++)
        if (up_used(k)) {
            up_name(k, b);
            fprintf(f, "user preset %u = %s\n", k, b);
        }
    fprintf(f, "song lists on = %u\n", (uint32_t)lists.song);
    for (k = 0; k < NTRK; k++)
        for (e = 0; e < NENT; e++)
            if (lists.ent[k][e][0])
                fprintf(f, "list T%u entry %u = reps %u\n", k + 1, e, lists.ent[k][e][1] + 1u);
    for (k = 0; k < NTRK; k++)                    /* the music the unit came up with (the autosave's) */
        fp_track(f, "now", k);
    for (k = 0; k < NTRK; k++)                    /* each pattern of the lists */
        for (e = 0; e < NENT; e++)
            if (lists.ent[k][e][0] && ent_go(k, e) == 0)
                fprintf(f, "pattern T%u entry %u steps = %08x\n", k + 1, e, pf_steps(&trk[k]));
    for (s = 0; s < 4u; s++) {                    /* the four project slots, each loaded */
        if (!project_used(s)) {
            fprintf(f, "project %u = empty\n", s);
            continue;
        }
        project_name(s, b);
        fprintf(f, "project %u name = %s\n", s, b);
        project_load(s);
        render(100);
        snprintf(b, sizeof b, "project %u", s);
        for (k = 0; k < NTRK; k++)
            fp_track(f, b, k);
    }
}

static void fill(uint32_t k, uint32_t seed)       /* steps of their own for track k */
{
    uint32_t i;
    for (i = 0; i < NSTEP; i++)
        step_clear(&trk[k].step[i]);
    for (i = (k + seed) % 3u; i < 16u; i += 3u) {
        uint8_t n = (uint8_t)(40u + (k * 5u + i * 3u + seed * 7u) % 40u);
        put_step(&trk[k], i, 1, &n, ST_NOTE, 0);
    }
}

static void params(uint32_t k, uint32_t seed)     /* every parameter off its default, inside its range */
{
    uint32_t p;
    for (p = 0; p < P_COUNT; p++) {
        int32_t lo = TP[p].min, hi = TP[p].max, v = TP[p].def + (int32_t)((k * 7u + p * 3u + seed) % 5u) - 2;
        if (p == P_SLEN || p == P_MUTE)
            continue;                             /* (LEN below; MUTE stays) */
        trk[k].p[p] = (int16_t)(v < lo ? lo : v > hi ? hi : v);
    }
    trk[k].p[P_SLEN] = (int16_t)(16u - 4u * (seed % 2u));
}

static int run_write(const char *nor_path, const char *fp_path)
{
    static const char *const ROWS[] = {"HINTS", "SCALE LEDS", "CLICK", "COUNT-IN", "KNOB ACCEL", "STEP PREVIEW",
                                       "T3 CHANNEL", "AUTO CHANNEL"};
    uint32_t k, e, s, r, made = 1;
    char name[16];
    FILE *f;
    web_nor_erase();
    web_boot();
    render(1500);
    for (r = 0; r < sizeof ROWS / sizeof *ROWS; r++)
        for (k = 0; k < MI_COUNT; k++)
            if (!strcmp(MI_NAME[k], ROWS[r]))
                menu_put(k, menu_get(k) + 1u);
    settings_save();
    for (s = 0; s < 4u; s++) {                    /* four projects, each its own */
        for (k = 0; k < NTRK; k++) {
            fill(k, s);
            params(k, s);
        }
        snprintf(name, sizeof name, "PREFLIGHT %u", s + 1u);
        made &= project_save_as(s, name) == 0;
    }
    made &= up_store(0, "PF PRESET") == 0;
    for (k = 0; k < NTRK; k++) {                  /* patterns and lists, as song_check makes them */
        for (e = 0; e < 3u; e++) {
            trk_pid[k] = 0;
            fill(k, 10u + e);
            made &= bank_put(k, e, 0) == 0;
            lists.ent[k][e][1] = (uint8_t)e;
        }
        made &= ent_go(k, 0) == 0;
    }
    lists.song = 1;
    web_buttons(1u << B_PLAY); render(60); web_buttons(0); render(2000);   /* play, stop: the autosave's round */
    web_buttons(1u << B_PLAY); render(60); web_buttons(0); render(16000);
    if (!(f = fopen(nor_path, "wb")))
        return 2;
    fwrite(nor, 1, sizeof nor, f);
    fclose(f);
    if (!made)
        fprintf(stderr, "upgrade_check: a save was refused\n");
    web_boot();                                   /* the power cycle on the same build: the reference */
    render(1500);
    if (!(f = fopen(fp_path, "w")))
        return 2;
    fprintf(f, "write saves ok = %u\n", made);
    fingerprint(f);
    fclose(f);
    return made ? 0 : 1;
}

static int run_read(const char *nor_path, const char *fp_path, const char *after)
{
    FILE *f = fopen(nor_path, "rb");
    if (!f || fread(nor, 1, sizeof nor, f) != sizeof nor)
        return 2;
    fclose(f);
    web_boot();
    render(1500);
    if (after) {                                  /* the flash as the boot alone left it (before any load of ours) */
        FILE *g = fopen(after, "wb");
        if (!g)
            return 2;
        fwrite(nor, 1, sizeof nor, g);
        fclose(g);
    }
    if (!(f = fopen(fp_path, "w")))
        return 2;
    fingerprint(f);
    fclose(f);
    return 0;
}

static int run_fresh(const char *fp_path)
{
    FILE *f;
    web_nor_erase();
    web_boot();
    render(1500);
    if (!(f = fopen(fp_path, "w")))
        return 2;
    fingerprint(f);
    fclose(f);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 4 && !strcmp(argv[1], "write"))
        return run_write(argv[2], argv[3]);
    if ((argc == 4 || argc == 5) && !strcmp(argv[1], "read"))
        return run_read(argv[2], argv[3], argc == 5 ? argv[4] : 0);
    if (argc == 3 && !strcmp(argv[1], "fresh"))
        return run_fresh(argv[2]);
    fprintf(stderr, "upgrade_check write NOR FP | read NOR FP [AFTER] | fresh FP\n");
    return 2;
}
