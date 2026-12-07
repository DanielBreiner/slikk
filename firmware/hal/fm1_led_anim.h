/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* The power-on LED sweep (Felucca 1.1, Discussion #135): its picture, frame by frame. Pure (no hardware): the
 * driver (hal/fm1_input.h fm1_led_anim_start, from the TIMER5 scan) and the browser emulator (web/emu) show it.
 *
 * ((Slikk 0.1) Slikk's own: from the middle out, no longer Felucca's run from left to right.) Two soft lights start
 * on the middle key (D4) and run out to both ends together, each a bright head with a fading tail behind it (toward
 * the middle), then the buttons swell up and settle. In frames of the scan (11 ticks of 100 us, 1.1 ms; ~909 a
 * second), FM1_ANIM_FRAMES in all (~0.70 s):
 *   keys      frames 0..FM1_ANIM_SWEEP (~0.56 s): each head from 1.5 half white keys short of the middle to 8 past
 *             its end of the keyboard, at a steady ~45 half white keys a second (the middle to F3 or G5, 15 of them,
 *             in ~0.33 s). A key by its distance from the middle (FM1_ANIM_X: its place, in half white keys, a black
 *             key between its two whites; FM1_ANIM_MID the middle's);
 *   buttons   frames FM1_ANIM_BTN0..FM1_ANIM_FRAMES (~0.39 .. 0.70 s): together, from dark up to a quarter of lit
 *             (FM1_ANIM_BTN_PK, ~0.55 s) and down to the glow, a level the eye sees fall evenly (an exponential).
 * A key's brightness is 2^-e of lit, e = 0.75 per half white key behind the head (the tail: ~59 % of lit one key
 * back, ~35 % two, ~21, ~12, ~7 %, then the glow: 4..6 keys), 2.5 ahead (a soft front over ~2 keys). Levels, /64
 * of lit (FM1_ANIM_FULL): from 4 /64 up (~6 %) lit frames, fewer down to the glow (the glow under them as well);
 * below that the glow (hal/fm1_input.h fm1_led_dim, ~1/30 of lit) down to ~2 % of lit, dark under it. With `glow`
 * (MENU > LEDS DIM HI / DIM LO: the idle glow) the keys the head has passed keep the glow, the buttons settle on it:
 * the last frame is the idle picture's glow; without (LEDS OFF / INV) all goes dark. A frame at or past
 * FM1_ANIM_FRAMES is that last picture. */
#pragma once
#include <stdint.h>

#define FM1_ANIM_FRAMES 640u      /* the whole sweep, frames (~0.70 s) */
#define FM1_ANIM_SWEEP 512u       /* the head's run (a power of 2) */
#define FM1_ANIM_H0 (-24)         /* a head at frame 0, in 1/16 half white key out from the middle (from FM1_ANIM_SWEEP: H1) */
#define FM1_ANIM_H1 368           /* (Slikk) 15 half white keys out, + 8 past the end */
#define FM1_ANIM_MID 15u          /* (Slikk) the middle key's place (D4, the 14th key): the heads start here */
#define FM1_ANIM_BTN0 352u        /* the buttons: up from here, the peak, down until FM1_ANIM_FRAMES */
#define FM1_ANIM_BTN_PK 496u
#define FM1_ANIM_FULL 64u         /* a level: lit frames /64 */
#define FM1_ANIM_GLOW 0x80u       /* a level's flag: the glow under it */
#define FM1_ANIM_NBTN 14u         /* stock ids 0..13 buttons, 14..40 the keys F3..G5 */
#define FM1_ANIM_NKEY 27u

/* the 27 keys from F3: their place left to right, in half white keys (a black key half way between its whites) */
static const uint8_t FM1_ANIM_X[FM1_ANIM_NKEY] = {0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 11, 12, 14, 15, 16, 17, 18, 19,
                                                  20, 22, 23, 24, 25, 26, 28, 29, 30};
static const uint16_t FM1_ANIM_POW[16] = {1024, 981, 939, 899, 861, 825, 790, 756,   /* 2^(-i/16) x 1024 */
                                          724, 693, 664, 636, 609, 583, 558, 535};

/* 2^(-e/16) of lit, /1024 (e >= 0) */
static uint32_t fm1_anim_bright(int32_t e)
{
    return e >= 176 ? 0u : (uint32_t)FM1_ANIM_POW[e & 15] >> (e >> 4);
}
/* a brightness /1024 as a level: lit frames /64 with the glow under them; under 4 /64 the glow (from ~2 %, or
 * always with `floor`), else dark */
static uint32_t fm1_anim_q(uint32_t b, uint32_t floor)
{
    uint32_t l = (b + 8u) >> 4;
    if (l >= 4u)
        return (l > FM1_ANIM_FULL ? FM1_ANIM_FULL : l) | FM1_ANIM_GLOW;
    return b >= 20u || floor ? FM1_ANIM_GLOW : 0u;
}
/* LED `id` (stock id: 0..13 a button, 14..40 a key) at frame f: its level (0..64 | FM1_ANIM_GLOW) */
static uint32_t fm1_anim_level(uint32_t f, uint32_t id, uint32_t glow)
{
    int32_t e, d;
    if (f >= FM1_ANIM_FRAMES)
        return glow ? FM1_ANIM_GLOW : 0u;
    if (id < FM1_ANIM_NBTN) {
        if (f < FM1_ANIM_BTN0)
            return 0;
        e = f < FM1_ANIM_BTN_PK ? 96 - (int32_t)(f - FM1_ANIM_BTN0) * 64 / (int32_t)(FM1_ANIM_BTN_PK - FM1_ANIM_BTN0)
                                : 32 + (int32_t)(f - FM1_ANIM_BTN_PK) * 48 / (int32_t)(FM1_ANIM_FRAMES - FM1_ANIM_BTN_PK);
        return fm1_anim_q(fm1_anim_bright(e), glow && f >= FM1_ANIM_BTN_PK);   /* 1/64 .. 1/4 .. 1/32 */
    }
    if (id >= FM1_ANIM_NBTN + FM1_ANIM_NKEY)
        return 0;
    d = 16 * ((int32_t)FM1_ANIM_X[id - FM1_ANIM_NBTN] - (int32_t)FM1_ANIM_MID);   /* (Slikk) out from the middle */
    d = FM1_ANIM_H0 + (int32_t)((uint32_t)(FM1_ANIM_H1 - FM1_ANIM_H0) * (f < FM1_ANIM_SWEEP ? f : FM1_ANIM_SWEEP) /
                                FM1_ANIM_SWEEP) - (d < 0 ? -d : d);   /* behind its head */
    e = d >= 0 ? (d * 3) >> 2 : (-d * 5) >> 1;    /* (no division: shifts) */
    return fm1_anim_q(fm1_anim_bright(e), glow && d > 0);
}
