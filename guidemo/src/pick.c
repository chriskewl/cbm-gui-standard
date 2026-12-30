#include "version.h"
#include "gui.h"
#pragma code-name ("OVERLAY3")
#pragma rodata-name ("OVRO3")
#include <stdlib.h>
#include <cbm.h>
#ifdef PUBLIC
#define UP1 1                /* About: no Build Number row in a public release, so the rest moves up */
#else
#define UP1 0
#endif

extern char *timestr(u8 h, u8 m);
extern u8 hour24, minute;
void set_listedge(u8 e);
void reset_c64(void);
extern const char **cur_keys;

/* ---------------- Folder picker ---------------- */
static const char *fp_name[80];
static u8 fp_kind[80], fp_n, fp_nfold;
static char fp_path[64];
static u8 fp_drive, fp_top;
static const char *const usbroot[] = { "CGSC", "Demos", "Games", "Music", "Tools" };
static const char *const genroot[] = { "Demos", "Games", "Tools" };

static u8 fp_depth(void) { u8 i, d = 0; for (i = 0; fp_path[i]; ++i) if (fp_path[i] == '/') ++d; return d; }

static void fp_list(void)
{
    u8 i, d = fp_depth();
    fp_n = 0;
    if (d > 2) { fp_name[fp_n] = "\x06 UP"; fp_kind[fp_n++] = 0; }
    if (d == 2) {
        if (fp_drive == 1) for (i = 0; i < 5; ++i) { fp_name[fp_n] = usbroot[i]; fp_kind[fp_n++] = 1; }
        else for (i = 0; i < 3; ++i) { fp_name[fp_n] = genroot[i]; fp_kind[fp_n++] = 1; }
    } else if (d == 3 && strstr(fp_path, "/CGSC/")) {
        for (i = 0; i < nartists; ++i) { fp_name[fp_n] = artists[i]; fp_kind[fp_n++] = 1; }
    } else if (d < 5) {
        fp_name[fp_n] = "Extras"; fp_kind[fp_n++] = 1;
        fp_name[fp_n] = "Lyrics"; fp_kind[fp_n++] = 1;
    }
    fp_nfold = fp_n;
    /* a folder picker shows folders only: files would just slow down the search */
}

static void fp_item(u8 i, u8 hl)
{
    u8 j = i - fp_top, r = 6 + j / 2, c = 1 + (j & 1) * 18, col;
    col = fp_kind[i] == 0 ? YELLOW : (fp_kind[i] == 1 ? LTBLUE : DKGRAY);
    if (hl) { fill(r, c, 18, 0x20, CYAN | REV); putcut(r, c + 1, fp_name[i], CYAN | REV, 17); }
    else { putch(r, c, 0x20, BLACK); putcut(r, c + 1, fp_name[i], col, 17); }
}

static char fpb1[14], fpb2[14];
static void fp_drive_row(u8 sel)
{
    u8 c = sel ? CYAN | REV : MDGRAY;
    put(2, 1, "Drive", sel ? WHITE : LTGRAY);
    putch(2, 9, 0x1B, c);
    putn(2, 10, drives[fp_drive], sel ? CYAN | REV : LTGRAY, 11);
    putch(2, 21, 0x20, sel ? CYAN | REV : BLACK);
    putch(2, 22, SC_DOWN, sel ? CYAN | REV : DKGRAY);
    putch(2, 23, 0x1D, c);
}

static void fp_page(u8 sel, u8 ondrive)
{
    u8 i, e;
    clrrows(2, 21);
    fp_drive_row(ondrive);
    putn(4, 1, fp_path, LTGRAY, 38);
    e = fp_top + 26; if (e > fp_n) e = fp_n;
    for (i = fp_top; i < e; ++i) fp_item(i, !ondrive && i == sel);
    scrollbar(38, 6, 13, (fp_n + 1) / 2, 13, fp_top / 2);
    hint(ondrive ? "RETURN or fire opens the list." : "RETURN opens. UP goes back a folder.");
    strcpy(fpb1, utoa_(fp_n)); strcat(fpb1, " Items");
    strcpy(fpb2, "Page "); strcat(fpb2, utoa_(fp_top / 26 + 1)); strcat(fpb2, "/"); strcat(fpb2, utoa_((fp_n + 25) / 26));
    sect_set(fpb1, 0, fpb2); section();
}

static const char *const fpk23[] = { "F1", "Use This Folder", "F7", "Help", 0 };
static const char *const fpk24[] = { "RETURN", "Open", "\x06", "Cancel", 0 };

u8 o_folderpick(char *path, const char *t)
{
    u8 sel = 0, k, n, ond = 0, i;
    strcpy(fp_path, path);
    fp_drive = 1;
    for (i = 0; i < ndrives; ++i) {
        n = strlen(drives[i]);
        if (fp_path[0] == '/' && strncmp(fp_path + 1, drives[i], n) == 0 && fp_path[n + 1] == '/') fp_drive = i;
    }
    fp_list(); fp_top = 0;
redraw:
    newscreen(t);
    keyflow((const char **)fpk23, (const char **)fpk24, CYAN);
    fp_page(sel, ond);
    for (;;) {
        k = getkey();
        if (k == K_STOP || k == K_BACK) { sound(S_BACK); return 0; }   /* \x06 cancels, like everywhere */
        if (k == K_F7) { help(); goto redraw; }
        if (k == K_F1) { strcpy(path, fp_path); sound(S_PRESS); return 1; }
        if (ond) {
            if (k == K_DOWN) { ond = 0; sound(S_MOVE); fp_page(sel, 0); }
            else if (k == K_RET) {
                n = choice("Drive", "Pick the drive.", (const char **)drives, ndrives, fp_drive);
                if (n != 255 && n != fp_drive) {
                    fp_drive = n; strcpy(fp_path, "/"); strcat(fp_path, drives[n]); strcat(fp_path, "/");
                    fp_list(); sel = 0; fp_top = 0;
                }
                fp_page(sel, 1);
            }
            continue;
        }
        n = sel;
        if (k == K_DOWN) { if (sel + 2 < fp_nfold) n = sel + 2; else if (sel + 1 < fp_nfold && !(sel & 1)) n = sel + 1; }
        else if (k == K_UP) { if (sel >= 2) n = sel - 2; else { ond = 1; sound(S_MOVE); fp_page(sel, 1); continue; } }
        else if (k == K_RIGHT) { if (sel + 1 < fp_nfold) n = sel + 1; }
        else if (k == K_LEFT) { if (sel) n = sel - 1; }
        else if (k == '+') { n = sel + 26 < fp_nfold ? sel + 26 : (fp_nfold ? fp_nfold - 1 : 0); }
        else if (k == '-') { n = sel >= 26 ? sel - 26 : 0; }
        else if (k == K_RET) {
            if (!fp_nfold) continue;
            sound(S_PRESS);
            if (fp_kind[sel] == 0) {
                /* the UP entry: back to the folder above */
                i = strlen(fp_path) - 1;
                do --i; while (fp_path[i] != '/');
                fp_path[i + 1] = 0;
            } else if (strlen(fp_path) + strlen(fp_name[sel]) < 60) { strcat(fp_path, fp_name[sel]); strcat(fp_path, "/"); }
            fp_list(); sel = 0; fp_top = 0;
            fp_page(sel, 0);
            continue;
        } else if ((k >= 0x41 && k <= 0x5A) || (k >= 0xC1 && k <= 0xDA)) {
            k = (k >= 0xC1) ? k - 0x80 : k;
            for (i = 0; i < fp_nfold; ++i) if ((fp_name[i][0] & 0xDF) == k) break;
            if (i == fp_nfold) { msg(R_WARN, "Nothing Found"); continue; }
            n = i;
        }
        if (n == sel || n >= fp_nfold) continue;
        sound(S_MOVE);
        i = sel; sel = n;
        if (sel < fp_top || sel >= fp_top + 26) { fp_top = (sel / 26) * 26; fp_page(sel, 0); }
        else { fp_item(i, 0); fp_item(sel, 1); }
    }
}


/* ---------------- Now Playing: a screen about one item ----------------
   the status bar says when it's a favorite. "Song 116/116" leaves no room for the whole word, so it always says Fav.
   Config loads over this part's work bytes, so what must last (np_i) is in main memory */
static char npb[14], npt[6];
void o_nowplaying(void)
{
    static const char *const nk[8] = { "Next", "Random", "Config", "Help", 0, 0, 0, 0 };
    u8 k, s;
    u16 t;
redraw:
    newscreen("Now Playing");
    keybar((const char **)nk, 0);
draw:
    clrrows(2, R_HINT);
    putn(3, 1, songs[np_i], WHITE, 38);
    t = np_i % 7 == 4 ? 0 : 120 + (u16)np_i * 47 % 180;      /* the made-up times of the Long List */
    if (t) {
        s = t % 60;
        strcpy(npt, utoa_(t / 60)); npt[1] = ':'; npt[2] = '0' + s / 10; npt[3] = '0' + s % 10; npt[4] = 0;
        put(5, 3, "Time", LTGRAY); put(5, 20, npt, WHITE);
    }
    put(6, 3, "Next", LTGRAY); putn(6, 20, songs[(np_i + 1) % nsongs], WHITE, 18);
    put(8, 3, "GUI Demo plays no music.", DKGRAY);
fav:
    strcpy(npb, "Song "); strcat(npb, utoa_(np_i + 1)); strcat(npb, "/"); strcat(npb, utoa_(nsongs));
    sect_set("Stereo", ISFAV(np_i) ? "\x08 Fav" : 0, npb);
    section();
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
        if (k == K_F1) { np_i = (np_i + 1) % nsongs; sound(S_PRESS); goto draw; }
        if (k == K_F3) { np_i = rand() % nsongs; sound(S_PRESS); goto draw; }
        if (k == K_F5) { config(); goto redraw; }
        if (k == K_F7) { help(); goto redraw; }
        if (k == '*' && togfav(np_i)) { msg(R_DONE, favmsg); goto fav; }
    }
}

/* ---------------- About ---------------- */
static void arow(u8 r, const char *l, const char *v)
{
    put(r, 3, l, LTGRAY);
    put(r, 20, v, WHITE);
}

void o_about(void)
{
    static const char *const ak[8] = { 0, 0, 0, 0, 0, 0, "Back", 0 };
    char b[30];
    u8 k, p = 0;
    for (;;) {
        newscreen("About");
        keybar((const char **)ak, 0);
        one_row = 1; clrrows(23, 24); put(24, 31, "F6", CYAN | REV); put(24, 34, "Back", WHITE);   /* Back goes at the right end */
        pagekeys(p, 1);
        if (p == 0) {
            put(3, 1, "This Program", WHITE);
            arow(5, "Program", "GUI Demo");
            arow(6, "Version", VERSION);
            strcpy(b, builddate); strcat(b, " "); strcat(b, buildtime);
            arow(7, "Build", b);
#ifndef PUBLIC
            strcpy(b, utoa_(buildnum)); arow(8, "Build Number", b);
            arow(9, "By", "Chris Kewl");
#else
            arow(8, "By", "Chris Kewl");
#endif
            put(11 - UP1, 1, "This Machine", WHITE);
            arow(13 - UP1, "Computer", has_uci ? "Ultimate (UCI On)" : "C64");
            strcpy(b, utoa_(mhz)); strcat(b, mhz > 1 ? " MHz Turbo" : " MHz");
            arow(14 - UP1, "CPU", b);
            if (has_reu) {
                if (reu_kb >= 1024) { strcpy(b, utoa_(reu_kb >> 10)); strcat(b, " MB"); }
                else { strcpy(b, utoa_(reu_kb)); strcat(b, " KB"); }
            } else strcpy(b, "None");
            arow(15 - UP1, "REU", b);
            strcpy(b, "$D400  "); strcat(b, sidchip == 0 ? "6581" : (sidchip == 1 ? "8580" : "Unknown"));
            arow(16 - UP1, "SID 1", b);
            strcpy(b, "Drive "); strcat(b, utoa_(device));
            arow(17 - UP1, "Program Drive", b);
            arow(18 - UP1, "Video", ntsc ? "NTSC" : "PAL");
            put(20 - UP1, 3, "Shown in crash and bug reports.", DKGRAY);
        } else {
            put(3, 1, "About GUI Demo", WHITE);
            put(5, 3, "Every part of the Chris Kewl", LTGRAY);
            put(6, 3, "CBM Text-Based GUI Standard,", LTGRAY);
            put(7, 3, "live on a real C64.", LTGRAY);
            put(9, 3, "by Chris Kewl", WHITE);
            put(10, 3, "chriskewl.com", CYAN);
            put(12, 1, "Credits", WHITE);
            arow(14, "Font", "ck.fnt, Chris Kewl");
            arow(15, "Built With", "cc65");
            arow(16, "Model", "SIDAmp");
        }
        sect_set(0, p ? "Page 2/2" : "Page 1/2", 0); section();
        for (;;) {
            k = getkey();
            if (k == K_F6 || k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
            if (((k == '+' || k == K_RIGHT) && !p) || ((k == '-' || k == K_LEFT) && p)) { p ^= 1; sound(S_MOVE); break; }
        }
    }
}
