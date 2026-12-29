#include "version.h"
#include "gui.h"
#include "set.h"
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
    static const char *lab3[3] = { "Save", "Quit", "Stay" };
    u8 n;
    if (unsaved()) {                    /* the only place that asks about them: here they would be lost */
        n = dialog(WHITE, "Quit", "Quit GUI Demo?", "The C64 will reset. Your changed settings aren't saved.", 0, 3, lab3, 2);
        if (!n) { save_settings(); waitframes(50); }
        n = n == 2;
    } else n = dialog(WHITE, "Quit", "Quit GUI Demo?", "The C64 will reset.", 0, 2, lab, 1);
    if (!n) {
        memset(SCR, 0x20, 1000);
        bb_off(); reset_c64();
    }
}

/* ---------------- Favorites: * adds at once, and asks before it removes ---------------- */
char favmsg[40];
u8 togfav(u8 i)
{
    static const char *rk[2] = { "Remove", "Keep" };
    if (ISFAV(i)) {
        if (S.askfav && dialog(WHITE, "Remove Favorite", songs[i], " ", "Are you sure you wish to remove this from Favorites?", 2, rk, 1)) return 0;
        strcpy(favmsg, "Removed: "); --nfavs;
    } else { strcpy(favmsg, "Favorited: "); ++nfavs; }
    favs[i >> 3] ^= 1 << (i & 7);
    strncat(favmsg, songs[i], 28);       /* msg() ends a long one in ... */
    return 1;
}

/* ---------------- Help ---------------- */
static const char *const help1[] = {
    "Main Screen", 0,
    "Cursor Keys", "Move",
    "RETURN", "Show the Demo",
    "F1", "Show the Demo",
    "F3", "A Random Demo",
    "F2", "Pick a Drive",
    "F4", "Favorites",
    "F5", "Config",
    "F6", "About",
    "F7", "Help",
    "F8", "Quit",
    "Letters", "Jump by Name",
    "", "",
    "Every Other Screen", 0,
    "\x06 or RUN/STOP", "Back",
    0 };
static const char *const help2[] = {
    "Config", 0,
    "Cursor Up/Down", "Pick a Setting",
    "Left/Right", "Change It",
    "RETURN", "Change or Open It",
    "Digits", "Type a Number",
    "+ and -", "Next/Last Group",
    "F1", "Save Settings",
    "*", "Changed, Not Saved",
    "F3", "Undo This One",
    "F5", "Back",
    "\x06 or RUN/STOP", "Back",
    0 };
static const char *const helpt[] = {
    "Typing in a Field", 0,
    "Left/Right", "Move in the Text",
    "HOME", "Go to the Start",
    "DEL", "Erase to the Left",
    "SHIFT+DEL", "Open a Space",
    "SHIFT+HOME", "Clear It All",
    "F3", "Undo, Then Redo",
    "F5", "Show a Password",
    "F1", "Done",
    "RETURN or Down", "Done, Next Field",
    "Up", "Done, Last Field",
    "\x06 or RUN/STOP", "Cancel",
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
    "", "",
    "Long List", 0,
    "*", "Favorite On/Off",
    "Letters", "Jump by Name",
    0 };
static const char *const *const helps[4] = { help1, help2, helpt, help3 };

void help_at(u8 p)
{
    static const char *const hk[8] = { 0, 0, 0, "Back", 0, 0, 0, 0 };
    u8 r, k;
    const char *const *h;
    char b[10];
    for (;;) {
        newscreen("Help");
        keybar((const char **)hk, 0); pagekeys(p, 3);
        h = helps[p];
        put(3, 1, h[0], WHITE);
        h += 2; r = 5;
        while (*h) {
            if (h[1]) { put(r, 3, h[0], YELLOW); put(r, 20, h[1], LTGRAY); }
            else { put(r, 1, h[0], WHITE); ++r; }
            h += 2; ++r;
        }
        strcpy(b, "Page "); strcat(b, utoa_(p + 1)); strcat(b, "/4");
        sect_set(0, b, 0); section();
        for (;;) {
            k = getkey();
            if (k == K_F7 || k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
            if ((k == '+' || k == K_RIGHT) && p < 3) { ++p; break; }
            if ((k == '-' || k == K_LEFT) && p) { --p; break; }
        }
        sound(S_MOVE);
    }
}

/* ---------------- Screensaver ---------------- */
/* the saver keeps the screen in the RAM under the KERNAL: $F800 and $FC00 */
#define SS_SCR ((u8 *)0xF800)
#define SS_COL ((u8 *)0xFC00)

/* the Logo saver works like SIDAmp's: the logo sits still and jumps to a new
   spot every 10 seconds, so nothing burns in and nothing moves all the time */
/* the whole logo block, as the pre-loader shows it: the PETSCII logo, one blank column, the words */
#define SS_T 9
#define SS_W (SS_T + 26)
#define SS_H 5
/* a little dialog box: a white title bar with DEMO in it, a line of text, three buttons (quarter blocks) */
static const u8 icon[5][8] = {
    { 0x70, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x6E },
    { 0x5D, 0xA0, 0xC4, 0xC5, 0xCD, 0xCF, 0xA0, 0x5D },
    { 0x5D, 0x20, 0x40, 0x40, 0x40, 0x40, 0x20, 0x5D },
    { 0x5D, 0x6C, 0x7B, 0x6C, 0x7B, 0x6C, 0x7B, 0x5D },
    { 0x6D, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7D } };
static const u8 iconcol[5] = { YELLOW, WHITE, LTGRAY, CYAN, YELLOW };
static void ss_logo(void)
{
    u8 y = rand() % (25 - SS_H + 1), x = rand() % (40 - SS_W + 1), i;
    u16 o;
    memset(SCR, 0x20, 1000);
    for (i = 0; i < 5; ++i) {
        o = rowoff[y + i] + x;
        memcpy(SCR + o, icon[i], 8);
        memset(COLR + o, saver_col, 8);
        if (i && i < 4) memset(COLR + o + 1, iconcol[i], 6);
    }
    x += SS_T;
    put(y, x, "GUI", saver_col);
    put(y, x + 4, "Demo", saver_col == YELLOW ? WHITE : YELLOW);
    put(y, x + 9, "v" VERSION, saver_col);
    put(y + 1, x, "CBM Text GUI Standard", MDGRAY);
    put(y + 2, x, "by Chris Kewl", DKGRAY);
    strcpy(favmsg, "Build "); strcat(favmsg, utoa_(buildnum)); strcat(favmsg, " "); strcat(favmsg, builddate);
    strcat(favmsg, " "); strcat(favmsg, buildtime);
    put(y + 4, x, favmsg, DKGRAY);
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
    in_saver = 1;                       /* nothing else may draw: no cursor, message or working box */
    hiread(SS_SCR, SCR, 1000); hiread(SS_COL, COLR, 1000);
    dimmed = 0;
    memset(SCR, 0x20, 1000);
    if (saver_kind < 2) { copy_rom_font(); font_rom(); }      /* both logos use its quarter blocks */
    if (saver_kind == 1) {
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
    in_saver = 0;
}

