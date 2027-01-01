/* part 6: About, and two of Config's buttons. System Properties, behind its button, is in pick.c */
#include "version.h"
#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY6")
#pragma rodata-name ("OVRO6")
#pragma bss-name ("OVBS6")
#pragma data-name ("OVBS6")
extern const u8 aqr[], aq_slot[], aq_quad[], aq_ck[];
extern u8 cached[];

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

void sysprops(void);                            /* System Properties: in part 3, pick.c */

static void o_about(void)
{
    static const char *const ak[8] = { 0, 0, 0, 0, 0, 0, "Back", 0 };
    u8 k, p = 0, r;
    for (;;) {
        newscreen("About");
        keybar((const char **)ak, 0);
        one_row = 1; clrrows(23, 24); put(24, 31, "F6", CYAN | REV); put(24, 34, "Back", WHITE);   /* Back goes at the right end */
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
            arow(12, "Built With", "cc66");
            arow(13, "Model", "SIDAmp");
        }
        sect_set(0, p ? "Page 2/2" : "Page 1/2", 0); section();
        do k = getkey();
        while (k != K_F6 && k != K_BACK && k != K_STOP && !(k == K_RET && !p)
            && !((k == '+' || k == K_RIGHT) && !p) && !((k == '-' || k == K_LEFT) && p));
        if (!p) { for (r = 3; r < 18; ++r) memset(SCR + rowoff[r] + 1, 0x20, 15); glyphs(aq_ck); }      /* the font must be whole again before anything else is drawn */
        if (k == K_F6 || k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
        if (k == K_RET) {
            sound(S_PRESS);
#ifndef CART
            if (!cached[3]) msg(R_ALERT, "Loading: System");      /* no REU: from the disk */
#endif
            sysprops();
            if (!msg_timer) msg_clear();        /* "Loading" goes; "Can't Load" stays its 3 seconds */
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
