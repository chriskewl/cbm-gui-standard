/* part 6: About, and two of Config's buttons. System Properties, behind its button, is here too */
#include "version.h"
#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY6")
#pragma rodata-name ("OVRO6")
#pragma bss-name ("OVBS6")
#pragma data-name ("OVBS6")
extern const u8 aqr[], aq_slot[], aq_quad[], aq_ck[];

static void arow(u8 r, const char *l, const char *v)
{
    put(r, 3, l, LTGRAY);
    put(r, 20, v, WHITE);
}

static void glyphs(const u8 *from)              /* ten of the font's glyphs: quarter blocks, or their own again */
{
    u8 i;
    for (i = 0; i < 10; ++i) memcpy((u8 *)0xE800 + (u16)aq_slot[i] * 8, from + i * 8, 8);
}

/* ---------------- System Properties, behind the button in About ---------------- */
extern u8 sv_mode;
/* the technical side, for bug reports */
static char *hex4(char *p, u16 v)
{
    u8 i, d;
    *p++ = '$';
    for (i = 0; i < 4; ++i) { d = v >> 12; v <<= 4; *p++ = d < 10 ? '0' + d : 'A' - 10 + d; }
    *p = 0;
    return p;
}
static void sysprops(void)
{
    char b[30], l[12], *p;
    u8 k, i, r = 16;
    msg_clear();
    newscreen("System Properties");
    one_row = 1; clrrows(22, 24); putch(24, 33, 0x1F | 0x80, CYAN); put(24, 35, "Back", WHITE);
    put(3, 1, "This Program", WHITE);
    arow(5, "Program", "GUI Demo");
    arow(6, "Version", VERSION);
    strcpy(b, utoa_(buildnum)); arow(7, "Build Number", b);
    strcpy(b, builddate); strcat(b, " "); strcat(b, buildtime);
    arow(8, "Build Date", b);
#ifdef CART
    arow(9, "Settings", sv_mode ? "/Flash/saves" : "This Cartridge");
#else
    arow(9, "Settings", sv_mode ? "/Flash/saves" : "This Disk");
#endif
    put(11, 1, "This Computer", WHITE);
    arow(13, "Computer", has_uci ? "Ultimate (UCI On)" : "C64");
    strcpy(b, utoa_(mhz)); strcat(b, mhz > 1 ? " MHz Turbo" : " MHz");
    arow(14, "CPU", b);
    if (has_reu) {
        if (reu_kb >= 1024) { strcpy(b, utoa_(reu_kb >> 10)); strcat(b, " MB"); }
        else { strcpy(b, utoa_(reu_kb)); strcat(b, " KB"); }
    } else strcpy(b, "None");
    arow(15, "REU", b);
    for (i = 0; i < nsid; ++r) {        /* up to 4 get a row each, more go two to a row */
        p = hex4(b, sidadr[i]); k = sidchip[i];
        strcpy(l, "SID "); strcat(l, utoa_(++i));
        if (nsid > 4 && i < nsid) {
            *p++ = ' '; hex4(p, sidadr[i]);
            if (sidchip[i] != k) k = 2;
            strcat(l, ", "); strcat(l, utoa_(++i));
        }
        strcat(b, k == 0 ? "  6581" : k == 1 ? "  8580" : k == 2 ? "  Mixed" : "  Unknown");
        arow(r, l, b);
    }
#ifdef CART
    arow(r, "Program Drive", "Cartridge");
#else
    strcpy(b, "Drive "); strcat(b, utoa_(device));
    arow(r, "Program Drive", b);
#endif
    arow(r + 1, "Video", ntsc ? "NTSC" : "PAL");
    sect_set(0, "System", 0); section();
    do k = getkey(); while (k != K_F6 && k != K_BACK && k != K_STOP);
    sound(S_BACK);
}

extern u8 qr_up;
static void o_about(void)
{
    static const char *const ak[8] = { 0, 0, 0, 0, 0, 0, "Back", 0 };
    u8 k, p = 0, r;
    for (;;) {
        newscreen("About");
        keybar((const char **)ak, 0);
        one_row = 1; clrrows(22, 24); put(24, 31, "F6", CYAN | REV); put(24, 34, "Back", WHITE);   /* Back goes at the right end */
        pagekeys(p, 1);
        if (p == 0) {
            glyphs(aq_quad);
            for (r = 0; r < 15; ++r) {
                memcpy(SCR + rowoff[3 + r] + 1, aqr + r * 15, 15);
                memset(COLR + rowoff[3 + r] + 1, WHITE, 15);
            }
            put(19, 1, "Scan with your", DKGRAY); put(20, 2, "phone camera", DKGRAY);
            put(4, 17, "GUI ", WHITE); put(4, 21, "Demo", YELLOW); put(4, 26, "v" VERSION, LTGRAY);
            put(5, 17, "CBM Text GUI Standard", LTBLUE);
            put(6, 17, "by Chris Kewl", LTGRAY);
            put(7, 17, "Build ", DKGRAY); put(7, 23, utoa_(buildnum), DKGRAY);
            put(8, 17, builddate, DKGRAY); put(8, 28, buildtime, DKGRAY);
            put(10, 17, "Free Software:", DKGRAY);
            put(11, 17, "GPL-3.0", LTGRAY);
            put(13, 17, "   System    ", CYAN | REV);
            put(16, 17, "Info and Updates:", LTGRAY);
            put(17, 17, "chriskewl.com", CYAN);
            put(19, 17, "Every button works.", LTRED);      /* rows 19-20: each program's own quip */
            put(20, 17, "We pressed them all.", LTRED);
        } else {
            put(3, 1, "About GUI Demo", WHITE);
            put(5, 3, "Every part of the Chris Kewl", LTGRAY);
            put(6, 3, "CBM Text-Based GUI Standard,", LTGRAY);
            put(7, 3, "live on a real C64.", LTGRAY);
            put(9, 1, "Credits", WHITE);
            arow(11, "Font", "ck.fnt, Chris Kewl");
            arow(12, "Built With", "cc65");
            arow(13, "Model", "SIDAmp");
        }
        sect_set(0, p ? "Page 2/2" : "Page 1/2", 0); section();
        do k = getkey();
        while (k != K_F6 && k != K_BACK && k != K_STOP && !(k == K_RET && !p)
            && !((k == '+' || k == K_RIGHT) && !p) && !((k == '-' || k == K_LEFT) && p));
        if (k == K_F6 || k == K_BACK || k == K_STOP) { sound(S_BACK); qr_up = !p; return; }     /* extra() takes the QR code off */
        if (!p) { for (r = 3; r < 18; ++r) memset(SCR + rowoff[r] + 1, 0x20, 15); glyphs(aq_ck); }      /* the font must be whole again before anything else is drawn */
        if (k == K_RET) {
            sound(S_PRESS);
            sysprops();
        }
        else { p ^= 1; sound(S_MOVE); }
    }
}

/* ---- Config's buttons ---- */
#pragma bss-name (push, "BSS")
static u8 conn_ok;
#pragma bss-name (pop)
static void act_test(void)
{
    u8 r = 2 + (19 - 9) / 2;
    dlg_open();
    work_box(r, "Testing Connection", S.host, 1);
    if (!work_wait(r, 3, 60, 70, 1, "Tries")) { dlg_close(); msg(R_WARN, "Test Canceled"); return; }
    dlg_close();
    conn_ok ^= 1;
    if (conn_ok) msg(R_DONE, "Host Answered"); else msg(R_WARN, "No Answer From Host");
}

static void act_keys(void)
{
    static const char *lab[2] = { "Reset", "Cancel" };
    if (dialog(WHITE, "Default Keys", "Put every key back?", "Pause P, Next N, Previous B, *.", 0, 2, lab, 1) == 0) {
        S.keys[0] = 'P'; S.keys[1] = 'N'; S.keys[2] = 'B'; S.keys[3] = '*';
        form_dirty = 1;
        msg(R_DONE, "Reset All Keys");
    }
}


void restart(void);             /* restart.s: after a crash */
void o_extra(u8 n)
{
    if (n == 1) act_test();
    else if (n == 2) act_keys();
    else if (n == 3) restart();
    else o_about();
}
