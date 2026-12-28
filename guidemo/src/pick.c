#include "gui.h"
#pragma code-name ("OVERLAY3")
#pragma rodata-name ("OVRO3")
#pragma bss-name ("OVBS3")   /* this part's work bytes live in its own slot */
#include <stdlib.h>
#include <cbm.h>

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

