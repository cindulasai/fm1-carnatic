/* SPDX-License-Identifier: GPL-3.0-only */
/* VIOLIN 2, the lead violin's first preset: slices of a real violin (violin2_data.h), blended between the two nearest
 * pitches and stepped slowly through the moments of a bow, with a little bow noise. */
#include "violin2_data.h"
#ifndef V2_GAIN
#define V2_GAIN 0.18f
#endif
static struct { int on, zone, dir, frame; float ph, mix, pos, lp, hiss, bite, hz, low, env; } v2;
static void slice_reset(void)
{
    int on = v2.on;
    v2.ph = v2.mix = v2.pos = v2.lp = v2.hiss = v2.bite = v2.hz = v2.low = v2.env = 0.0f;
    v2.zone = v2.frame = 0;
    v2.on = on, v2.dir = 1;
}

static float v2_read(const int16_t *t, float at)
{
    int i = (int)at;
    float f = at - (float)i;
    return (float)t[i & (V2_N - 1)] + f * (float)(t[(i + 1) & (V2_N - 1)] - t[i & (V2_N - 1)]);
}

/* body: the pitch the slices are picked at (a viola: the note a fifth up, so its body is a fifth lower); air: bow noise */
V2_FAR_CODE static float slice_violin(float hz, float body, float env, float vel, uint32_t *rs, int n, float air)
{
    float at, a, b, y, noise;
    if ((n & 31) == 0) {
        float l = fm_log2f(fm_clampf(body, 100.0f, 1600.0f));
        int z = 0;
        while (z < V2_ZONES - 2 && l >= V2_ROOT[z + 1])
            z++;
        v2.zone = z;
        v2.mix = fm_clampf((l - V2_ROOT[z]) / (V2_ROOT[z + 1] - V2_ROOT[z]), 0.0f, 1.0f);
        v2.pos += (float)v2.dir * (32.0f / VX_SR) * 2.5f;          /* a new moment of the bow every 0.4 s, there and back */
        if (v2.pos >= (float)(V2_FRAMES - 1))
            v2.pos = (float)(V2_FRAMES - 1), v2.dir = -1;
        else if (v2.pos <= 0.0f)
            v2.pos = 0.0f, v2.dir = 1;
        v2.frame = (int)v2.pos < V2_FRAMES - 2 ? (int)v2.pos : V2_FRAMES - 2;
        if (n == 0)
            v2.bite = 1.0f;
    }
    v2.hz = env < 1e-3f ? hz : v2.hz + 0.02f * (hz - v2.hz);      /* (the finger slides: about 1 ms, so a gamaka is followed) */
    v2.env += 0.0012f * (env - v2.env);                            /* a bow takes about 20 ms to set the string going */
    v2.ph += v2.hz * ((float)V2_N / VX_SR);
    if (v2.ph >= (float)V2_N)
        v2.ph -= (float)V2_N;
    at = v2.ph;
    b = v2.pos - (float)v2.frame;
    a = v2_read(V2_TAB[v2.zone][v2.frame], at);
    a += b * (v2_read(V2_TAB[v2.zone][v2.frame + 1], at) - a);
    y = v2_read(V2_TAB[v2.zone + 1][v2.frame], at);
    y += b * (v2_read(V2_TAB[v2.zone + 1][v2.frame + 1], at) - y);
    y = (a + v2.mix * (y - a)) * (1.0f / 10000.0f);
    v2.lp += fm_clampf(0.62f + 0.25f * vn_now.edge, 0.2f, 1.0f) * (y - v2.lp);   /* (a sweet top: about 7 kHz) */
    v2.low = fm_flush(v2.low + 0.12f * (y - v2.low));                          /* BODY: the wood under the tone */
    y = v2.lp + 0.6f * vn_now.body * (v2.low - 0.3f * v2.lp);
    v2.bite = fm_flush(v2.bite * 0.9993f);
    noise = lrand(rs);
    v2.hiss += 0.35f * (noise - v2.hiss);                          /* bow hair: the noise between 2 and 7 kHz */
    noise = v2.hiss - noise * 0.15f;
    y = y * (1.0f + 0.35f * vn_now.stroke * v2.bite) + noise * air * (0.012f + 0.09f * v2.bite)    /* BOW: how it bites */
         * fm_maxf(0.2f, 1.0f + vn_now.rosin);
    return V2_GAIN * y * v2.env * (0.35f + 0.65f * vel);
}

V2_FAR_CODE static float viola_slice(float hz)
{
    if (!(lb.n & 31))
        violin_glide(&lb);
    return 0.9f * slice_violin(hz, hz * 1.5f, ld.env, ld.vel, &lb.rs, lb.n++, 0.2f);
}
