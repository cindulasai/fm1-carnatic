/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Host test of firmware/src/storage.c against a simulated NOR flash:
 * erase -> 0xFF, program can only clear bits, page writes must not wrap. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static uint8_t nor[0x100000];
static int fail_after = -1;            /* torn-write injection: stop after N programs */

static int st_read(uint32_t off, void *dst, uint32_t n) { memcpy(dst, nor + off, n); return 0; }
static int st_erase(uint32_t off) { memset(nor + off, 0xFF, 4096); return 0; }
static int st_prog(uint32_t off, const void *src, uint32_t n)
{
    const uint8_t *s = src;
    uint32_t i;
    if (fail_after == 0)
        return -9;
    if (fail_after > 0)
        fail_after--;
    if ((off & 0xFFu) + n > 256u) {
        printf("page wrap at %#x\n", off);
        exit(1);
    }
    for (i = 0; i < n; i++)
        nor[off + i] &= s[i];
    return 0;
}
#include "../firmware/hal/fm1_flash_guard.h"
#include "../firmware/src/app/plat.h"     /* AMB-1: the object map */
#include "../firmware/src/storage.c"
#define OBJ_PROJECT0 OBJ_PROJ                  /* AMB-1 has two objects: the project and the panel */
#define OBJ_SETTINGS OBJ_PANEL

static int check(const char *what, int ok)
{
    printf("%-46s %s\n", what, ok ? "ok" : "FAIL");
    return ok ? 0 : 1;
}

int main(void)
{
    char a[600], b[600], got[600];
    int bad = 0, n;
    uint32_t seq;
    memset(nor, 0xFF, sizeof nor);
    memset(a, 'A', sizeof a);
    memset(b, 'B', sizeof b);
    {   /* isolation: the app driver may touch exactly the sectors storage.c uses, nothing else */
        uint32_t used[2 * OBJ_NOBJ + ST_BLOCKS], u = 0, o, c, s, hits = 0, wrong = 0, dup = 0, lowapp = 0;
        for (o = 0; o < OBJ_NOBJ; o++)
            for (c = 0; c < 2; c++) {
                uint32_t v = st_sector(o, c), i;
                for (i = 0; i < u; i++)
                    dup += used[i] == v;
                used[u++] = v;
                lowapp += v < 0x93000u;                 /* the package's app region ends here */
                wrong += !FL_STORE_OK(v, ST_SECTOR) || (v & 0xFFFu);
            }
        for (o = 0; o < ST_BLOCKS; o++) {
            uint32_t v = ST_SONG_AT + o * ST_SECTOR, i;
            for (i = 0; i < u; i++)
                dup += used[i] == v;
            used[u++] = v;
            wrong += !FL_STORE_OK(v, ST_SECTOR);
        }
        for (s = 0; s < 0x100000u; s += ST_SECTOR) {
            uint32_t i, mine = 0;
            for (i = 0; i < u; i++)
                mine |= used[i] == s;
            hits += mine;
            wrong += (FL_STORE_OK(s, ST_SECTOR) != 0) != (mine != 0);
        }
        bad += check("every object sector is inside the allow-list", wrong == 0);
        bad += check("no two objects share a sector", dup == 0);
        bad += check("no object sector is in the app image", lowapp == 0);
        bad += check("allow-list covers exactly the used sectors", hits == u && u == 2 * OBJ_NOBJ + ST_BLOCKS);
        bad += check("allow-list refuses wrap and overflow",
                     !FL_STORE_OK(0x97000u, 0xFFFFFFFFu) && !FL_STORE_OK(0xFFFFFFFFu, 2u) &&
                     !FL_STORE_OK(0x9E000u, 0x2000u) && !FL_STORE_OK(0xFD000u, 0x2000u));
    }
    {   /* songs: they share the sectors, as many as fit; a power cut at every single step leaves the others whole */
        static uint8_t x[PLAT_SONG_MAX], y[PLAT_SONG_MAX], back[PLAT_SONG_MAX], was[sizeof nor];
        static uint32_t len[PLAT_SONGS];
        uint32_t i, ok = 1, r = 1;
        uint8_t map[6];
        int p, cut;
#define SAVE(p, b, n) st_song_save(p, (uint32_t)(p), 60, (const void *const[3]){b, (b) + (n) / 3, (b) + (n) / 2}, \
                                   (const uint32_t[3]){(n) / 3, (n) / 2 - (n) / 3, (n) - (n) / 2})
#define SAME(p, b, n) (st_song_load(p, back, sizeof back) == (int)(n) && !memcmp(back, b, n))
#define GONE(p) (st_song_load(p, back, sizeof back) == -1)
        for (i = 0; i < sizeof x; i++) x[i] = (uint8_t)(i * 7 + i / 256), y[i] = (uint8_t)(i * 13 + 5 + i / 300);
        ok &= GONE(0) && st_songs_free(map) == ST_BLOCKS && ST_BLOCKS == PLAT_SONGS;
        for (p = 0; p < PLAT_SONGS; p++) x[0] = (uint8_t)p, ok &= !SAVE(p, x, 700u + (uint32_t)p * 70u);
        st_song_read = 0;
        for (p = 0; p < PLAT_SONGS; p++) x[0] = (uint8_t)p, ok &= SAME(p, x, 700u + (uint32_t)p * 70u) && st_song[p].info == (uint32_t)p;
        bad += check("a full storage of small songs kept and read back", ok && !st_songs_free(map));
        ok = SAVE(1, y, 600u) == -1 && SAVE(PLAT_SONGS, x, 600u) == -1 && !st_song_drop(9) && SAVE(9, x, PLAT_SONG_MAX + 1u) == -1 && SAVE(9, x, 6000u) == -1;
        x[0] = 1, ok &= SAME(1, x, 770u) && st_songs_free(map) == 1;
        bad += check("no space, no such place or too long: refused, nothing harmed", ok);
        st_songs_clear();
        for (p = 0, ok = 1; p < 20; p++) len[p] = (uint32_t)(p % 5 == 4 ? 9000 : 700 + p * 150), x[0] = (uint8_t)p, ok &= !SAVE(p, x, len[p]);
        memcpy(was, nor, sizeof nor);
        /* 7 deleted, the longest saved in 20 */
        for (cut = 0; cut < 400; cut++) {
            memcpy(nor, was, sizeof nor), st_song_read = 0;
            fail_after = cut;
            int rc = st_song_drop(7);
            if (!rc) rc = SAVE(20, y, PLAT_SONG_MAX);
            int cutoff = fail_after == 0;
            fail_after = -1;
            st_song_read = 0;                  /* (the power back) */
            ok &= SAME(20, y, PLAT_SONG_MAX) || (rc && GONE(20));
            for (p = 0; p < 20; p++) x[0] = (uint8_t)p, ok &= SAME(p, x, len[p]) || (p == 7 && GONE(7));
            /* and it goes on from there: nothing lost, nothing back from the dead */
            st_song_drop(7), st_song_drop(20);
            ok &= !SAVE(21, y, 5000u);
            st_song_read = 0;
            ok &= SAME(21, y, 5000u) && GONE(7) && GONE(20);
            for (p = 0; p < 20; p++) x[0] = (uint8_t)p, ok &= p == 7 || SAME(p, x, len[p]);
            if (!rc && !cutoff) break;
        }
        bad += check("a power cut while deleting or saving leaves the others, and none comes back", ok && cut > 120 && cut < 400);
        /* two thousand saves and deletions of any length; and with the power gone at any moment */
        st_songs_clear();
        memset(len, 0, sizeof len);
        for (ok = 1, cut = 0; cut < 2000; cut++) {
            r = r * 1664525u + 1013904223u;
            uint32_t n = r >> 8 & 3 ? 600 + (r >> 12) % 6000 : 600 + (r >> 12) % (PLAT_SONG_MAX - 600);
            int q = (int)((r >> 4) % PLAT_SONGS), rc;
            fail_after = r >> 28 == 3 ? (int)(r >> 16 & 127) : -1;
            if (len[q]) rc = st_song_drop(q), n = 0;
            else {
                int fits = st_songs_free(map) >= PLAT_SONG_BLOCKS(n);
                for (i = 0; i < n; i += 37) y[i] = (uint8_t)(r >> (i % 24));
                y[0] = (uint8_t)q;
                rc = SAVE(q, y, n);
                ok &= fits ? !rc || fail_after == 0 : rc == -1;
                if (!rc) ok &= SAME(q, y, n);
            }
            fail_after = -1;
            if (rc || cut % 9 == 0) st_song_read = 0;
            if (!rc) len[q] = n;
            for (p = 0; p < PLAT_SONGS; p++) {
                int got = st_song_load(p, back, sizeof back);
                if (rc && p == q) len[p] = got > 0 ? (uint32_t)got : 0;
                ok &= got > 0 ? back[0] == p && got == (int)len[p] : !len[p];
            }
        }
        bad += check("two thousand songs of any length kept and deleted, a power cut now and then", ok);
        p = 0;
        while (!st_song_blocks(p)) p++;
        nor[st_song_off(st_song[p].map, 300)] ^= 4;
        bad += check("a damaged song is refused", GONE(p));
        bad += check("all songs cleared", !st_songs_clear() && st_songs_free(map) == ST_BLOCKS);
        /* a store the first version filled: twenty songs of two sectors, no map */
        for (p = 0, ok = 1; p < 20; p++) {
            st_hdr_t h = {ST_SONG_MAGIC, 0, (uint16_t)p, 3, 6000, 0, {(uint32_t)p, 60}, 0};
            memset(nor + st_block(2 * p), 255, 2 * ST_SECTOR);
            x[0] = (uint8_t)p, h.crc = st_crc32(x, 6000), h.hcrc = st_crc32(&h, sizeof h - 4u);
            memcpy(nor + st_block(2 * p), &h, sizeof h), memcpy(nor + st_block(2 * p) + 256, x, 6000);
        }
        st_song_read = 0;
        for (p = 0; p < 20; p++) x[0] = (uint8_t)p, ok &= SAME(p, x, 6000u);
        ok &= SAVE(20, y, 20000u) == -1 && !st_song_drop(5) && !st_song_drop(6) && !SAVE(5, y, 20000u);      /* (six wanted, two free) */
        st_song_read = 0;
        for (p = 0; p < 20; p++) x[0] = (uint8_t)p, ok &= p == 5 ? SAME(5, y, 20000u) : p == 6 ? GONE(6) : SAME(p, x, 6000u);
        bad += check("the first version's songs are read, and make room", ok);
        st_songs_clear();
    }
    bad += check("empty flash loads nothing", st_load(OBJ_PROJECT0, got, sizeof got) < 0);
    bad += check("save A", st_save(OBJ_PROJECT0, a, sizeof a) == 0);
    bad += check("explicit copy read rejects missing / invalid copy",
                 st_load_copy(OBJ_PROJECT0, 1, got, sizeof got, &seq) == -1 &&
                 st_load_copy(OBJ_PROJECT0, 2, got, sizeof got, &seq) == -1);
    bad += check("explicit committed copy reads A and its sequence",
                 st_load_copy(OBJ_PROJECT0, 0, got, sizeof got, &seq) == (int)sizeof a &&
                 seq == 1 && !memcmp(got, a, sizeof a));
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns A", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    bad += check("save B", st_save(OBJ_PROJECT0, b, sizeof b) == 0);
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns B (newer seq)", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    fail_after = 1;                                  /* payload page 1 written, the rest torn */
    st_save(OBJ_PROJECT0, a, sizeof a);
    fail_after = -1;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("torn save keeps B", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    fail_after = 3;                                  /* all payload pages, header torn */
    st_save(OBJ_PROJECT0, a, sizeof a);
    fail_after = -1;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("header not written keeps B", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    bad += check("save A again", st_save(OBJ_PROJECT0, a, sizeof a) == 0);
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("load returns A", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    nor[st_sector(OBJ_PROJECT0, 0) + ST_PAYLOAD_OFF + 10] ^= 0x01;   /* bit rot in one copy */
    nor[st_sector(OBJ_PROJECT0, 1) + ST_PAYLOAD_OFF + 10] ^= 0x01;
    n = st_load(OBJ_PROJECT0, got, sizeof got);
    bad += check("both copies corrupt -> nothing", n < 0);
    bad += check("other objects untouched", st_load(OBJ_PANEL, got, sizeof got) < 0);
    bad += check("settings save/load",
                 st_save(OBJ_SETTINGS, "hello", 5) == 0 && st_load(OBJ_SETTINGS, got, 5) == 5 && !memcmp(got, "hello", 5));
    bad += check("CRC-32 is zlib's (check value 0xCBF43926)", st_crc32("123456789", 9) == 0xCBF43926u);
    memset(nor, 0xFF, sizeof nor);
    st_save(OBJ_PANEL, a, sizeof a);
    st_save(OBJ_PANEL, b, sizeof b);              /* B is newer, in the other copy */
    {
        st_hdr_t h;
        int cur = st_current(OBJ_PANEL, &h);
        nor[st_sector(OBJ_PANEL, (uint32_t)cur) + ST_PAYLOAD_OFF + 300] ^= 0x10;   /* rot in the newer copy */
    }
    n = st_load(OBJ_PANEL, got, sizeof got);
    bad += check("newer copy rotten -> the older one loads", n == (int)sizeof a && !memcmp(got, a, sizeof a));
    bad += check("save over the rotten copy", st_save(OBJ_PANEL, b, sizeof b) == 0);
    n = st_load(OBJ_PANEL, got, sizeof got);
    bad += check("... loads the new data", n == (int)sizeof b && !memcmp(got, b, sizeof b));
    nor[st_sector(OBJ_PANEL, 0) + 8] ^= 0x01;    /* both headers broken */
    nor[st_sector(OBJ_PANEL, 1) + 8] ^= 0x01;
    bad += check("both headers broken -> nothing", st_load(OBJ_PANEL, got, sizeof got) < 0);
    {   /* AMB-1 map: every object in a data region, none in the sample slots (0xA0000..0xDBFFF), no overlaps */
        uint32_t o, p, ok = 1;
        for (o = 0; o < OBJ_NOBJ; o++) {
            uint32_t a0 = st_sector(o, 0), a1 = st_sector(o, 1) + 4096;
            int in_data = (a0 >= 0x97000 && a1 <= 0xA0000) || (a0 >= 0xDC000 && a1 <= 0xE0000) ||
                          (a0 >= 0xFC000 && a1 <= 0xFF000);
            if (!in_data || a1 - a0 != 8192)
                ok = 0;
            for (p = 0; p < o; p++)
                if (a0 < st_sector(p, 1) + 4096 && st_sector(p, 0) < a1)
                    ok = 0;
        }
        bad += check("objects in data regions, clear of the sample slots", (int)ok);
    }
    printf("%s\n", bad ? "STORAGE TEST FAILED" : "storage test passed");
    return bad != 0;
}
