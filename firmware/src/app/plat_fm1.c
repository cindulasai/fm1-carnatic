/* SPDX-License-Identifier: GPL-3.0-only */
/* AMB-1 platform on the FM-1: plat.h over Felucca's HAL, panel map, USB rings and storage.
 * Part of the unity build (amb.c), after the HAL, usb.c, storage.c and panel.c. */

uint32_t plat_ms(void) { return fm1_ms; }

uint32_t plat_buttons(void)
{
    uint32_t raw = fm1_in.buttons, out = 0, i;
    for (i = 0; i < NB; i++)
        if (raw & (1u << panel.btn[i]))
            out |= 1u << i;
    return out;
}

uint32_t plat_keys(void) { return fm1_in.notes & ((1u << NKEYS) - 1u); }

int32_t plat_enc(int role)
{
    if (role < 0 || role >= NE)
        return 0;
    return fm1_enc_take(panel.enc[role]) * panel.dir[role];
}

#include "master.h"
static volatile uint32_t master_q12 = MASTER_START;
static volatile uint16_t master_raw;                 /* the knob, 0..1023, before the curve */
uint32_t plat_master(void) { return master_q12; }
uint32_t plat_master_raw(void) { return master_raw; }

/* LEDs: the picture is built off-line and copied one byte per column (Felucca: clearing
 * and relighting would let the 10 kHz scan catch the dark gap and flicker) */
static uint8_t led_pos[FM1_NKEY];
static void led_pos_init(void)
{
    uint32_t id, p, r;
    for (id = 0; id < FM1_NKEY; id++) {
        led_pos[id] = 0xFF;
        for (p = 0; p < FM1_NCOL; p++)
            for (r = 1; r < 5u; r++)
                if (FM1_KEYMAP[r][p] == (int8_t)id)
                    led_pos[id] = (uint8_t)((p << 3) | r);
    }
}
/* Glow: every button not lit is lit dim, on one scan frame in GLOW_DIV (the HAL's fm1_led_dim) */
#define GLOW_DIV 4u
static uint8_t glow_on = 1;
void plat_glow(int on) { glow_on = (uint8_t)(on != 0); }
/* PLAY has two LEDs: its red at the button's own position, a green at the keyless matrix position
 * column 8, row PA5 (found on the device). Green, unless recording. */
static uint8_t play_red;
void plat_play_red(int red) { play_red = (uint8_t)(red != 0); }
/* (1.1) the screen asleep and awake (the sleep timer), by the panel's own commands: DISPOFF and SLPIN, then SLPOUT
 * and DISPON. Not by the backlight: on the FM-1, PA2 high (the light off) took the panel and the panel scan down with
 * it, so no button woke it and the screen stayed dark after waking (the 1.1 candidate, found on the device). PA2 is
 * left as fm1_lcd_hw_init leaves it; asleep, the panel shows black under its light. The ST7789V wants 120 ms between
 * SLPIN and SLPOUT either way round, and 5 ms after SLPOUT before the next command */
static uint8_t screen_on = 1;                    /* (lcd_init leaves it awake) */
static uint32_t screen_t;                        /* fm1_ms at the last SLPIN or SLPOUT */
void plat_screen(int on)
{
    uint32_t gone;
    on = on != 0;
    if (on == screen_on)
        return;
    gone = fm1_ms - screen_t;
    if (screen_t && gone < 125u)
        fm1_delay_ms(125u - gone);
    if (on) {
        lcd_cmd(0x11);                           /* SLPOUT */
        fm1_delay_ms(10);
        lcd_cmd(0x29);                           /* DISPON */
    } else {
        lcd_cmd(0x28);                           /* DISPOFF */
        lcd_cmd(0x10);                           /* SLPIN */
    }
    screen_on = (uint8_t)on;
    screen_t = fm1_ms;
}
void plat_leds(uint32_t buttons, uint32_t keys)
{
    uint8_t nl[FM1_NCOL] = {0}, dl[FM1_NCOL] = {0};
    uint32_t i, c;
    for (i = 0; i < NB + NKEYS; i++) {
        uint32_t id = i < NB ? panel.btn[i] : 14u + (i - NB);
        int on = i < NB ? (buttons >> i) & 1u : (keys >> (i - NB)) & 1u;
        uint8_t q = led_pos[id];
        if (i == B_PLAY && !play_red)            /* PLAY's green LED instead (keyless position col 8, row PA5) */
            q = (uint8_t)((8u << 3) | 1u);
        if (q == 0xFF)
            continue;
        if (on)
            nl[q >> 3] |= (uint8_t)(1u << (q & 7u));
        else if (i < NB && glow_on)
            dl[q >> 3] |= (uint8_t)(1u << (q & 7u));
    }
    for (c = 0; c < FM1_NCOL; c++) {
        fm1_led[c] = nl[c];
        fm1_led_dim[c] = dl[c];
    }
    fm1_led_dim_div = glow_on ? GLOW_DIV : 0u;
}

/* MIDI: Felucca's rings carry 4-byte USB-MIDI event packets, byte 0 = cable / CIN */
int plat_midi_in(uint32_t *pkt)
{
    if (mi_r == mi_w)
        return 0;
    *pkt = midi_in_q[mi_r % MQ];
    mi_r++;
    return 1;
}
void plat_midi_out(uint32_t pkt) { midi_out_event(pkt); }

int plat_store_load(uint32_t obj, void *dst, uint32_t max) { return flash_ok ? st_load(obj, dst, max) : -1; }
int plat_store_save(uint32_t obj, const void *src, uint32_t len) { return flash_ok ? st_save(obj, src, len) : -9; }

int plat_store_load_copy(uint32_t obj, uint32_t copy, void *dst, uint32_t max, uint32_t *seq)
{ return flash_ok ? st_load_copy(obj, copy, dst, max, seq) : PLAT_STORE_READ_ERROR; }
int plat_store_save_copy(uint32_t obj, uint32_t copy, const void *src, uint32_t len)
{ return flash_ok ? st_save_copy(obj, copy, src, len) : -9; }

int plat_song(int place, uint32_t *info, uint32_t *secs)
{
    if (!flash_ok) return 0;
    st_songs();
    if (!st_song_blocks(place)) return 0;
    *info = st_song[place].info, *secs = st_song[place].secs;
    return 1;
}
int plat_song_load(int place, void *dst, uint32_t max) { return flash_ok ? st_song_load(place, dst, max) : -1; }
int plat_song_blocks(int place) { return flash_ok ? (st_songs(), st_song_blocks(place)) : 0; }
int plat_songs_room(void) { uint8_t map[6]; return flash_ok ? st_songs_free(map) : 0; }
int plat_song_drop(int place) { return flash_ok ? st_song_drop(place) : -9; }
int plat_song_save(int place, uint32_t info, uint32_t secs, const void *const part[3], const uint32_t size[3])
{ return flash_ok ? st_song_save(place, info, secs, part, size) : -9; }
int plat_songs_clear(void) { return flash_ok ? st_songs_clear() : -9; }

int plat_store_noted(uint32_t obj, uint32_t *used, void (*each)(uint32_t))
{
    uint32_t base, n = 0;
    int v = flash_ok ? st_tail(obj, &base, &n, each) : -2;
    *used = n * 100u / ST_TAIL_N;
    return v;
}
int plat_store_note(uint32_t obj, uint32_t v) { return flash_ok ? st_tail_add(obj, v) : -9; }

static volatile uint32_t audio_cpu_pct, audio_xruns, audio_cpu_peak;
uint32_t plat_cpu_pct(void) { return audio_cpu_pct; }
uint32_t plat_cpu_peak(void) { return audio_cpu_peak; }
static int32_t batt_q5 = -1;                         /* x 32 */
int32_t plat_battery(void) { return batt_q5 < 0 ? -1 : (batt_q5 + 16) / 32; }
int plat_usb_power(void) { return usb.config && !usb.suspended; }
uint32_t plat_xruns(void) { return audio_xruns; }
