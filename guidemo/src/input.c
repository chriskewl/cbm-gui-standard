#include "gui.h"
#include <cbm.h>

u8 frame;
u8 pal = 1;
u8 blink_on, blink_state, in_saver;
static u8 blink_cnt;
void (*blink_draw)(void);
void (*anim)(void);
u8 sounds = 2, sndvol = 1;
u8 saver_min = 2, saver_kind, saver_col = YELLOW;
u8 joy_on = 1, joy_port = 2, joy_buttons = 1, joy_hold = 4;     /* joy_hold: Hold Time in half seconds, for Left (back) and Fire (menu) alike */
u8 hold_frames(void) { return (u16)frames_per_sec() * joy_hold / 2; }

static u16 idle;
static u8 secfr;
extern const char **cur_keys;

u8 frames_per_sec(void) { return pal ? 50 : 60; }

void waitframe(void)
{
    u8 f = bb_cnt;
    if (bb_mode) { while (f == bb_cnt); return; }   /* the border bars' interrupt holds line 250 */
    while (!(PEEK(0xD012) == 0xFA && !(PEEK(0xD011) & 0x80)));
    while (PEEK(0xD012) == 0xFA);
}

/* ---- sounds: snd.s plays them from the interrupt ---- */
extern u8 snd_req, snd_lev;
static const u8 loud[3] = { 5, 9, 15 };
u8 snd_last, snd_cnt;       /* for the tests: the last sound played, and how many */

void sound(u8 n)
{
    u8 l = loud[sndvol];
    if (!sounds) return;
    if (sounds < 3 && n <= S_BACK) return;    /* only All has Move, Press, Back */
    if (sounds == 1 && n != S_WARN && n != S_ALERT) return;   /* Warnings: only problems, and what needs you */
    snd_last = n; ++snd_cnt;
    if (n == S_MOVE) l = l * 2 / 3;           /* it plays the most, so it's softer */
    snd_lev = l;
    snd_req = n;
}

void blink_start(void)
{
    blink_on = 1; blink_state = 1; blink_cnt = 0;
    if (blink_draw) blink_draw();
}

void tick(void)
{
    ++frame;
    if (in_saver) return;
    if (msg_timer && !dimmed) {
        if (--msg_timer == 0) msg_clear();
    }
    if (blink_on) {
        if (++blink_cnt >= (pal ? 17 : 20)) {
            blink_cnt = 0; blink_state ^= 1;
            if (blink_draw) blink_draw();
        }
    }
    if (anim) anim();
}

void waitframes(u8 n)
{
    while (n--) { waitframe(); tick(); }
}

/* ---- joystick ---- */
static u8 jlast, jrep, fire_t, b2last, b3last;
u8 joy_b2, joy_b3;      /* live button states for the test box */
u8 joy_raw;             /* live stick bits (1 = pressed): up down left right fire */

static void read_pots(void)
{
    u8 x, y, i, l;
    __asm__("sei");
    POKE(0xDC00, joy_port == 2 ? 0xBF : 0x7F);   /* PA7 = port 2 pots, PA6 = port 1 */
    for (i = 0; i < 48; ++i) { l = PEEK(0xD012); while (PEEK(0xD012) == l) ; }   /* 3 ms at any CPU speed */
    x = PEEK(0xD419); y = PEEK(0xD41A);
    POKE(0xDC00, 0x7F);
    __asm__("cli");
    joy_b2 = x < 0x80; joy_b3 = y < 0x80;
}

/* the stick and buttons as they are right now */
void joyscan(void)
{
    u8 j = ~PEEK(joy_port == 2 ? 0xDC00 : 0xDC01) & 0x1F;
    if (joy_port == 1 && PEEK(0xC5) != 64) j = 0;   /* port 1 shares the keyboard lines */
    joy_raw = j;
    if (joy_buttons > 1) read_pots(); else joy_b2 = joy_b3 = 0;
}

/* after a screen that reads the stick itself: wait until everything is let go, so the press that
   closed it isn't also a RETURN or Back on the next screen. A button stuck down can't hold this
   up for more than 3 seconds, and doesn't count as a new press afterwards */
void joy_settle(void)
{
    u8 n;
    for (n = 150; n; --n) {
        joyscan();
        if (!((joy_raw & 0x1F) | joy_b2 | joy_b3)) break;
        waitframe(); tick();
    }
    jlast = joy_raw & 0x0F; jrep = 18;
    b2last = joy_b2; b3last = joy_b3;
    fire_t = (joy_raw & 0x10) ? 255 : 0;
}

static u8 joy_key(void)
{
    u8 j, d, k = 0;
    if (!joy_on) return 0;
    joyscan();
    j = joy_raw;
    d = j & 0x0F;
    if (d) {
        if (d != jlast) { jrep = 18; jlast = d; k = 1; }
        else if (--jrep == 0) { jrep = 4; k = 1; }
        if (k) {
            idle = 0;
            if (d & 1) return K_UP;
            if (d & 2) return K_DOWN;
            if (d & 4) return K_LEFT;
            return K_RIGHT;
        }
    } else jlast = 0;
    /* fire: Press on release, Menu when held for the Hold Time (1 and 2 buttons) */
    if (j & 0x10) {
        idle = 0;
        if (fire_t != 255) {
            ++fire_t;
            if (joy_buttons < 3 && fire_t >= hold_frames()) { fire_t = 255; return 0xF0; }
        }
    } else if (fire_t) {
        d = fire_t; fire_t = 0;
        if (d != 255) return K_RET;
    }
    if (joy_buttons == 3) {
        if (joy_b2 && !b2last) { b2last = 1; return 0xF0; }
        if (joy_b3 && !b3last) { b3last = 1; return K_BACK; }
    } else if (joy_buttons == 2) {
        if (joy_b2 && !b2last) { b2last = 1; return K_BACK; }
    }
    if (!joy_b2) b2last = 0;
    if (!joy_b3) b3last = 0;
    return 0;
}

u8 pollkey(void)
{
    u8 k;
    waitframe(); tick();
    k = cbm_k_getin();
    if (k) { idle = 0; return k; }
    return joy_key();
}

u8 raw_joy_mode;    /* test box reads the stick itself */
u8 key_wait;        /* Press a Key: every key goes to it */

u8 getkey(void)
{
    u8 k;
    for (;;) {
        k = pollkey();
        if (k == 0xF0) {
            if (raw_joy_mode) return 0xF0;
            if (dimmed || !cur_keys) continue;
            k = key_menu();
        }
        if (k == K_SAVER && !blink_draw && !key_wait) { screensaver(); idle = 0; continue; }   /* in a text box it types */
        if (k) {
            if (msg_timer && !dimmed) msg_clear();   /* Done and Warn go after 3 seconds or on the next key */
            return k;
        }
        if (raw_joy_mode) return 0;
        if (++secfr >= frames_per_sec()) {
            secfr = 0;
            if (++idle >= (u16)saver_min * 60 && saver_min) { screensaver(); idle = 0; }
        }
    }
}

/* Menu: a Choice box of the key bar's jobs, so every F-key is reachable from the stick */
static const u8 fkey[8] = { K_F1, K_F3, K_F5, K_F7, K_F2, K_F4, K_F6, K_F8 };
u8 key_menu(void)
{
    const char *o[10];
    u8 map[10], n = 0, i, r;
    const char **keys = cur_keys;
    if (joy_buttons == 1) { o[n] = "Back"; map[n++] = K_BACK; }
    for (i = 0; i < 8; ++i) if (keys[i]) { o[n] = keys[i]; map[n++] = fkey[i]; }
    r = choice("Menu", "Pick a job.", o, n, joy_buttons == 1 ? 1 : 0);
    if (r == 255) return 0;
    return map[r];
}
