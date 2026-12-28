#include "gui.h"
#include <stdlib.h>
#include <cbm.h>

extern char *timestr(u8 h, u8 m);
extern u8 hour24, minute;
void set_listedge(u8 e);
void reset_c64(void);
extern const char **cur_keys;

/* ---------------- Quit ---------------- */
void quit(void)
{
    const char *lab[2] = { "Quit", "Stay" };
    if (dialog(WHITE, "Quit", "Quit GUI Demo?", "The C64 will reset.", 0, 2, lab, 1) == 0) {
        memset(SCR, 0x20, 1000);
        bb_off(); reset_c64();
    }
}

/* ---------------- Help ---------------- */
static const char *const help1[] = {
    "Main Screen", 0,
    "Cursor Keys", "Move",
    "RETURN", "Show the Demo",
    "F1", "Show the Demo",
    "F3", "A Random Demo",
    "F2", "Pick a Drive",
    "F4", "Favs (Off: Gray)",
    "F5", "Config",
    "F6", "About",
    "F7", "Help",
    "F8", "Quit",
    "Letters", "Jump by Name",
    0 };
static const char *const help2[] = {
    "Inner Screens", 0,
    "\x06 or RUN/STOP", "Back",
    "Cursor Up/Down", "Pick a Setting",
    "Left/Right", "Change It",
    "RETURN", "Change or Open It",
    "Digits", "Type a Number",
    "+ and -", "Next/Last Group",
    "F1", "Save Settings",
    "F5", "Back (Config)",
    "F7", "Help, Here Too",
    0 };
static const char *const help3[] = {
    "Dialog Boxes", 0,
    "Left/Right", "Pick a Button",
    "Up/Down", "Move in a List",
    "RETURN or Fire", "Press It",
    "\x06 or RUN/STOP", "Cancel (Safe)",
    "F-Keys", "Do Nothing",
    "", "",
    "Joystick", 0,
    "Fire", "RETURN",
    "Hold Fire", "Menu of F-Keys",
    "Button 2 / 3", "Menu / Back",
    0 };
static const char *const *const helps[3] = { help1, help2, help3 };

void help(void)
{
    static const char *const hk[8] = { 0, 0, 0, "Back", 0, 0, 0, 0 };
    u8 p = 0, r, k;
    const char *const *h;
    char b[10];
    for (;;) {
        newscreen("Help");
        keybar((const char **)hk, 0);
        h = helps[p];
        put(3, 1, h[0], WHITE);
        h += 2; r = 5;
        while (*h) {
            if (h[1]) { put(r, 3, h[0], YELLOW); put(r, 20, h[1], LTGRAY); }
            else put(r, 1, h[0], WHITE);
            h += 2; ++r;
        }
        strcpy(b, "Help "); strcat(b, utoa_(p + 1)); strcat(b, "/3");
        put(21, 1, "+ and - or left/right turn the page.", DKGRAY);
        sect_set(0, b, 0); section();
        for (;;) {
            k = getkey();
            if (k == K_F7 || k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
            if ((k == '+' || k == K_RIGHT) && p < 2) { ++p; break; }
            if ((k == '-' || k == K_LEFT) && p) { --p; break; }
        }
        sound(S_MOVE);
    }
}

/* ---------------- About ---------------- */
static void arow(u8 r, const char *l, const char *v)
{
    put(r, 3, l, LTGRAY);
    put(r, 20, v, WHITE);
}

void about(void)
{
    static const char *const ak[8] = { 0, 0, 0, "Help", 0, 0, "Back", "Quit" };
    char b[30];
    u8 k, p = 0;
    for (;;) {
        newscreen("About");
        keybar((const char **)ak, 0);
        if (p == 0) {
            put(3, 1, "This Program", WHITE);
            arow(4, "Program", "GUI Demo");
            arow(5, "Version", "0.1");
            strcpy(b, builddate); strcat(b, " "); strcat(b, buildtime);
            arow(6, "Build", b);
            strcpy(b, utoa_(buildnum)); arow(7, "Build Number", b);
            arow(8, "By", "Chris Kewl");
            put(10, 1, "This Machine", WHITE);
            arow(11, "Computer", has_uci ? "Ultimate (UCI On)" : "C64");
            strcpy(b, utoa_(mhz)); strcat(b, mhz > 1 ? " MHz Turbo" : " MHz");
            arow(12, "CPU", b);
            if (has_reu) {
                if (reu_kb >= 1024) { strcpy(b, utoa_(reu_kb >> 10)); strcat(b, " MB"); }
                else { strcpy(b, utoa_(reu_kb)); strcat(b, " KB"); }
            } else strcpy(b, "None");
            arow(13, "REU", b);
            strcpy(b, "$D400  "); strcat(b, sidchip == 0 ? "6581" : (sidchip == 1 ? "8580" : "Unknown"));
            arow(14, "SID 1", b);
            strcpy(b, "Drive "); strcat(b, utoa_(device));
            arow(15, "Program Drive", b);
            arow(16, "Video", ntsc ? "NTSC" : "PAL");
            put(18, 3, "Shown in crash and bug reports.", DKGRAY);
        } else {
            put(3, 1, "About GUI Demo", WHITE);
            put(5, 3, "Every part of the Chris Kewl", LTGRAY);
            put(6, 3, "CBM Text-Based GUI Standard,", LTGRAY);
            put(7, 3, "live on a real C64.", LTGRAY);
            put(9, 3, "by Chris Kewl", WHITE);
            put(10, 3, "chriskewl.com", CYAN);
            put(12, 1, "Credits", WHITE);
            arow(13, "Font", "ck.fnt, Chris Kewl");
            arow(14, "Built With", "cc65");
            arow(15, "Model", "SIDAmp");
        }
        put(21, 1, "+ and - or left/right turn the page.", DKGRAY);
        sect_set("About", 0, p ? "Page 2/2" : "Page 1/2"); section();
        for (;;) {
            k = getkey();
            if (k == K_F6 || k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
            if (k == K_F7) { help(); break; }
            if (k == K_F8) { quit(); continue; }
            if (((k == '+' || k == K_RIGHT) && !p) || ((k == '-' || k == K_LEFT) && p)) { p ^= 1; sound(S_MOVE); break; }
        }
    }
}

/* ---------------- Screensaver ---------------- */
/* the saver keeps the screen in the RAM under the KERNAL: $F800 and $FC00 */
#define SS_SCR ((u8 *)0xF800)
#define SS_COL ((u8 *)0xFC00)

/* the Logo saver works like SIDAmp's: the logo sits still and jumps to a new
   spot every 10 seconds, so nothing burns in and nothing moves all the time */
#define SS_W 21
#define SS_H 3
static void ss_logo(void)
{
    u8 y = rand() % (25 - SS_H), x = rand() % (40 - SS_W + 1);
    memset(SCR, 0x20, 1000);
    put(y, x, "GUI", saver_col);
    put(y, x + 4, "Demo", saver_col == YELLOW ? WHITE : YELLOW);
    put(y, x + 9, "v0.1", saver_col);
    put(y + 1, x, "CBM Text GUI Standard", MDGRAY);
    put(y + 2, x, "by Chris Kewl", DKGRAY);
}

/* the Rainbow saver: SIDAmp's rainbow 64 logo drifts and bounces off the edges. Its quarter
   blocks are the ROM font's (ck.fnt uses those slots). A blank edge all around, so drawing
   the block one step over wipes what it leaves behind. */
#define RB_W 14
static const u8 rb[5][RB_W] = {
    { 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20 },
    { 0x20, 0x61, 0x61, 0x61, 0x61, 0x61, 0x20, 0xFE, 0xE2, 0x7E, 0x6C, 0xA0, 0x61, 0x20 },
    { 0x20, 0x61, 0x61, 0x61, 0x61, 0x61, 0x20, 0xA0, 0xE2, 0xFC, 0xA0, 0xFE, 0xFC, 0x20 },
    { 0x20, 0x61, 0x61, 0x61, 0x61, 0x61, 0x20, 0xFB, 0x62, 0xEC, 0x20, 0xE1, 0x61, 0x20 },
    { 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20 } };
static const u8 rbcol[RB_W] = { 0, 2, 8, 7, 5, 14, 1, 1, 1, 1, 15, 15, 15, 0 };
static u8 rx, ry, rdx, rdy;
static void ss_rainbow(void)
{
    u8 r;
    u16 o;
    if (!rx) rdx = 1; else if (rx == 40 - RB_W) rdx = 255;
    if (!ry) rdy = 1; else if (ry == 25 - 5) rdy = 255;
    rx += rdx; ry += rdy;
    for (r = 0; r < 5; ++r) {
        o = rowoff[ry + r] + rx;
        memcpy(COLR + o, rbcol, RB_W);
        memcpy(SCR + o, rb[r], RB_W);
    }
}

void screensaver(void)
{
    u8 t = 0, f = PEEK(0xD018), d = dimmed;
    u16 jump = 0;
    u8 bb = bb_mode;
    if (bb) bb_mode = 2;
    hiread(SS_SCR, SCR, 1000); hiread(SS_COL, COLR, 1000);
    dimmed = 0;
    memset(SCR, 0x20, 1000);
    if (saver_kind == 1) {
        copy_rom_font(); font_rom();
        rx = rand() % (41 - RB_W); ry = rand() % 21; rdx = rdy = 1;
    }
    if (saver_kind == 0) ss_logo();
    while (cbm_k_getin()) ;
    for (;;) {
        waitframe(); tick();
        if (cbm_k_getin() || (PEEK(joy_port == 2 ? 0xDC00 : 0xDC01) & 0x1F) != 0x1F) break;
        ++t;
        if (saver_kind == 0) {
            if (++jump >= (pal ? 500 : 600)) { jump = 0; ss_logo(); }   /* 10 seconds */
        } else if (saver_kind == 1 && (t & 7) == 0) ss_rainbow();
    }
    /* the key or stick move that wakes the saver only wakes it: wait until it is let go */
    while (PEEK(0xCB) != 64 || (PEEK(joy_port == 2 ? 0xDC00 : 0xDC01) & 0x1F) != 0x1F) waitframe();
    while (cbm_k_getin()) ;
    memset(SCR, 0x20, 1000);
    POKE(0xD018, f);
    hiread(SCR, SS_SCR, 1000); hiread(COLR, SS_COL, 1000);
    bb_mode = bb;
    dimmed = d;
}

