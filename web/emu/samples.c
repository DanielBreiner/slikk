/* SPDX-License-Identifier: GPL-3.0-only */
/* (fork, model C) two sample songs for the browser emulator, made through the device's own code (felucca_web.c built
 * natively, as song_check.c): the sounds, the patterns kept into the bank, the lists, then the autosave writes the
 * project. The flash's storage sectors to a JSON file the page reads (index.html ?sample=NAME: {offset: base64}, as
 * the page keeps its own flash).
 *   average: a song as one is usually made. 40 bars at 1/16, A minor: INTRO 4, VERSE 8, CHORUS 8, VERSE 8, CHORUS 8,
 *            OUTRO 4. Drums 1-bar patterns, bass 2-bar, pads and lead 4-bar (chains for the chorus), piano in verse
 *            2 only (its list shorter than the song: it loops into silence). T6 not used.
 *   edge:    what bar-range edits have to deal with. T1's list full (16 entries), a half-bar break that puts it off
 *            the bar, a REST of its own length, 76 bars (past the 64-bar window). T2 3/4-bar patterns in a chain x3,
 *            a plain REST first (it takes the list's last length), a REST of 5 sixteenths, an empty entry. T3 at 1/8
 *            with entry sounds and a 10-bar REST. T4 13 steps at 1/32 (cuts there leave silence no REST fits),
 *            REPS 16. T5 triplets, 7 steps (an odd length). T6 one 2-bar entry that loops under everything.
 *   cc -O2 -ffp-contract=off -w -Ibuild/gen -Ifirmware/src -o build/emu/samples web/emu/samples.c -lm
 *   build/emu/samples average build/emu/samples/average.json */
#include "felucca_web.c"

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
static uint32_t eng(const char *name)
{
    uint32_t e;
    for (e = 0; e < NENGINES; e++)
        if (!strcmp(ENGINES[e]->name, name))
            return e;
    fprintf(stderr, "samples: no engine %s\n", name);
    exit(2);
}
static uint32_t preset(uint32_t e, const char *name)
{
    uint32_t i;
    for (i = 0; i < ENGINES[e]->npresets; i++)
        if (!strcmp(ENGINES[e]->presets[i].name, name))
            return i;
    fprintf(stderr, "samples: no preset %s on %s\n", name, ENGINES[e]->name);
    exit(2);
}
static void sound(uint32_t k, const char *e, const char *p)
{
    uint32_t ei = eng(e);
    if (set_engine_of(&trk[k], ei)) {
        fprintf(stderr, "samples: T%u refused %s\n", k + 1, e);
        exit(2);
    }
    apply_preset_to(&trk[k], preset(ei, p));
}
/* an entry's own sound: {engine + 1, preset} (bank.c snd_of) */
static void ent_sound(uint32_t k, uint32_t en, const char *e, const char *p)
{
    uint32_t ei = eng(e);
    lists.snd[k][en][0] = (uint8_t)(ei + 1u);
    lists.snd[k][en][1] = (uint8_t)preset(ei, p);
}

/* ---- the pattern being written into track k ---- */
static uint32_t K;
static void pat_begin(uint32_t k, uint32_t len, uint32_t div)
{
    uint32_t i;
    K = k;
    trk_pid[k] = 0;                                /* (these steps a new pattern) */
    trk[k].p[P_SLEN] = (int16_t)len;
    trk[k].p[P_SDIV] = (int16_t)div;
    for (i = 0; i < NSTEP; i++)
        step_clear(&trk[k].step[i]);
}
static void note(uint32_t i, uint32_t n, uint32_t vel)          /* a note on step i */
{
    step_t *s = &trk[K].step[i];
    s->note[s->n < 4u ? s->n++ : 3u] = (uint8_t)n;
    s->time = ST_NOTE;
    s->vel = (uint8_t)vel;
}
static void chord(uint32_t i, uint32_t len, const uint8_t *n, uint32_t m)   /* held len steps */
{
    uint32_t j;
    for (j = 0; j < m; j++)
        note(i, n[j], 90);
    for (j = 1; j < len; j++)
        trk[K].step[i + j].time = ST_TIE;
}
enum { KICK = 1, SNARE = 2, CLAP = 4, HATC = 8, HATO = 16, TOM = 32, RIM = 64, BELL = 128 };
static void hit(uint32_t i, uint32_t lanes)
{
    step_t *s = &trk[K].step[i];
    s->hit |= (uint8_t)lanes;
    s->time = ST_NOTE;
    s->vel = 100;
}
static uint8_t pat_end(void)                       /* kept into the bank: its id + 1, as an entry holds it */
{
    uint8_t id;
    if (bank_put(K, NENT - 1u, 0)) {
        fprintf(stderr, "samples: T%u: pattern not kept\n", K + 1);
        exit(2);
    }
    id = lists.ent[K][NENT - 1u][0];
    lists.ent[K][NENT - 1u][0] = 0;
    return id;
}
static uint32_t E;                                 /* the next entry of track K's list */
static void list_begin(uint32_t k) { K = k; E = 0; }
static void put(uint8_t id, uint32_t reps)         /* an entry: id + 1 (or PAT_REST, PAT_REST + n), x reps */
{
    lists.ent[K][E][0] = id;
    lists.ent[K][E][1] = (uint8_t)(reps - 1u);
    E++;
}
static void chain(uint8_t a, uint8_t b, uint32_t reps)   /* a then b, as one entry x reps */
{
    lists.ent[K][E][0] = a;
    lists.ent[K][E][1] = REPS_CHAIN;
    lists.ent[K][E + 1u][0] = b;
    lists.ent[K][E + 1u][1] = (uint8_t)(reps - 1u);
    E += 2u;
}
static uint8_t rest_n(uint32_t sixteenths) { return (uint8_t)(PAT_REST + sixteenths); }
static void end_at(uint32_t num, uint32_t den)     /* ((fork, LENGTH) the last entry put: its last pass (a chain's
                                                    * round) ends after num/den of its steps */
{
    uint32_t b0, b1;
    (void)ent_block(K, E - 1u, &b0, &b1);
    lists.end[K][E - 1u] = (uint16_t)(blk_round(K, b0, b1, 0) * num / den);
}
static void lists_fresh(void)                     /* no lists, every track without steps (else ent_go keeps the last pattern made as a new one) */
{
    uint32_t k;
    lists_clear();
    for (k = 0; k < NTRK; k++)
        track_defaults_steps(&trk[k]);
}

/* A minor */
enum { A1 = 33, C2 = 36, D2 = 38, E2 = 40, F1 = 29, G1 = 31, A2 = 45 };

static void average(void)
{
    uint8_t hats, beat_v, beat_c, fill, bass_v, bass_c, pad_v, pad_c1, pad_c2, lead1, lead2, keys;
    uint32_t i;
    static const uint8_t AM[] = {57, 60, 64}, FM[] = {57, 60, 65}, CM[] = {55, 60, 64}, GM[] = {55, 59, 62},
                         EM[] = {56, 59, 64};
    strcpy(proj_name, "AVERAGE SONG");
    song.g[G_BPM] = 110;
    sound(0, "DRUM", "STUDIO KIT");
    sound(1, "ANALOG", "SUB BASS");
    sound(2, "FM6", "PAD");
    sound(3, "LOFI", "PULSE LD");
    sound(4, "SAMPLE", "PIANO");

    /* T1 drums, a bar each */
    pat_begin(0, 16, 2);
    for (i = 0; i < 16u; i += 2u)
        hit(i, HATC);
    hit(0, KICK);
    hats = pat_end();
    pat_begin(0, 16, 2);
    for (i = 0; i < 16u; i += 2u)
        hit(i, HATC);
    hit(0, KICK), hit(8, KICK), hit(10, KICK), hit(4, SNARE), hit(12, SNARE);
    beat_v = pat_end();
    pat_begin(0, 16, 2);
    for (i = 0; i < 16u; i += 2u)
        hit(i, i % 4u == 2u ? HATO : HATC);
    hit(0, KICK), hit(6, KICK), hit(8, KICK), hit(4, SNARE | CLAP), hit(12, SNARE | CLAP);
    beat_c = pat_end();
    pat_begin(0, 16, 2);
    hit(0, KICK | HATC), hit(4, SNARE), hit(8, TOM), hit(10, TOM), hit(12, SNARE), hit(13, SNARE), hit(14, SNARE),
        hit(15, SNARE | CLAP);
    fill = pat_end();

    /* T2 bass, 2 bars: Am F (verse), F G (chorus) */
    pat_begin(1, 32, 2);
    note(0, A1, 110), note(3, A1, 90), note(6, A2, 90), note(10, A1, 90), note(12, C2, 90);
    note(16, F1, 110), note(19, F1, 90), note(22, F1 + 12, 90), note(26, F1, 90), note(28, G1, 90);
    bass_v = pat_end();
    pat_begin(1, 32, 2);
    note(0, F1, 110), note(4, F1, 90), note(8, F1 + 12, 90), note(12, F1, 90);
    note(16, G1, 110), note(20, G1, 90), note(24, G1 + 12, 90), note(28, D2, 90);
    bass_c = pat_end();

    /* T3 pad, 4 bars: a chord a bar */
    pat_begin(2, 64, 2);
    chord(0, 16, AM, 3), chord(16, 16, FM, 3), chord(32, 16, CM, 3), chord(48, 16, GM, 3);
    pad_v = pat_end();
    pat_begin(2, 64, 2);
    chord(0, 16, FM, 3), chord(16, 16, CM, 3), chord(32, 16, GM, 3), chord(48, 16, AM, 3);
    pad_c1 = pat_end();
    pat_begin(2, 64, 2);
    chord(0, 16, FM, 3), chord(16, 16, CM, 3), chord(32, 16, GM, 3), chord(48, 16, EM, 3);
    pad_c2 = pat_end();

    /* T4 lead, 4 bars each, the chorus's tune */
    {
        static const uint8_t L1[][2] = {{0, 72}, {4, 72}, {6, 74}, {8, 76}, {12, 74}, {16, 72}, {20, 69}, {24, 67},
                                        {28, 69}, {32, 71}, {36, 72}, {40, 74}, {44, 71}, {48, 69}, {56, 64}},
                             L2[][2] = {{0, 72}, {4, 72}, {6, 74}, {8, 76}, {12, 79}, {16, 76}, {20, 74}, {24, 72},
                                        {28, 74}, {32, 71}, {36, 74}, {40, 76}, {44, 74}, {48, 68}, {56, 64}};
        pat_begin(3, 64, 2);
        for (i = 0; i < sizeof L1 / sizeof L1[0]; i++)
            note(L1[i][0], L1[i][1], 100);
        lead1 = pat_end();
        pat_begin(3, 64, 2);
        for (i = 0; i < sizeof L2 / sizeof L2[0]; i++)
            note(L2[i][0], L2[i][1], 100);
        lead2 = pat_end();
    }

    /* T5 piano, 2 bars of eighths: Am, F */
    {
        static const uint8_t ARP[] = {57, 60, 64, 69, 64, 60, 64, 60};
        pat_begin(4, 32, 2);
        for (i = 0; i < 8u; i++)
            note(2u * i, ARP[i], 80), note(16u + 2u * i, ARP[i] - (ARP[i] == 64u ? 0u : ARP[i] == 69u ? 4u : 3u), 80);
        keys = pat_end();
    }

    lists_fresh();
    /*            INTRO 4   VERSE 8              CHORUS 8             VERSE 8              CHORUS 8             OUTRO 4 */
    list_begin(0), put(hats, 4), put(beat_v, 7), put(fill, 1), put(beat_c, 7), put(fill, 1), put(beat_v, 7),
        put(fill, 1), put(beat_c, 7), put(fill, 1), put(hats, 4);
    list_begin(1), put(PAT_REST, 2), put(bass_v, 4), put(bass_c, 4), put(bass_v, 4), put(bass_c, 4), put(bass_v, 2),
        end_at(1, 2);                                /* ((fork, half bars) the bass out for the last bar: x1.5) */
    list_begin(2), put(pad_v, 3), chain(pad_c1, pad_c2, 1), put(pad_v, 2), chain(pad_c1, pad_c2, 1), put(pad_v, 1);
    list_begin(3), put(PAT_REST, 3), chain(lead1, lead2, 1), put(PAT_REST, 2), chain(lead1, lead2, 1), put(lead1, 1);
    list_begin(4), put(PAT_REST, 10), put(keys, 4);   /* (silent until verse 2; then it loops: silent to the end) */
}

static void edge(void)
{
    uint8_t beat, fill, brk, a1, a2, a3, p1, p2, l13, t12, t7, perc;
    uint32_t i;
    static const uint8_t AM[] = {57, 60, 64}, DM[] = {57, 62, 65};
    strcpy(proj_name, "EDGE CASES");
    song.g[G_BPM] = 96;
    sound(0, "DRUM", "TIGHT KIT");
    sound(1, "ANALOG", "ACID");
    sound(2, "FM6", "PAD");
    sound(3, "LOFI", "ARP 8BIT");
    sound(4, "SAMPLE", "KOTO");
    sound(5, "DRUM", "PERC KIT");

    /* T1: a bar, a fill, a half-bar break */
    pat_begin(0, 16, 2);
    for (i = 0; i < 16u; i += 2u)
        hit(i, HATC);
    hit(0, KICK), hit(7, KICK), hit(8, KICK), hit(4, SNARE), hit(12, SNARE);
    beat = pat_end();
    pat_begin(0, 16, 2);
    hit(0, KICK), hit(4, SNARE), hit(6, TOM), hit(8, TOM), hit(10, SNARE), hit(12, SNARE), hit(14, SNARE | CLAP);
    fill = pat_end();
    pat_begin(0, 8, 2);
    hit(0, KICK | HATO), hit(3, RIM), hit(4, SNARE), hit(6, RIM);
    brk = pat_end();

    /* T2: three 12-step (3/4 bar) acid patterns */
    {
        static const uint8_t N1[] = {A1, 0, A2, A1, 0, C2, 0, A1, D2, 0, A2, E2}, N2[] = {F1, 0, F1 + 12, F1, 0, A1, 0, F1, C2, 0, F1, G1},
                             N3[] = {E2, E2, 0, E2 - 12, 0, G1 + 12, 0, E2, D2, 0, C2, 0};
        const uint8_t *N[3] = {N1, N2, N3};
        uint8_t *id[3] = {&a1, &a2, &a3};
        uint32_t p;
        for (p = 0; p < 3u; p++) {
            pat_begin(1, 12, 2);
            for (i = 0; i < 12u; i++)
                if (N[p][i])
                    note(i, N[p][i], i % 3u ? 85 : 115);
            *id[p] = pat_end();
        }
    }

    /* T3: 4-bar pads at 1/8 (32 steps) */
    pat_begin(2, 32, 1);
    chord(0, 8, AM, 3), chord(8, 8, DM, 3), chord(16, 8, AM, 3), chord(24, 8, DM, 3);
    p1 = pat_end();
    pat_begin(2, 32, 1);
    chord(0, 16, DM, 3), chord(16, 16, AM, 3);
    p2 = pat_end();

    /* T4: 13 steps at 1/32 */
    {
        static const uint8_t N[13] = {81, 76, 72, 69, 76, 72, 69, 64, 72, 69, 64, 60, 0};
        pat_begin(3, 13, 3);
        for (i = 0; i < 13u; i++)
            if (N[i])
                note(i, N[i], 90);
        l13 = pat_end();
    }

    /* T5: triplets (1/16T): 12 steps (half a bar), 7 steps (odd) */
    pat_begin(4, 12, 5);
    for (i = 0; i < 12u; i += 3u)
        note(i, (uint8_t)(69u + (i / 3u) * 3u), 90);
    t12 = pat_end();
    pat_begin(4, 7, 5);
    note(0, 76, 100), note(2, 72, 80), note(4, 69, 80), note(6, 64, 80);
    t7 = pat_end();

    /* T6: 2 bars of percussion */
    pat_begin(5, 32, 2);
    for (i = 0; i < 32u; i += 4u)
        hit(i + 2u, i % 8u ? BELL : RIM);
    hit(14, TOM), hit(30, TOM | CLAP);
    perc = pat_end();

    lists_fresh();
    /* T1, 16 entries (full), 76 bars; after entry 10 off the bar by half a bar until entry 12 */
    list_begin(0), put(beat, 16), put(fill, 1), put(beat, 8), put(brk, 2), put(beat, 7), put(fill, 1), put(beat, 16),
        put(fill, 1), put(beat, 4), put(brk, 1), put(beat, 3), put(brk, 1), put(beat, 12), put(fill, 1),
        put(rest_n(32), 1), put(beat, 2), end_at(3, 4);   /* ((fork, half bars) x1.75) */
    /* T2: a plain REST first (as long as the list's last: 3/4 bar) x4, a chain x3, a REST of 5 sixteenths, an empty
     * entry (a silent pass), the first pattern x8 */
    list_begin(1), put(PAT_REST, 4), lists.ent[1][E][0] = a1, lists.ent[1][E][1] = REPS_CHAIN, E++,
        lists.ent[1][E][0] = a2, lists.ent[1][E][1] = REPS_CHAIN, E++, put(a3, 3), end_at(1, 3), put(rest_n(5), 1), E++,   /* ((fork) the chain x2+12: inside a1) */
        put(a1, 8);
    /* T3: entry sounds (K2 > SOUND) on two entries, a 10-bar REST */
    list_begin(2), put(p1, 2), put(p2, 1), put(p1, 1), put(rest_n(160), 1), put(p2, 2), end_at(1, 3), put(p1, 1);   /* ((fork) x1+a third) */
    ent_sound(2, 1, "ANALOG", "SOFT PAD");
    ent_sound(2, 2, "GRAIN", "CLOUD PAD");
    ent_sound(2, 5, "FM6", "PAD");                       /* (back to the track's own) */
    /* T4: a REST of its own length first (11 bars), REPS 16, plain RESTs after 1/32 (13 steps each): they start off the
     * sixteenth, so cutting bar 19 out of them leaves silence no REST fits */
    list_begin(3), put(rest_n(176), 1), put(l13, 15), put(PAT_REST, 8), put(l13, 16),
        put(rest_n(64), 2);
    /* T5: triplets, short list: it loops */
    list_begin(4), put(t12, 8), put(t7, 6), put(t12, 4);
    /* T6: one entry, loops under the whole song */
    list_begin(5), put(perc, 1);
}

static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static void b64(FILE *f, const uint8_t *s, uint32_t n)
{
    uint32_t i;
    for (i = 0; i < n; i += 3u) {
        uint32_t v = (uint32_t)s[i] << 16 | (i + 1u < n ? (uint32_t)s[i + 1u] << 8 : 0u) | (i + 2u < n ? s[i + 2u] : 0u);
        fputc(B64[v >> 18 & 63u], f);
        fputc(B64[v >> 12 & 63u], f);
        fputc(i + 1u < n ? B64[v >> 6 & 63u] : '=', f);
        fputc(i + 2u < n ? B64[v & 63u] : '=', f);
    }
}
/* worklet.js STORE_AREAS: the sectors that hold something */
static void dump(FILE *f)
{
    static const uint32_t AREA[3][2] = {{0x97000, 0xE0000}, {0xE5000, 0xE9000}, {0xEA000, 0x100000}};
    uint32_t a, off, i, first = 1;
    fputc('{', f);
    for (a = 0; a < 3u; a++)
        for (off = AREA[a][0]; off < AREA[a][1]; off += 4096u) {
            for (i = 0; i < 4096u && nor[off + i] == 0xFFu; i++)
                ;
            if (i == 4096u)
                continue;
            fprintf(f, "%s\"%u\":\"", first ? "" : ",", off);
            b64(f, nor + off, 4096u);
            fputc('"', f);
            first = 0;
        }
    fputs("}\n", f);
}

int main(int argc, char **argv)
{
    static uint8_t ent[NTRK][NENT][2], snd[NTRK][NENT][2];
    static uint16_t endv[NTRK][NENT];
    uint32_t k, ok;
    FILE *f;
    int av;
    if (argc < 3 || (strcmp(argv[1], "average") && strcmp(argv[1], "edge")))
        return 2;
    av = !strcmp(argv[1], "average");
    web_nor_erase();
    web_boot();
    render(600);
    if (av)
        average();
    else
        edge();
    memcpy(ent, lists.ent, sizeof ent);
    memcpy(snd, lists.snd, sizeof snd);
    memcpy(endv, lists.end, sizeof endv);
    for (k = 0; k < NTRK; k++)
        if (lists.ent[k][0][0])
            (void)ent_go(k, 0);
    lists.song = 1;
    sel_set(1);
    render(16000);
    if (!(as.writes >= 1u && as.saved == autosave_sig())) {
        fprintf(stderr, "samples: the autosave did not write\n");
        return 1;
    }
    if (!(f = fopen(argv[2], "wb")))
        return 2;
    dump(f);
    fclose(f);

    /* a fresh device on that flash: the same lists */
    {
        static uint8_t keep[sizeof nor];
        memcpy(keep, nor, sizeof nor);
        web_nor_erase();
        memcpy(nor, keep, sizeof nor);
        web_boot();
        render(600);
        ok = !memcmp(ent, lists.ent, sizeof ent) && !memcmp(snd, lists.snd, sizeof snd) &&
             !memcmp(endv, lists.end, sizeof endv) && lists.song == 1u;
        printf("samples: %s: %s, %u bars, %u BPM, lists %s\n", argv[1], proj_name, tl_song_bars(),
               (unsigned)song.g[G_BPM], ok ? "loaded back the same" : "NOT the same after a reload");
        for (k = 0; k < NTRK; k++) {
            uint32_t e;
            printf("  T%u %-7s", k + 1, ENGINES[trk[k].eng_req % NENGINES]->name);
            for (e = 0; e < NENT; e++)
                if (lists.ent[k][e][0] || e + 1u < NENT && lists.ent[k][e + 1u][0])
                    printf(" %u%s%u", lists.ent[k][e][0], lists.ent[k][e][1] == REPS_CHAIN ? ">" : "x",
                           lists.ent[k][e][1] == REPS_CHAIN ? 0u : lists.ent[k][e][1] + 1u),
                    lists.end[k][e] ? printf("e%u", lists.end[k][e]) : 0;
            printf("\n");
        }
        return !ok;
    }
}
