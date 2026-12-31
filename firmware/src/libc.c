/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* The few libc routines the compiler may call implicitly (struct copies,
 * zeroing). Freestanding: no other libc. */
void *memset(void *d, int c, unsigned n)
{
    unsigned char *p = d;
    if (((unsigned)p & 3u) == 0) {
        unsigned v = (c & 255u) * 0x01010101u;
        for (; n >= 16; n -= 16, p += 16)
            ((unsigned *)p)[0] = v, ((unsigned *)p)[1] = v, ((unsigned *)p)[2] = v, ((unsigned *)p)[3] = v;
    }
    while (n--)
        *p++ = (unsigned char)c;
    return d;
}

void *memcpy(void *d, const void *s, unsigned n)
{
    unsigned char *p = d;
    const unsigned char *q = s;
    if ((((unsigned)p | (unsigned)q) & 3u) == 0)
        for (; n >= 16; n -= 16, p += 16, q += 16) {
            const unsigned *f = (const unsigned *)q;
            unsigned a = f[0], b = f[1], c = f[2], e = f[3], *t = (unsigned *)p;
            t[0] = a, t[1] = b, t[2] = c, t[3] = e;
        }
    while (n--)
        *p++ = *q++;
    return d;
}

void *memmove(void *d, const void *s, unsigned n)   /* (as memcpy, the two free to overlap) */
{
    unsigned char *p = d;
    const unsigned char *q = s;
    if (p < q)
        while (n--)
            *p++ = *q++;
    else
        while (n--)
            p[n] = q[n];
    return d;
}

int memcmp(const void *a, const void *b, unsigned n)
{
    const unsigned char *p = a, *q = b;
    for (; n; n--, p++, q++)
        if (*p != *q)
            return *p - *q;
    return 0;
}

/* decimal with an optional fixed point: fmt_fix(buf, -63, 1) -> "-6.3" */
static void fmt_fix(char *b, int32_t v, int decimals)
{
    char t[12];
    int n = 0, neg = v < 0, i;
    uint32_t u = (uint32_t)(neg ? -v : v);
    do {
        t[n++] = (char)('0' + u % 10u);
        u /= 10u;
        if (n == decimals)
            t[n++] = '.';
    } while (u || n <= decimals);
    if (neg)
        t[n++] = '-';
    for (i = 0; i < n; i++)
        b[i] = t[n - 1 - i];
    b[n] = 0;
}

static uint32_t rng_state = 0x1234567u;
static uint32_t rng(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}
