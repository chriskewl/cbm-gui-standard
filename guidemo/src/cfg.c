#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY1")
#pragma rodata-name ("OVRO1")
#pragma bss-name ("OVBS1")   /* at the top of the slot, above every part: Config calls other parts */
/* ---- key capture ---- */
static const char *const keyact[4] = { "Pause", "Next Song", "Previous Song", "Favorite" };

#define b ((char *)workmem + AT_OVS)     /* (no other part runs while a key is set) */
u8 capture(u8 a)
{
    u8 r = 2 + (19 - 9) / 2, k, j, old;
    static const char *lab[2] = { "Swap", "Cancel" };
    dlg_open();
    box(r, 9, "Press a Key", YELLOW);
    strcpy(b, "Press the new key for "); strcat(b, keyact[a]); strcat(b, ".");
    put(r + 2, 5, b, WHITE);
    put(r + 4, 5, "Waiting" G_ELL, LTGREEN);
    put(r + 6, 5, "\x06 or RUN/STOP cancels.", LTGRAY);
    hint_at(R_HINT, "Not RETURN, cursor keys or F-keys.");
    for (;;) {
        k = getkey();
        dimmed = 0; msg_clear(); dimmed = 1;
        if (k == K_STOP || k == K_BACK) { dlg_close(); msg_clear(); sound(S_BACK); return 0; }
        /* the master keys: the program sets their jobs, never the person using it
           (fire and the stick arrive here as RETURN and the cursor keys) */
        if (k != K_RET && k != K_UP && k != K_DOWN && k != K_LEFT && k != K_RIGHT
            && (k < K_F1 || k > K_F8)) {             /* F1-F8 are $85-$8C */
            if (k == '?' || *keyname(k) != '?') break;
            dimmed = 0; msg(R_WARN, "That Key Can't Be Used"); dimmed = 1;   /* C= or CTRL and a key */
            continue;
        }
        dimmed = 0; msg(R_WARN, "Master Key: Can't Be Used"); dimmed = 1;
    }
    if (k >= 0xC1 && k <= 0xDA) k -= 0x80;    /* one key, either case */
    old = keyset[a];
    for (j = 0; j < 4; ++j) if (j != a && keyset[j] == k) break;
    if (j < 4) {
        /* already used: the same frame, new inside */
        box(r, 9, "Key Already Used", WHITE);
        strcpy(b, keyname(k)); strcat(b, " is already "); strcat(b, keyact[j]); strcat(b, ".");
        put(r + 2, 5, b, WHITE);
        strcpy(b, "Swap them? "); strcat(b, keyact[j]); strcat(b, " gets "); strcat(b, keyname(old)); strcat(b, ".");
        put(r + 3, 5, b, LTGRAY);
        hint_at(R_HINT, "");
        if (dlg_buttons(r + 6, 2, lab, 1) != 0) { dlg_close(); return 0; }
        keyset[j] = old; keyset[a] = k;
        dlg_close();
        msg(R_DONE, "Swapped Two Keys");
        return 1;
    }
    keyset[a] = k;
    dlg_close();
    strcpy(b, "Set: "); strcat(b, keyact[a]); strcat(b, " = "); strcat(b, keyname(k));
    msg(R_DONE, b);
    return 1;
}

#undef b

/* ---- actions ---- */
static u8 conn_ok;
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

static void act_joy(void) { apply(); testjoy(); }

/* ---- the Config screen ---- */
static const char *const o_play[] = { "Loop All", "Loop 1", "All Once", "To End", "1 Song" };
static const char *const o_saver[] = { "Logo", "Rainbow", "Blank" };
static const char *const o_delay[] = { "Off", "1 Min", "2 Min", "5 Min", "10 Min" };
static const char *const o_cols[] = { "3 Columns", "2 Columns" };
static const char *const o_hpos[] = { "Centered", "Left" };
static const char *const o_hinv[] = { "Plain", "Inverted" };
static const char *const o_edge[] = { "Scroll Bar", "A-Z Index", "None", "In Border" };
static const char *const o_gap[] = { "None", "Half", "Full" };
static const char *const o_side[] = { "Left", "Right" };
static const char *const o_time[] = { "12 Hour", "24 Hour" };
static const char *const o_date[] = { "12-16-1978", "1978-12-16" };
static const char *const o_size[] = { "Blocks", "KB and MB" };
static const char *const o_sep[] = { "1,075", "1.075" };
static const char *const o_turbo[] = { "Off", "2 MHz", "4 MHz", "8 MHz", "16 MHz", "24 MHz", "32 MHz", "40 MHz", "48 MHz" };
static const char *const o_sounds[] = { "Off", "Warnings", "Alerts", "All" };
static const char *const o_svol[] = { "Low", "Medium", "High" };
static const char *const o_port[] = { "Port 1", "Port 2" };
static const char *const o_hold[] = { "1 Sec", "1.5 Sec", "2 Sec", "2.5 Sec", "3 Sec" };
static const char *const o_btn[] = { "1 Button", "2 Buttons", "3 Buttons" };

#define OP(x) ((const char **)(x))
static const frow crow[] = {
    { F_HEAD, "Player" },
    { F_CHK, "Autostart", &S.autostart, 0, 0, 0, 0, "RETURN or fire turns it on or off." },
    { F_CHK, "Next Folder", &S.nextfolder, 0, 0, 0, 0, "RETURN or fire turns it on or off." },
    { F_DROP, "Play Mode", &S.playmode, OP(o_play), 0, 5, 0, "RETURN or fire opens the list." },
    { F_NUM, "Volume", &S.volume, 0, 1, 10, 1, "Left and right: 1 to 10. Or type it.", 0 },
    { F_NUM, "Song Time", &S.songtime, 0, 30, 600, 30, "Left and right: 0:30 to 10:00.", 2 },
    { F_LINK | F_ULT, "Music Folder", S.folder, 0, 0, 0, 0, "RETURN or fire picks a folder." },
    { F_BLANK },
    { F_NOTE | F_ULT, "Gray settings need an Ultimate." },

    { F_HEAD, "Favorites" },
    { F_CHK, "Ask to Remove", &S.askfav, 0, 0, 0, 0, "Ask before * removes a favorite." },

    { F_HEAD, "Connection" },
    { F_TEXT, "Name", S.name, 0, 0, 40, 0, "Just type. Up to 40 characters." },
    { F_TEXT, "Host", S.host, 0, 0, 80, 0, "Just type. Up to 80 characters." },
    { F_NUM, "Port", &S.port, 0, 1, 65535u, 1, "Left and right: 1 to 65535. Or type.", 0 },
    { F_PASS, "Password", S.pass, 0, 0, 20, 0, "Just type. F5 shows it as you type." },
    { F_BLANK },
    { F_ACT, "Test Connection", (void *)act_test, 0, 0, 0, 0, "RETURN tries the connection now." },

    { F_HEAD, "Saving" },               /* (its row is 6 above List Edge: edgerows) */
    { F_CHK, "Backup Saves", &S.backup, 0, 0, 0, 0, "RETURN or fire turns it on or off." },

    { F_HEAD, "Look" },
    { F_DROP, "Screensaver", &S.saver, OP(o_saver), 0, 3, 0, "RETURN or fire opens the list." },
    { F_NUM, "Saver Delay", &S.saverdelay, OP(o_delay), 0, 4, 1, "Left and right: Off, 1 to 10 Min.", 1 },
    { F_COLOR, "Saver Color", &S.savercol, 0, 0, 0, 0, "RETURN or fire opens the colors." },
    { F_DROP, "List Columns", &S.listcols, OP(o_cols), 0, 2, 0, "3 shows more songs, 2 longer names." },
    { F_DROP, "List Edge", &S.listedge, OP(o_edge), 0, 3, 0, "What shows at the Long List's edge." },
    { F_DROP, "Border Letters", &S.bletright, OP(o_side), 0, 2, 0, "Which side the A-Z letters are on." },
    { F_DROP, "Border Gap", &S.bgap, OP(o_gap), 0, 3, 0, "Space between the names and bars." },
    { F_DROP, "Hint Position", &S.hintpos, OP(o_hpos), 0, 2, 0, "Where hints like this one go." },
    { F_DROP, "Hint Style", &S.hintinv, OP(o_hinv), 0, 2, 0, "Inverted puts this line on a strip." },
    { F_CHK, "CPU and REU", &S.facts, 0, 0, 0, 0, "Shows them on the top line." },

    { F_HEAD, "Clock and Formats" },
    { F_TIME, "Time", 0, 0, 0, 0, 0, "RETURN or fire sets the time." },
    { F_DROP, "Time Style", &S.timestyle, OP(o_time), 0, 2, 0, "RETURN or fire opens the list." },
    { F_DROP, "Date Style", &S.datestyle, OP(o_date), 0, 2, 0, "RETURN or fire opens the list." },
    { F_DROP, "Sizes", &S.sizes, OP(o_size), 0, 2, 0, "RETURN or fire opens the list." },
    { F_DROP, "Number Style", &S.numsep, OP(o_sep), 0, 2, 0, "RETURN or fire opens the list." },

    { F_HEAD, "Keys" },
    { F_KEY, "Pause", (void *)0, 0, 0, 0, 0, "RETURN or fire sets a new key." },
    { F_KEY, "Next Song", (void *)1, 0, 0, 0, 0, "RETURN or fire sets a new key." },
    { F_KEY, "Previous Song", (void *)2, 0, 0, 0, 0, "RETURN or fire sets a new key." },
    { F_KEY, "Favorite", (void *)3, 0, 0, 0, 0, "RETURN or fire sets a new key." },
    { F_BLANK },
    { F_ACT, "Default Keys", (void *)act_keys, 0, 0, 0, 0, "RETURN resets every key. Asks first." },

    { F_HEAD, "Joystick" },
    { F_CHK, "Joystick", &S.joyon, 0, 0, 0, 0, "RETURN or fire turns it on or off." },
    { F_DROP, "Port", &S.joyport, OP(o_port), 0, 2, 0, "Port 1 can type stray keys on a C64." },
    { F_DROP, "Buttons", &S.joybtn, OP(o_btn), 0, 3, 0, "Buttons 2 and 3 use the POT lines." },
    { F_NUM, "Hold Time", &S.joyhold, OP(o_hold), 0, 4, 1, "For Left (back) and Fire (menu).", 1 },
    { F_BLANK },
    { F_ACT, "Test Joystick", (void *)act_joy, 0, 0, 0, 0, "RETURN opens the Test Joystick box." },

    { F_HEAD, "Speed and Sound" },
    { F_DROP | F_FAST, "Turbo Speed", &S.turbo, OP(o_turbo), 0, 9, 0, "RETURN or fire opens the list." },
    { F_CHK | F_FAST, "Fast Loading", &S.fastload, 0, 0, 0, 0, "RETURN or fire turns it on or off." },
    { F_DROP, "Sounds", &S.sounds, OP(o_sounds), 0, 4, 0, "Warnings: problems. All: moves too." },
    { F_DROP, "Sound Volume", &S.sndvol, OP(o_svol), 0, 3, 0, "RETURN or fire opens the list." },
    { F_BLANK },
    { F_NOTE | F_FAST, "Gray settings need a fast CPU." },
};
#define NROWS (sizeof(crow) / sizeof(crow[0]))
#pragma bss-name (push, "BSS")
static u8 gfirst[9], gcount[9], ngroups;
static u8 gsk[9], nsk;       /* rows left out before each group and in all: a note that doesn't apply, and the blank row over it */
#pragma bss-name (pop)
static const char *const cfgkeys[8] = { "Save", "Undo", "Back", "Help", 0, 0, 0, 0 }   /* About and Quit belong to the main screens */;

/* ---- changed settings: a yellow * beside them, F3 Undo puts one back ---- */
static u16 soff(const frow *f) { return (u8 *)f->val - (u8 *)&S; }
static u8 changed(const frow *f)
{
    u8 k = f->kind & 0x3F, i;
    if (k == F_KEY) { i = (u8)(unsigned)f->val; return S.keys[i] != snap.keys[i]; }
    if (!f->val || k == F_ACT || k == F_TIME || soff(f) >= sizeof(S)) return 0;
    switch (k) {
    case F_CHK: case F_DROP: case F_COLOR:
        return *(u8 *)f->val != *((u8 *)&snap + soff(f));
    case F_NUM:
        return *(u16 *)f->val != *(u16 *)((u8 *)&snap + soff(f));
    case F_TEXT: case F_PASS: case F_LINK:
        return strcmp((char *)f->val, (char *)&snap + soff(f)) != 0;
    }
    return 0;
}

static void undo(const frow *f)
{
    u8 k = f->kind & 0x3F, i;
    if (k == F_KEY) { i = (u8)(unsigned)f->val; S.keys[i] = snap.keys[i]; return; }
    switch (k) {
    case F_CHK: case F_DROP: case F_COLOR: *(u8 *)f->val = *((u8 *)&snap + soff(f)); break;
    case F_NUM: *(u16 *)f->val = *(u16 *)((u8 *)&snap + soff(f)); break;
    case F_TEXT: case F_PASS: case F_LINK: strcpy((char *)f->val, (char *)&snap + soff(f)); break;
    }
}

/* ---- one long list that scrolls: a blank row under each heading and one between groups ---- */
#define VIS 18                          /* screen rows 3 to 20 */
#define RB (2 + VIS)
#define VTOT (NROWS + 2 * ngroups - 1 - nsk)
static u8 top;                          /* the list row at the top of the screen */
static u8 grp_of(u8 i) { u8 g = 0; while (g + 1 < ngroups && gfirst[g + 1] <= i) ++g; return g; }
static u8 vrow(u8 i) { u8 g = grp_of(i); return i + 2 * g + (i != gfirst[g]) - gsk[g]; }
static void crow_put(u8 i, u8 r, u8 sel)
{
    form_draw_row(&crow[i], r, sel);
    if (changed(&crow[i])) putch(r, 1, '*', YELLOW);
}
static void crow_draw(u8 i, u8 sel)
{
    u8 v = vrow(i);
    if (v >= top && v < top + VIS) crow_put(i, v - top + 3, sel);
}
/* list rows lo to hi, which are blank on the screen */
static u8 hid(u8 i)                     /* a note that doesn't apply, or the blank row over it */
{
    if (crow[i].kind == F_BLANK) ++i;
    return (crow[i].kind & 0x3F) == F_NOTE && !row_dis(&crow[i]);
}
static void cfg_rows(u8 lo, u8 hi, u8 sel)
{
    u8 i, v;
    for (i = 0; i < NROWS; ++i) {
        if (hid(i)) continue;
        v = vrow(i);
        if (v > hi) return;
        if (v >= lo) crow_put(i, v - top + 3, i == sel);
    }
}

/* zeros behind the end of each text, so old letters there don't count as a change */
static void tidy1(char *p, u8 n) { u8 i = strlen(p); while (i < n) p[i++] = 0; }
static void tidy(void)
{
    tidy1(S.name, sizeof(S.name)); tidy1(S.host, sizeof(S.host));
    tidy1(S.pass, sizeof(S.pass)); tidy1(S.folder, sizeof(S.folder));
}

static void cfg_keys(u8 sel)
{
    keybar((const char **)cfgkeys, changed(&crow[sel]) ? 0 : 0x02);   /* Undo gray when there's nothing to undo */
}

static char grpbuf[12];
static void cfg_bars(u8 sel)            /* the scroll bar, the hint and the status bar */
{
    u8 g = grp_of(sel);
    if (VTOT > VIS) scrollbar(39, 3, VIS, VTOT, VIS, top);
    hint(crow[sel].hint);
    strcpy(grpbuf, "Group "); strcat(grpbuf, utoa_(g + 1)); strcat(grpbuf, "/"); strcat(grpbuf, utoa_(ngroups));
    sect_set(crow[gfirst[g]].label, 0, grpbuf);
    section();
}

static u8 edgerows(void);
static void cfg_page(u8 sel)
{
    edgerows();                         /* (again: another part may have reloaded this one) */
    clrrows(2, R_HINT);
    cfg_rows(top, top + VIS - 1, sel);
    cfg_bars(sel);
}

static u8 next_sel(u8 i, s8 d)
{
    for (;;) {
        if (d > 0) { if (i + 1 >= NROWS) return 255; ++i; }
        else { if (i == 0) return 255; --i; }
        if (row_sel(&crow[i])) return i;
    }
}

/* the list row to have at the top so i is on the screen, with its heading if it's the first of its group */
static u8 top_for(u8 i)
{
    u8 v = vrow(i), t = top, h = gfirst[grp_of(i)];
    if (v >= t + VIS) t = v - VIS + 1;
    if (next_sel(i, 1) == 255) return VTOT > VIS ? VTOT - VIS : 0;      /* the last setting: what's under it shows too */
    if (next_sel(h, 1) == i) v = vrow(h);
    if (v < t) t = v;
    return t;
}

/* move the rows already on the screen, then draw only the new ones */
#pragma bss-name (push, "LOWBSS2")
static u8 rowb[39];
#pragma bss-name (pop)
static void row_copy(u8 to, u8 from)
{
    hiread(rowb, SCR + rowoff[from], 39);
    memcpy(SCR + rowoff[to], rowb, 39);
    memcpy(COLR + rowoff[to], COLR + rowoff[from], 39);
}
static void scroll_to(u8 t, u8 sel)
{
    u8 d, r;
    if (t == top) return;
    d = t > top ? t - top : top - t;
    if (d >= VIS) { top = t; clrrows(3, RB); cfg_rows(t, t + VIS - 1, sel); return; }
    if (t > top) {
        for (r = 3; r < 3 + VIS - d; ++r) row_copy(r, r + d);
        top = t; clrrows(3 + VIS - d, RB); cfg_rows(t + VIS - d, t + VIS - 1, sel);
    } else {
        for (r = RB; r >= 3 + d; --r) row_copy(r, r - d);
        top = t; clrrows(3, 2 + d); cfg_rows(t, t + d - 1, sel);
    }
}
static void go_to(u8 from, u8 to, u8 t)
{
    crow_draw(from, 0);
    scroll_to(t, to);
    crow_draw(to, 1);
    cfg_bars(to);
}

/* In Border needs a turbo, and its two rows (right after List Edge) are gray without it */
static u8 edge;
extern u8 sv_mode;
u8 saving(u8 what);
static u8 edgerows(void)
{
    frow *f = (frow *)crow + edge;
    u8 v = S.listedge == 3 ? 0 : ROW_OFF, o = f[1].fmt;
    f->max = BB_CAN ? 4 : 3;
    f[1].fmt = f[2].fmt = v;
    f[-6].fmt = sv_mode ? 0 : ROW_OFF;  /* Backup Saves: from a disk there is just the disk */
    return v != o;
}

void o_config(void)
{
    u8 sel, g, k, r, n, i;
    fast = mhz > 1;
    ngroups = nsk = 0;
    for (i = 0; i < NROWS; ++i) {
        if (crow[i].kind == F_HEAD) { gsk[ngroups] = nsk; gfirst[ngroups++] = i; }
        nsk += hid(i);
        gcount[ngroups - 1] = i - gfirst[ngroups - 1] + 1;
        if (crow[i].val == &S.listedge) edge = i;
    }
    edgerows();
    form_dirty = 0; F_typed = 0;
    F_labc = 3; F_valc = 20; F_valw = 18;
    top = 0;
    sel = next_sel(0, 1);
redraw:
    newscreen("Config");
    cfg_keys(sel);
    cfg_page(sel);
    for (;;) {
        k = getkey();
        r = vrow(sel) - top + 3;
        g = grp_of(sel);
        i = crow[sel].kind & 0x3F;
        if (k == K_DOWN || k == K_UP || k == '+' || k == '-') {   /* + and - jump by group, its heading at the top */
            F_typed = 0;
            if (k == '+' || k == '-') {
                if (k == '+' && g + 1 < ngroups) n = next_sel(gfirst[g + 1], 1);
                else if (k == '-' && g > 0) n = next_sel(gfirst[g - 1], 1);
                else n = 255;
            } else n = next_sel(sel, k == K_DOWN ? 1 : -1);
            if (n == 255) continue;
            sound(S_MOVE);
            i = top_for(n);
            if (k == '+' || k == '-') { i = vrow(gfirst[grp_of(n)]); if (i + VIS > VTOT) i = VTOT > VIS ? VTOT - VIS : 0; }
            go_to(sel, n, i);
            sel = n;
            cfg_keys(sel);
            continue;
        }
        if (k == K_F1) { tidy(); save_settings(); cfg_page(sel); cfg_keys(sel); continue; }
        if (k == K_F3) {
            if (!changed(&crow[sel])) continue;
            undo(&crow[sel]); apply(); F_typed = 0;
            sound(S_PRESS);
            crow_draw(sel, 1); cfg_keys(sel);
            if (edgerows()) { crow_draw(edge + 1, 0); crow_draw(edge + 2, 0); }
            hint(crow[sel].hint);
            msg(R_DONE, "Put Back");
            continue;
        }
        if (k == K_F7) { help_at(1); goto redraw; }
        if (k == K_F5 || k == K_BACK || k == K_STOP) {      /* never asks: the changes stay on, and Config wears a * */
            tidy();
            sound(S_BACK);
            return;
        }
        n = form_key(&crow[sel], k, r);
        apply();
        if (n == FK_NO) continue;
        if ((n & 0x7F) == FK_ALL) goto redraw;
        n &= 0x7F;
        if (n == FK_NEXT || n == FK_PREV) {
            i = next_sel(sel, n == FK_NEXT ? 1 : -1);
            if (i != 255) { go_to(sel, i, top_for(i)); sel = i; }
        }
        if (crow[sel].val == &S.backup && !S.backup) { if (!saving(2)) S.backup = 1; }
        crow_draw(sel, 1);
        if (edgerows()) { crow_draw(edge + 1, 0); crow_draw(edge + 2, 0); }
        cfg_keys(sel);
        hint(crow[sel].hint);
    }
}

