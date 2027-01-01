#include "gui.h"
#pragma code-name ("OVERLAY4")
#pragma rodata-name ("OVRO4")
extern u8 joy_raw, joy_b2, joy_b3;
#include <stdlib.h>
#include <cbm.h>

extern char *timestr(u8 h, u8 m);
extern const char **cur_keys;
void joy_settle(void);
extern u8 hour24, minute;
void set_listedge(u8 e);
void reset_c64(void);
extern const char **cur_keys;

/* ---------------- Crash screen ---------------- */
static void cput(u8 r, u8 c, const char *s, u8 col) { put(r, c, s, col); }

void o_crash(void)
{
    static const char *lab[2] = { "Restart", "Quit" };
    u8 r, c, i, n, sel;
    char b[24];
    msg_clear();                /* a status message still counting down would draw its bar over the report */
    cur_keys = 0;               /* no key bar here, so no joystick menu of it either */
    copy_rom_font();
    memset(SCR, 0x20, 1000);
    memset(COLR, WHITE, 1000);
    font_rom();
    /* the full 40x25 Error box, pink frame */
    putch(0, 0, 0x70, LTRED); fill(0, 1, 38, SC_LINE, LTRED); putch(0, 39, 0x6E, LTRED);
    putch(24, 0, 0x6D, LTRED); fill(24, 1, 38, SC_LINE, LTRED); putch(24, 39, 0x7D, LTRED);
    for (r = 1; r < 24; ++r) { putch(r, 0, SC_VLINE, LTRED); putch(r, 39, SC_VLINE, LTRED); }
    put(0, 8, " GUI Demo Crash Report ", LTRED | REV);
    /* the QR code, quarter blocks, white on black */
    n = qr_n;
    for (r = 0; r < n; ++r) for (c = 0; c < n; ++c) { SCR[rowoff[3 + r] + 2 + c] = qr[r * n + c]; COLR[rowoff[3 + r] + 2 + c] = WHITE; }
    c = 2 + n - 2 + 3;
    cput(4, c, "Scan QR code to", YELLOW);
    cput(5, c, "report crash.", YELLOW);
    cput(7, c, "Can't scan?", LTGRAY);
    cput(8, c, "Type details at:", LTGRAY);
    cput(10, c, "s.chriskewl.com", CYAN);
    cput(11, c, "/8a6d", CYAN);
    i = 3 + n - 2 - 6;
    /* the same rows as the report page's form: names orange, values light red (Chris) */
    {
        static const char *const rep[5] = { "Version 0.0", "Build 00", "PC DEAD SP FF P 00", "A 00 X 00 Y 00", "Test (ZZ)" };
        static const u8 val[] = { 8,9,10, 46,47, 83,84,85,86, 91,92, 96,97, 122,123, 127,128, 132,133, 165,166,167,168 };   /* row * 40 + column */
        for (r = 0; r < 5; ++r) cput(i + 2 + r, c, rep[r], ORANGE);
        for (r = 0; r < sizeof(val); ++r) COLR[rowoff[i + 2] + c + val[r]] = LTRED;
    }
    sound(S_WARN);
    sel = 0;
    for (;;) {
        for (i = 0; i < 2; ++i) {
            fill(22, 6 + i * 15, 13, 0x20, (i == sel ? CYAN : LTGRAY) | REV);
            put(22, 6 + i * 15 + (13 - strlen(lab[i])) / 2, lab[i], (i == sel ? CYAN : LTGRAY) | REV);
        }
        n = getkey();
        if (n == K_LEFT && sel) { sel = 0; sound(S_MOVE); }
        else if (n == K_RIGHT && !sel) { sel = 1; sound(S_MOVE); }
        else if (n == K_RET) break;
    }
    sound(S_PRESS);
    memset(SCR, 0x20, 1000);           /* clear first: ck.fnt must never show the QR */
    if (sel == 1) reset_c64();
    font_ck();
    extra(3);                          /* Restart: everything loads again. Only back from here if that part can't load */
}

/* ---------------- Missing hardware ---------------- */
void o_missing(void)
{
    static const char *lab[2] = { "Settings", "Quit" };
    u8 r = 2 + (19 - 12) / 2, n;
    dlg_open();
    box(r, 12, "Needs an Ultimate", LTRED);
    put(r + 2, 5, "Ultimate Mode needs a C64", WHITE);
    put(r + 3, 5, "Ultimate or Ultimate 64.", WHITE);
    put(r + 5, 5, "Turn on the Command Interface", LTGRAY);
    put(r + 6, 5, "in the Ultimate menu, or pick", LTGRAY);
    put(r + 7, 5, "a different Music Drive.", LTGRAY);
    sound(S_WARN);
    n = dlg_buttons(r + 9, 2, lab, 0);
    dlg_close();
    if (n == 0) config();
    else if (n == 1) msg(R_WARN, "A Real Program Would Quit");
}

/* ---------------- Status bar messages ---------------- */
void o_messages(void)
{
    static u8 step = 0;
    u8 n;
    char b[20];
    switch (step++ % 5) {
    case 0:
        msg(R_ALERT, "Saving: Settings");
        waitframes(frames_per_sec() * 3 / 2);
        msg(R_DONE, "Saved: Settings");
        break;
    case 1: msg(R_WARN, "Drive 9 Not Answering"); break;
    case 2: msg(R_DONE, "Downloaded: Lyrics.txt"); break;
    case 3:
        for (n = 5; n; --n) {
            strcpy(b, "Autoplay In: "); strcat(b, utoa_(n));
            msg(R_ALERT, b);
            if (n == 5) sound(S_ALERT);      /* once, not at every count */
            waitframes(frames_per_sec());
        }
        msg(R_DONE, "Started: Autoplay");
        break;
    case 4: msg(R_DONE, "Playing: Brothers In Arms (Live At Wembley 1985)"); break;
    }
}
/* ---- color picker: 16 colors, two columns of 8, C64 order ---- */
static u8 C_r, C_cur;

static void C_item(u8 i, u8 hl)
{
    u8 y = C_r + 4 + (i & 7), x = (i < 8) ? 5 : 19;
    if (hl) {
        putch(y, x, '(', CYAN | REV);
        putch(y, x + 1, i == C_cur ? SC_BALL : 0x20, CYAN | REV);
        putch(y, x + 2, ')', CYAN | REV);
    } else {
        putch(y, x, '(', MDGRAY);
        putch(y, x + 1, i == C_cur ? SC_BALL : 0x20, LTGREEN);
        putch(y, x + 2, ')', MDGRAY);
    }
    if (i == 0) { putch(y, x + 4, SC_STRIPE, DKGRAY); putch(y, x + 5, SC_STRIPE, DKGRAY); }
    else { putch(y, x + 4, SC_BLOCK, i); putch(y, x + 5, SC_BLOCK, i); }
    putcut(y, x + 7, colnames[i], hl ? WHITE : LTGRAY, i < 8 ? 6 : 8);
}

u8 o_colorpick(const char *t, const char *q, u8 cur)
{
    static const char *okc[2] = { "OK", "Cancel" };
    u8 i, sel = cur, k, inb = 0, bsel = 0, res;
    C_r = dlg_top(16); C_cur = cur;
    dlg_open();
    box(C_r, 16, t, WHITE);
    put(C_r + 2, 5, q, WHITE);
    for (i = 0; i < 16; ++i) C_item(i, i == sel);
    buttons(C_r + 13, 2, okc, 255);
    hint_at(R_HINT, "RETURN Picks One.");
    sound(S_DING);
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { sound(S_BACK); res = 255; break; }
        if (inb) {
            if (k == K_UP) { inb = 0; sel = bsel ? 15 : 7; buttons(C_r + 13, 2, okc, 255); C_item(sel, 1); sound(S_MOVE); }
            else if (k == K_LEFT && bsel) { bsel = 0; buttons(C_r + 13, 2, okc, 0); sound(S_MOVE); }
            else if (k == K_RIGHT && !bsel) { bsel = 1; buttons(C_r + 13, 2, okc, 1); sound(S_MOVE); }
            else if (k == K_RET) { sound(S_PRESS); res = bsel ? 255 : C_cur; break; }
            continue;
        }
        i = sel;
        if (k == K_UP && (sel & 7)) --sel;
        else if (k == K_DOWN) {
            if ((sel & 7) < 7) ++sel;
            else { C_item(sel, 0); inb = 1; bsel = sel >= 8; buttons(C_r + 13, 2, okc, bsel); sound(S_MOVE); continue; }
        }
        else if (k == K_LEFT && sel >= 8) sel -= 8;
        else if (k == K_RIGHT && sel < 8) sel += 8;
        else if (k == K_RET) { sound(S_PRESS); k = C_cur; C_cur = sel; C_item(k, 0); C_item(sel, 1); continue; }
        if (i != sel) { C_item(i, 0); C_item(sel, 1); sound(S_MOVE); }
    }
    dlg_close();
    return res;
}

/* ---- Set Time ---- */
extern u8 hour24, minute, timestyle;
char *timestr(u8 h, u8 m);
static u8 T_r, T_h, T_m, T_pm, T_sel, T_amsel, T_typed;

static void T_draw(void)
{
    static const char *okc[2] = { "Set", "Cancel" };
    u8 y = T_r + 4, hh, on;
    char b[8];
    hh = T_h;
    if (timestyle == 0) { hh = T_h % 12; if (!hh) hh = 12; }
    putn(T_r + 2, 5, "Time now:", WHITE, 11);
    putn(T_r + 2, 16, timestr(T_h, T_m), WHITE, 10);
    /* Hour */
    put(y, 5, "Hour", T_sel == 0 ? WHITE : LTGRAY);
    strcpy(b, "< "); strcat(b, utoa_(hh)); strcat(b, " >");
    fill(y, 15, 8, 0x20, WHITE);
    if (T_sel == 0) put(y, 15, b, CYAN | REV);
    else { put(y, 15, "<", MDGRAY); put(y, 17, utoa_(hh), LTGRAY); put(y, 17 + strlen(utoa_(hh)) + 1, ">", MDGRAY); }
    ++y;
    put(y, 5, "Minute", T_sel == 1 ? WHITE : LTGRAY);
    b[0] = '<'; b[1] = ' '; b[2] = '0' + T_m / 10; b[3] = '0' + T_m % 10; b[4] = ' '; b[5] = '>'; b[6] = 0;
    fill(y, 15, 8, 0x20, WHITE);
    if (T_sel == 1) put(y, 15, b, CYAN | REV);
    else { put(y, 15, "<", MDGRAY); b[4] = 0; put(y, 17, b + 2, LTGRAY); put(y, 20, ">", MDGRAY); }
    ++y;
    if (timestyle == 0) {
        for (on = 0; on < 2; ++on) {
            u8 x = on ? 23 : 15, hl = (T_sel == 2 && T_amsel == on), is = (T_pm == on);
            putch(y, x, '(', hl ? CYAN | REV : MDGRAY);
            putch(y, x + 1, is ? SC_BALL : 0x20, hl ? CYAN | REV : LTGREEN);
            putch(y, x + 2, ')', hl ? CYAN | REV : MDGRAY);
            put(y, x + 4, on ? "PM" : "AM", hl ? WHITE : LTGRAY);
        }
    }
    buttons(T_r + (timestyle ? 9 : 10), 2, okc, T_sel == 3 ? 0 : (T_sel == 4 ? 1 : 255));
    if (T_sel == 0) hint_at(R_HINT, timestyle ? "Left and right: 0 to 23. Or type it." : "Left and right: 1 to 12. Or type it.");
    else if (T_sel == 1) hint_at(R_HINT, "Left and right: 0 to 59. Or type it.");
    else if (T_sel == 2) hint_at(R_HINT, "RETURN picks AM or PM.");
    else hint_at(R_HINT, T_sel == 3 ? "RETURN sets the clock." : "RETURN leaves it as it was.");
}

u8 o_settime(void)
{
    u8 h = timestyle ? 12 : 13, k, last, v, mx, res = 0;
    T_r = dlg_top(h);
    T_h = hour24; T_m = minute; T_pm = hour24 >= 12; T_sel = 0; T_amsel = T_pm; T_typed = 0;
    dlg_open();
    box(T_r, h, "Set Time", WHITE);
    T_draw();
    sound(S_DING);
    last = timestyle ? 4 : 4;
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { sound(S_BACK); break; }
        if (k == K_UP && T_sel) { T_typed = 0; T_sel = (T_sel == 3 || T_sel == 4) ? (timestyle ? 1 : 2) : T_sel - 1; sound(S_MOVE); }
        else if (k == K_DOWN && T_sel < 3) { T_typed = 0; T_sel = (T_sel == 1 && timestyle) ? 3 : T_sel + 1; sound(S_MOVE); }
        else if (T_sel == 0 && (k == K_LEFT || k == K_RIGHT)) {
            if (timestyle) T_h = (k == K_RIGHT) ? (T_h + 1) % 24 : (T_h + 23) % 24;
            else { v = T_h % 12; v = (k == K_RIGHT) ? (v + 1) % 12 : (v + 11) % 12; T_h = v + (T_pm ? 12 : 0); }
            T_typed = 0; sound(S_MOVE);
        } else if (T_sel == 1 && (k == K_LEFT || k == K_RIGHT)) {
            T_m = (k == K_RIGHT) ? (T_m + 1) % 60 : (T_m + 59) % 60; T_typed = 0; sound(S_MOVE);
        } else if (T_sel == 2 && (k == K_LEFT || k == K_RIGHT)) { T_amsel = (k == K_RIGHT); sound(S_MOVE); }
        else if (T_sel >= 3 && (k == K_LEFT || k == K_RIGHT)) { T_sel = (k == K_RIGHT) ? 4 : 3; sound(S_MOVE); }
        else if (k == K_RET) {
            sound(S_PRESS);
            if (T_sel == 2) { T_pm = T_amsel; T_h = (T_h % 12) + (T_pm ? 12 : 0); }
            else if (T_sel == 3) { hour24 = T_h; minute = T_m; res = 1; break; }
            else if (T_sel == 4) break;
            else { T_typed = 0; ++T_sel; if (T_sel == 2 && timestyle) T_sel = 3; }
        } else if (k >= '0' && k <= '9' && T_sel < 2) {
            /* typing: the first digit replaces, the next is added on */
            mx = (T_sel == 1) ? 59 : (timestyle ? 23 : 12);
            v = k - '0';
            if (T_typed) v += 10 * (T_sel ? T_m : (timestyle ? T_h : (T_h % 12 ? T_h % 12 : 12)));
            if (v > mx || (T_sel == 0 && !timestyle && T_typed && v == 0)) { msg(R_WARN, T_sel ? "Minute Must Be 0 to 59" : (timestyle ? "Hour Must Be 0 to 23" : "Hour Must Be 1 to 12")); }
            else {
                if (T_sel == 1) T_m = v;
                else if (timestyle) T_h = v;
                else T_h = (v % 12) + (T_pm ? 12 : 0);
                if (T_typed || v * 10 > mx) { T_typed = 0; ++T_sel; if (T_sel == 2 && timestyle) T_sel = 3; }
                else T_typed = 1;
            }
        }
        (void)last;
        T_draw();
    }
    dlg_close();
    return res;
}

/* ---- Input dialog box: a short question that needs typed text ---- */
u8 o_input_box(const char *t, const char *q, char *buf, u8 max, const char *okword)
{
    const char *lab[2];
    u8 r, res, k, sel = 0;
    lab[0] = okword; lab[1] = "Cancel";
    r = dlg_top(9);
    dlg_open();
    box(r, 9, t, WHITE);
    put(r + 2, 5, q, WHITE);
    buttons(r + 6, 2, lab, 0);
    sound(S_DING);
    for (;;) {
        /* typing starts straight away */
        res = edit_field(r + 4, 5, 30, buf, max, 0, "Typing: Name");
        restore_dimmed(R_STAT, 24);
        if (res == 0) { res = 255; break; }
        if (edit_exit == K_UP) continue;    /* nothing above the field: keep typing */
        if (edit_exit == K_DOWN) {
            /* on the buttons */
            putn(r + 4, 5, buf, LTGRAY, 30);
            buttons(r + 6, 2, lab, sel);
            for (;;) {
                k = getkey();
                if (k == K_LEFT && sel) { sel = 0; buttons(r + 6, 2, lab, 0); sound(S_MOVE); }
                else if (k == K_RIGHT && !sel) { sel = 1; buttons(r + 6, 2, lab, 1); sound(S_MOVE); }
                else if (k == K_UP) { sound(S_MOVE); break; }
                else if (k == K_RET) { sound(S_PRESS); res = sel ? 255 : 0; goto done; }
                else if (k == K_BACK || k == K_STOP) { sound(S_BACK); res = 255; goto done; }
            }
            sel = 0; buttons(r + 6, 2, lab, 0);
            continue;
        }
        res = 0; break;     /* RETURN presses the highlighted button */
    }
done:
    dlg_close();
    return res;
}

/* ---- Test Joystick ---- */

void o_testjoy(void)
{
    u8 r = dlg_top(13), tested = 0, k, held, hold_t = 0, fire_h = 0, all, c, back, b_up, done, flash = 0, ready = 0;
    u8 need = hold_frames(), say = need / 3;   /* Hold Time, and when the line speaks up */
    static const char *lab[2] = { "Close", "Keep Testing" };
    char b[64], secs[17];
    static const char *const nm[7] = { "Up", "Down", "Left", "Right", "Fire", "Button 2", "Button 3" };
    if (say < frames_per_sec() / 2) say = frames_per_sec() / 2;       /* a tap says nothing */
    strcpy(secs, "Hold for "); strcat(secs, utoa_(joy_hold >> 1)); strcat(secs, joy_hold & 1 ? ".5 Sec" : " Sec");
    all = (joy_buttons == 3) ? 0x7F : (joy_buttons == 2 ? 0x3F : 0x1F);
    dlg_open();
again:
    box(r, 13, "Test Joystick", WHITE);
    sound(S_DING);
    back = joy_buttons == 3 ? 0x40 : (joy_buttons == 2 ? 0x20 : 0);
    b_up = 0; done = 255;
    for (;;) {
        waitframe(); tick();
        joyscan();
        held = joy_raw & 0x1F;
        if (joy_b2) held |= 0x20;
        if (joy_b3) held |= 0x40;
        /* the Back button is tested like the rest: it closes the box only when it's let go and
           pressed again after everything has turned green */
        if (!(held & back)) b_up = 1;
        else if (b_up) { b_up = 0; if ((tested & all) == all) break; }
        tested |= held;
        /* Left held (back, like the \x06 key): a third of the way the line says what holding does; once it's long enough the
           arrow flashes and the line says to let go. Letting go is what closes the box, so nothing carries over */
        if (held & 4) { if (hold_t < 255) ++hold_t; }
        else { if (ready) break; hold_t = 0; }
        if (!ready && hold_t >= need) { ready = 1; flash = 0; sound(S_DING); }
        k = ready ? 3 : (hold_t >= say ? 2 : (back && (tested & all) == all));
        if (k != done) {
            done = k;
            /* what leaves the box, with the Hold Time; the Back button joins once all is green */
            strcpy(b, k == 1 ? "or hold Left " : "Exit: \x06 or hold Left ");
            strcat(b, secs + 9); strcat(b, ".");
            putn(r + 9, 5, k != 1 ? "" : (back == 0x40 ? "Exit: Button 3 or \x06," : "Exit: Button 2 or \x06,"), LTGRAY, 30);
            putn(r + 10, 5, k == 3 ? "Let go of Left to go back." : (k == 2 ? "Keep holding to go back." : b), k >= 2 ? WHITE : LTGRAY, 30);
        }
        if (ready && ++flash >= (pal ? 34 : 40)) flash = 0;      /* on and off a third of a second each, as the cursor */
        k = cbm_k_getin();
        /* the stick: four arrows in a cross */
        c = 10;
        putch(r + 3, c, SC_UP, (held & 1) ? YELLOW : ((tested & 1) ? LTGREEN : DKGRAY));
        putch(r + 7, c, SC_DOWN, (held & 2) ? YELLOW : ((tested & 2) ? LTGREEN : DKGRAY));
        putch(r + 5, c - 2, SC_LEFT, (held & 4) ? (flash >= (pal ? 17 : 20) ? DKGRAY : YELLOW) : ((tested & 4) ? LTGREEN : DKGRAY));
        putch(r + 5, c + 2, SC_RIGHT, (held & 8) ? YELLOW : ((tested & 8) ? LTGREEN : DKGRAY));
        /* the buttons */
        put(r + 3, 17, " Fire ", ((held & 0x10) ? YELLOW : ((tested & 0x10) ? LTGREEN : DKGRAY)) | REV);
        put(r + 4, 18, "Press", LTGRAY);
        if (joy_buttons >= 2) {
            put(r + 3, 25, " Button 2 ", ((held & 0x20) ? YELLOW : ((tested & 0x20) ? LTGREEN : DKGRAY)) | REV);
            put(r + 4, 25, joy_buttons == 3 ? "Open Menu" : "Go Back", LTGRAY);
        }
        if (joy_buttons == 3) {
            put(r + 6, 25, " Button 3 ", ((held & 0x40) ? YELLOW : ((tested & 0x40) ? LTGREEN : DKGRAY)) | REV);
            put(r + 7, 25, "Go Back", LTGRAY);
        }
        if (joy_buttons < 3) {
            if (!(held & 0x10)) fire_h = 0; else if (fire_h < 255) ++fire_h;
            c = fire_h >= need ? LTGREEN : DKGRAY;
            put(r + 6, 17, secs, c); put(r + 7, 17, "to open a Menu", c);
        }
        if (k == K_BACK || k == K_STOP) break;
    }
    joy_settle();
    if ((tested & all) != all) {
        /* name what's left, on as many lines as it takes */
        strcpy(b, "");
        for (k = 0, c = 0; k < 7; ++k) if (((all >> k) & 1) && !((tested >> k) & 1)) {
            if (c) strcat(b, ", ");
            strcat(b, nm[k]); ++c;
        }
        strcat(b, ".");
        box_inside(r, 13);
        box(r, 13, "Not Tested", WHITE);
        put(r + 2, 5, "Not everything was tested:", WHITE);
        if (strlen(b) <= 30) put(r + 3, 5, b, LTGRAY);
        else {
            for (k = 30; b[k] != ' ' || b[k - 1] != ','; --k) ;   /* between names, not inside one */
            b[k] = 0; put(r + 3, 5, b, LTGRAY); put(r + 4, 5, b + k + 1, LTGRAY);
        }
        if (dlg_buttons(r + 10, 2, lab, 1)) { hold_t = ready = flash = 0; box_inside(r, 13); goto again; }   /* \x06 is Keep Testing too */
    }
    dlg_close();
}
