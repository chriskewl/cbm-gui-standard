#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY1")
#pragma rodata-name ("OVRO1")
#pragma bss-name ("OVBS1")   /* at the top of the slot, above every part: Config calls other parts */
/* ---- key capture ---- */
static const char *const keyact[4] = { "Pause", "Next Song", "Previous Song", "Favorite" };

u8 capture(u8 a)
{
    u8 r = 2 + (19 - 9) / 2, k, j, old;
    static const char *lab[2] = { "Swap", "Cancel" };
    char b[40];
    dlg_open();
    box(r, 9, "Press a Key", YELLOW);
    strcpy(b, "Press the new key for "); strcat(b, keyact[a]); strcat(b, ".");
    put(r + 2, 5, b, WHITE);
    put(r + 4, 5, "Waiting" G_ELL, LTGREEN);
    put(r + 6, 5, "\x06 or RUN/STOP cancels.", LTGRAY);
    hint_at(21, "Not RETURN, cursor keys or F-keys.");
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
        hint_at(21, "");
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

    { F_HEAD, "Favorites" },
    { F_CHK, "Ask to Remove", &S.askfav, 0, 0, 0, 0, "Ask before * removes a favorite." },

    { F_HEAD, "Connection" },
    { F_TEXT, "Name", S.name, 0, 0, 40, 0, "Just type. Up to 40 characters." },
    { F_TEXT, "Host", S.host, 0, 0, 80, 0, "Just type. Up to 80 characters." },
    { F_NUM, "Port", &S.port, 0, 1, 65535u, 1, "Left and right: 1 to 65535. Or type.", 0 },
    { F_PASS, "Password", S.pass, 0, 0, 20, 0, "Just type. F3 shows it as you type." },
    { F_BLANK },
    { F_ACT, "Test Connection", (void *)act_test, 0, 0, 0, 0, "RETURN tries the connection now." },

    { F_HEAD, "Look" },
    { F_DROP, "Screensaver", &S.saver, OP(o_saver), 0, 3, 0, "RETURN or fire opens the list." },
    { F_NUM, "Saver Delay", &S.saverdelay, OP(o_delay), 0, 4, 1, "Left and right: Off, 1 to 10 minutes.", 1 },
    { F_COLOR, "Saver Color", &S.savercol, 0, 0, 0, 0, "RETURN or fire opens the colors." },
    { F_DROP, "List Columns", &S.listcols, OP(o_cols), 0, 2, 0, "3 shows more songs, 2 longer names." },
    { F_DROP, "List Edge", &S.listedge, OP(o_edge), 0, 3, 0, "What the Long List shows on its edge." },
    { F_DROP, "Border Letters", &S.bletright, OP(o_side), 0, 2, 0, "Which side the A-Z letters are on." },
    { F_DROP, "Border Gap", &S.bgap, OP(o_gap), 0, 3, 0, "Space between the names and both bars." },
    { F_LINK | F_ULT, "Music Folder", S.folder, 0, 0, 0, 0, "RETURN or fire picks a folder." },
    { F_BLANK },
    { F_NOTE | F_ULT, "Gray settings need an Ultimate." },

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
    { F_DROP, "Buttons", &S.joybtn, OP(o_btn), 0, 3, 0, "Buttons 2 and 3 are read through POT." },
    { F_NUM, "Hold To Go Back", &S.joyhold, OP(o_hold), 0, 4, 1, "Hold Left this long: 1 to 3 seconds.", 1 },
    { F_BLANK },
    { F_ACT, "Test Joystick", (void *)act_joy, 0, 0, 0, 0, "RETURN opens the Test Joystick box." },

    { F_HEAD, "Speed and Sound" },
    { F_DROP | F_FAST, "Turbo Speed", &S.turbo, OP(o_turbo), 0, 9, 0, "RETURN or fire opens the list." },
    { F_CHK | F_FAST, "Fast Loading", &S.fastload, 0, 0, 0, 0, "RETURN or fire turns it on or off." },
    { F_DROP, "Sounds", &S.sounds, OP(o_sounds), 0, 4, 0, "Warnings: no Done. All: adds moves." },
    { F_DROP, "Sound Volume", &S.sndvol, OP(o_svol), 0, 3, 0, "RETURN or fire opens the list." },
    { F_BLANK },
    { F_NOTE | F_FAST, "Gray settings need a fast CPU." },
};
#define NROWS (sizeof(crow) / sizeof(crow[0]))
static u8 gfirst[8], gcount[8], ngroups;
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

static u8 grp_of(u8 i);
static void crow_draw(u8 i, u8 sel)
{
    u8 r = 3 + i - gfirst[grp_of(i)];
    form_draw_row(&crow[i], r, sel);
    if (changed(&crow[i])) putch(r, 1, '*', YELLOW);
}

static u8 any_changed(void)
{
    u8 i;
    for (i = 0; i < NROWS; ++i) if (changed(&crow[i])) return 1;
    return 0;
}

static void cfg_keys(u8 sel)
{
    keybar((const char **)cfgkeys, changed(&crow[sel]) ? 0 : 0x02);   /* Undo gray when there's nothing to undo */
}

static u8 grp_of(u8 i) { u8 g = 0; while (g + 1 < ngroups && gfirst[g + 1] <= i) ++g; return g; }

static char grpbuf[12];
static void cfg_page(u8 g, u8 sel)
{
    u8 i;
    clrrows(2, 21);
    for (i = gfirst[g]; i < gfirst[g] + gcount[g]; ++i) crow_draw(i, i == sel);
    hint(crow[sel].hint);
    strcpy(grpbuf, "Group "); strcat(grpbuf, utoa_(g + 1)); strcat(grpbuf, "/"); strcat(grpbuf, utoa_(ngroups));
    sect_set(crow[gfirst[g]].label, 0, grpbuf);
    section();
}

static u8 next_sel(u8 i, s8 d)
{
    for (;;) {
        if (d > 0) { if (i + 1 >= NROWS) return 255; ++i; }
        else { if (i == 0) return 255; --i; }
        if (row_sel(&crow[i])) return i;
    }
}

static void save(void)
{
    msg(R_ALERT, "Saving: Settings");
    waitframes(40);
    memcpy(&snap, &S, sizeof(S));
    form_dirty = 0;
    msg(R_DONE, "Saved: Settings");
}

/* In Border needs a turbo, and its two rows (right after List Edge) are gray without it */
static u8 edge;
static u8 edgerows(void)
{
    frow *f = (frow *)crow + edge;
    u8 v = S.listedge == 3 ? 0 : ROW_OFF, o = f[1].fmt;
    f->max = BB_CAN ? 4 : 3;
    f[1].fmt = f[2].fmt = v;
    return v != o;
}

void o_config(void)
{
    u8 sel, g, k, r, n, i;
    static const char *lab3[3] = { "Save", "Discard", "Cancel" };
    fast = mhz > 1;
    ngroups = 0;
    for (i = 0; i < NROWS; ++i) {
        if (crow[i].kind == F_HEAD) gfirst[ngroups++] = i;
        gcount[ngroups - 1] = i - gfirst[ngroups - 1] + 1;
        if (crow[i].val == &S.listedge) edge = i;
    }
    edgerows();
    memcpy(&snap, &S, sizeof(S));
    form_dirty = 0; F_typed = 0;
    F_labc = 3; F_valc = 20; F_valw = 18;
    sel = next_sel(0, 1);
redraw:
    edgerows();                         /* (again: another part may have reloaded this one) */
    newscreen("Config");
    cfg_keys(sel);
    g = grp_of(sel);
    cfg_page(g, sel);
    for (;;) {
        k = getkey();
        r = 3 + sel - gfirst[g];
        i = crow[sel].kind & 0x3F;
        if (k == K_DOWN || k == K_UP || k == '+' || k == '-') {   /* + and - always change the group */
            F_typed = 0;
            if (k == '+' || k == '-') {
                if (k == '+' && g + 1 < ngroups) n = next_sel(gfirst[g + 1], 1);
                else if (k == '-' && g > 0) n = next_sel(gfirst[g - 1], 1);
                else n = 255;
            } else n = next_sel(sel, k == K_DOWN ? 1 : -1);
            if (n == 255) continue;
            sound(S_MOVE);
            i = sel; sel = n;
            if (grp_of(sel) != g) { g = grp_of(sel); cfg_page(g, sel); }
            else { crow_draw(i, 0); crow_draw(sel, 1); hint(crow[sel].hint); }
            cfg_keys(sel);
            continue;
        }
        if (k == K_F1) { save(); cfg_page(g, sel); cfg_keys(sel); continue; }
        if (k == K_F3) {
            if (!changed(&crow[sel])) continue;
            undo(&crow[sel]); apply(); F_typed = 0;
            sound(S_PRESS);
            crow_draw(sel, 1); cfg_keys(sel);
            if (edgerows()) { crow_draw(edge + 1, 0); crow_draw(edge + 2, 0); }
            msg(R_DONE, "Put Back");
            continue;
        }
        if (k == K_F7) { help_at(1); goto redraw; }
        if (k == K_F5 || k == K_BACK || k == K_STOP) {
            if (any_changed()) {
                n = dialog(WHITE, "Unsaved Changes", "Save your changes?", "Discard puts them back.", 0, 3, lab3, 2);
                if (n == 2) continue;
                if (n == 0) save();
                else { memcpy(&S, &snap, sizeof(S)); apply(); }
            }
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
            if (i != 255 && grp_of(i) == g) { crow_draw(sel, 0); sel = i; }
        }
        crow_draw(sel, 1);
        if (edgerows()) { crow_draw(edge + 1, 0); crow_draw(edge + 2, 0); }
        cfg_keys(sel);
        hint(crow[sel].hint);
    }
}

