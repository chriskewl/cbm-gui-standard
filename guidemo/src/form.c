#include "gui.h"
#include "set.h"

u8 F_labc = 3, F_valc = 20, F_valw = 18, F_typed, form_dirty;
#define DW 12

/* ---- the settings ---- */


settings S = {
    1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 1, 2, 1, 1, 1, 0, YELLOW, 0, 1, 1, 0, 0, 0,
    2, 7, 180, 6502, 2,
    "Cottonwood BBS", "cottonwood.servebbs.com", "demo1234", "/Usb1/CGSC/",
    { 'P', 'N', 'B', '*' },
    0, 1
};
typedef u8 snap_fits[1 - (sizeof(settings) > 248) * 2];   /* AT_ADDBBS - AT_SNAP */

u8 fast, listedge, timestyle, hour24 = 9, minute = 5;
char *music_folder = S.folder;
u8 *keyset = S.keys;
static const u8 savermins[5] = { 0, 1, 2, 5, 10 };

void apply(void)
{
    listedge = S.listedge; timestyle = S.timestyle;
    sounds = S.sounds; sndvol = S.sndvol;
    saver_min = savermins[S.saverdelay]; saver_kind = S.saver; saver_col = S.savercol;
    joy_on = S.joyon; joy_port = S.joyport + 1; joy_buttons = S.joybtn + 1; joy_hold = S.joyhold + 2;
    status_line();                       /* CPU and REU shows at once */
}

/* save.c finds them; what it has to say waits for the first screen */
u8 saving(u8 what);
extern u8 sv_mode;
u8 sv_role;
void settings_init(void) {
    sv_role = saving(0);
    apply(); memcpy(&snap, &S, sizeof(S)); }
void set_listedge(u8 e) { S.listedge = e; apply(); }

/* ---- snap is what was last saved. Settings work at once and stay on until Quit; saving is F1's job ---- */
u8 unsaved(void)
{
    return memcmp(&S, &snap, sizeof(S)) != 0;       /* (Config clears what's left behind the end of its texts) */
}
void save_settings(u8 what)                     /* 1 F1, 2 the question at the start, 3 Save Backup, 4 Load Backup (save.c) */
{
    if (what == 1) { msg(R_ALERT, "Saving: Settings"); waitframes(40); }
    what = saving(what);
    apply();
    if (what) msg(what, (char *)workmem + AT_OVS);
}

#pragma bss-name (push, "LOWBSS2")   /* scratch: written before read */
static char tbuf[12];
#pragma bss-name (pop)
char *timestr(u8 h, u8 m)
{
    u8 i = 0, hh = h;
    if (timestyle == 0) { hh = h % 12; if (!hh) hh = 12; }
    else tbuf[i++] = '0' + hh / 10, hh %= 10;
    if (hh >= 10) tbuf[i++] = '1', hh -= 10;
    tbuf[i++] = '0' + hh;
    tbuf[i++] = ':'; tbuf[i++] = '0' + m / 10; tbuf[i++] = '0' + m % 10;
    if (timestyle == 0) { tbuf[i++] = ' '; tbuf[i++] = h >= 12 ? 'P' : 'A'; tbuf[i++] = 'M'; }
    tbuf[i] = 0;
    return tbuf;
}

/* ---- key names (for key capture) ---- */
#pragma bss-name (push, "LOWBSS2")   /* scratch: written before read */
static char kn[8];
#pragma bss-name (pop)
const char *keyname(u8 k)
{
    switch (k) {
    case ' ': return "SPACE";
    case K_RET: return "RETURN";
    case K_BACK: return "\x06";
    case K_UP: return "Up";
    case K_DOWN: return "Down";
    case K_LEFT: return "Left";
    case K_RIGHT: return "Right";
    case K_HOME: return "HOME";
    case K_CLR: return "CLR";
    case K_DEL: return "DEL";
    case K_INST: return "INST";
    case K_F1: return "F1";
    case K_F3: return "F3";
    case K_F2: return "F2";
    case K_F4: return "F4";
    }
    if (k >= 0x41 && k <= 0x5A) { kn[0] = k; kn[1] = 0; return kn; }       /* letter: show capital */
    if (k >= 0xC1 && k <= 0xDA) { kn[0] = 'S'; kn[1] = '+'; kn[2] = k - 0x80; kn[3] = 0; return kn; }
    if (k >= 0x21 && k <= 0x40) { kn[0] = k; kn[1] = 0; return kn; }
    return "?";
}

/* ---- row drawing ---- */
u8 row_dis(const frow *f) { return ((f->kind & F_FAST) && !fast) || ((f->kind & F_ULT) && !has_uci) || f->fmt == ROW_OFF; }
u8 row_sel(const frow *f)
{
    u8 k = f->kind & 0x3F;
    return k != F_HEAD && k != F_NOTE && k != F_BLANK && !row_dis(f);
}

#pragma bss-name (push, "LOWBSS3")   /* scratch: written before read */
static char nb[24];
#pragma bss-name (pop)
const char *numtext(const frow *f)
{
    u16 v = *(u16 *)f->val;
    if (f->fmt == 1) return f->opts[v];
    if (f->fmt == 2) {
        strcpy(nb, utoa_(v / 60)); strcat(nb, ":");
        if (v % 60 < 10) strcat(nb, "0");
        strcat(nb, utoa_(v % 60));
        return nb;
    }
    return utoa_(v);
}

static void frame_field(u8 r, const char *txt, u8 sym, u8 col, u8 sel, u8 dis, u8 swatch)
{
    u8 x = F_valc, c;
    c = dis ? DKGRAY : MDGRAY;
    if (sel) c = CYAN | REV;
    putch(r, x, 0x1B, c);
    ++x;
    if (swatch != 255) {
        if (swatch == 0) { putch(r, x, SC_STRIPE, DKGRAY); putch(r, x + 1, SC_STRIPE, DKGRAY); }
        else { putch(r, x, SC_BLOCK, swatch); putch(r, x + 1, SC_BLOCK, swatch); }
        putch(r, x + 2, 0x20, sel ? CYAN | REV : BLACK);
        putn(r, x + 3, txt, sel ? CYAN | REV : (dis ? DKGRAY : col), DW - 4);
    } else putn(r, x, txt, sel ? CYAN | REV : (dis ? DKGRAY : col), DW - 1);
    x += DW - 1;
    putch(r, x, 0x20, sel ? CYAN | REV : BLACK);
    putch(r, x + 1, sym, sel ? CYAN | REV : DKGRAY);
    putch(r, x + 2, 0x1D, c);
}

u8 F_side;                              /* which of the two is lit: 0 left, 1 right */
void form_draw_row(const frow *f, u8 r, u8 sel)
{
    u8 k = f->kind & 0x3F, dis = row_dis(f), lc, x, i;
    const char *t;
    char *s;
    if (F_labc == 3) fill(r, 1, 38, 0x20, WHITE);   /* full-width form (Config) */
    else fill(r, 4, 32, 0x20, WHITE);                /* inside a dialog box: keep the frame */
    if (k == F_BLANK) return;
    if (k == F_HEAD) { put(r, F_labc - 2, f->label, WHITE); return; }
    if (k == F_NOTE) { if (dis) put(r, F_labc, f->label, DKGRAY); return; }
    lc = dis ? DKGRAY : (sel ? WHITE : LTGRAY);
    if (k != F_ACT && k != F_ACT2) put(r, F_labc, f->label, lc);
    switch (k) {
    case F_CHK:
        i = *(u8 *)f->val;
        if (dis && f->fmt != ROW_OFF) i = 0;     /* the machine can't do it: off. Not used right now: as it is */
        if (sel) {
            putch(r, F_valc, 0x1B, CYAN | REV); putch(r, F_valc + 1, i ? SC_CHECK : 0x20, CYAN | REV); putch(r, F_valc + 2, 0x1D, CYAN | REV);
        } else {
            putch(r, F_valc, 0x1B, dis ? DKGRAY : MDGRAY);
            putch(r, F_valc + 1, i ? SC_CHECK : 0x20, dis ? DKGRAY : LTGREEN);
            putch(r, F_valc + 2, 0x1D, dis ? DKGRAY : MDGRAY);
        }
        break;
    case F_DROP:
        i = dis && f->fmt != ROW_OFF ? 0 : *(u8 *)f->val;
        frame_field(r, f->opts[i], SC_DOWN, LTGRAY, sel, dis, 255);
        break;
    case F_COLOR:
        i = *(u8 *)f->val;
        frame_field(r, colnames[i], SC_DOWN, LTGRAY, sel, dis, i);
        break;
    case F_LINK:
        frame_field(r, pathtail((const char *)f->val, DW - 1), SC_RIGHT, LTGRAY, sel, dis, 255);
        break;
    case F_TIME:
        frame_field(r, timestr(hour24, minute), SC_RIGHT, LTGRAY, sel, dis, 255);
        break;
    case F_NUM:
        t = numtext(f);
        x = F_valc;
        if (sel) { putch(r, x, '<', CYAN | REV); putch(r, x + 1, 0x20, CYAN | REV); put(r, x + 2, t, CYAN | REV);
                   x += 2 + strlen(t); putch(r, x, 0x20, CYAN | REV); putch(r, x + 1, '>', CYAN | REV); }
        else { putch(r, x, '<', dis ? DKGRAY : MDGRAY); put(r, x + 2, t, dis ? DKGRAY : LTGRAY);
               x += 2 + strlen(t); putch(r, x + 1, '>', dis ? DKGRAY : MDGRAY); }
        break;
    case F_TEXT:
    case F_PASS:
        s = (char *)f->val;
        if (k == F_PASS) { for (i = 0; s[i] && i < 22; ++i) nb[i] = '*'; nb[i] = 0; s = nb; }
        if (sel) { fill(r, F_valc - 1, F_valw + 2, 0x20, CYAN | REV); putn(r, F_valc, s, CYAN | REV, F_valw); }
        else putn(r, F_valc, s, LTGRAY, F_valw);
        break;
    case F_ACT:
        fill(r, F_valc, 17, 0x20, (sel ? CYAN : LTGRAY) | REV);
        put(r, F_valc + (17 - strlen(f->label)) / 2, f->label, (sel ? CYAN : LTGRAY) | REV);
        break;
    case F_ACT2:                                /* two buttons that belong together share a row */
        for (i = 0; i < 2; ++i) {
            x = i ? F_valc : F_labc;
            lc = (dis ? DKGRAY : sel && i == F_side ? CYAN : LTGRAY) | REV;
            fill(r, x, 15, 0x20, lc);
            put(r, x + 2, i ? (const char *)f->opts : f->label, lc);
        }
        break;
    case F_KEY:
        t = keyname(keyset[(u8)(unsigned)f->val]);
        if (sel) { fill(r, F_valc - 1, 8, 0x20, CYAN | REV); put(r, F_valc, t, CYAN | REV); }
        else put(r, F_valc, t, YELLOW);
        break;
    }
}

#pragma bss-name (push, "LOWBSS3")   /* scratch: written before read */
static char qbuf[40];
#pragma bss-name (pop)
static const char *question(const char *label)
{
    u8 i;
    strcpy(qbuf, "Pick the ");
    for (i = 0; label[i]; ++i) qbuf[9 + i] = (label[i] >= 'A' && label[i] <= 'Z') ? label[i] + 32 : label[i];
    qbuf[9 + i] = '.'; qbuf[10 + i] = 0;
    return qbuf;
}

/* number typing: first digit replaces, next digits add on */
static u8 F_digits(u16 max) { return max >= 10000 ? 5 : max >= 1000 ? 4 : max >= 100 ? 3 : max >= 10 ? 2 : 1; }

u8 form_key(const frow *f, u8 k, u8 r)
{
    u8 kind = f->kind & 0x3F, n;
    u16 *v = (u16 *)f->val, nv;
    char b[40];
    if (kind == F_NUM) {
        if (k == K_LEFT || k == K_RIGHT || (k == K_RET && f->fmt)) {
            F_typed = 0;
            if (k == K_LEFT) { if (*v > f->min) *v -= f->step; else return FK_NO; }
            else { if (*v + f->step <= f->max) *v += f->step; else if (k == K_RET) *v = f->min; else return FK_NO; }
            form_dirty = 1; sound(S_MOVE);
            return FK_ROW;
        }
        if (k >= '0' && k <= '9' && f->fmt == 0) {
            nv = k - '0';
            if (F_typed) nv += *v * 10;
            if (F_typed && (*v > 6553 || nv > f->max)) nv = 65535u;
            if (nv > f->max || (nv < f->min && F_typed + 1 >= F_digits(f->max))) {
                strcpy(b, f->label); strcat(b, " Must Be "); strcat(b, utoa_(f->min)); strcat(b, " to "); strcat(b, utoa_(f->max));
                msg(R_WARN, b);
                return FK_ROW;
            }
            *v = nv; ++F_typed; form_dirty = 1;
            if (F_typed >= F_digits(f->max) || nv * 10 > f->max) { F_typed = 0; return FK_NEXT; }
            return FK_ROW;
        }
        if (k == K_RET) return FK_NEXT;
        return FK_NO;
    }
    if (kind == F_ACT2 && (k == K_LEFT || k == K_RIGHT)) {
        n = k == K_RIGHT;
        if (n == F_side) return FK_NO;
        F_side = n; sound(S_MOVE);
        return FK_ROW;
    }
    if (kind == F_DROP && (k == K_LEFT || k == K_RIGHT)) {
        n = *(u8 *)f->val;
        if (k == K_LEFT) { if (!n) return FK_NO; --n; }
        else { if (n + 1 >= f->max) return FK_NO; ++n; }
        *(u8 *)f->val = n; form_dirty = 1; sound(S_MOVE);
        return FK_ROW;
    }
    /* a text field takes typing straight away: no RETURN needed */
    if ((kind == F_TEXT || kind == F_PASS) && k != '+' && k != '-' && ((k >= 0x20 && k <= 0x5A) || (k >= 0xC1 && k <= 0xDA))) { edit_first = k; k = K_RET; }
    if (k != K_RET) return FK_NO;
    sound(S_PRESS);
    switch (kind) {
    case F_CHK:
        *(u8 *)f->val ^= 1; form_dirty = 1;
        return FK_ROW;
    case F_DROP:
        n = choice(f->label, question(f->label), f->opts, f->max, *(u8 *)f->val);
        if (n != 255 && n != *(u8 *)f->val) { *(u8 *)f->val = n; form_dirty = 1; }
        return FK_ROW;
    case F_COLOR:
        n = colorpick(f->label, "Which color for the saver?", *(u8 *)f->val);
        if (n != 255 && n != *(u8 *)f->val) { *(u8 *)f->val = n; form_dirty = 1; }
        return FK_ROW;
    case F_TIME:
        if (settime()) { strcpy(b, "Set: Clock "); strcat(b, timestr(hour24, minute)); msg(R_DONE, b); }
        return FK_ROW;
    case F_LINK:
        if (folderpick((char *)f->val, "Pick Music Folder")) { form_dirty = 1; strcpy(b, "Picked: "); strcat(b, pathtail((char *)f->val, 26)); msg(R_DONE, b); }
        return FK_ALL;
    case F_KEY:
        if (capture((u8)(unsigned)f->val)) form_dirty = 1;
        return FK_ALL;     /* a swap changes another row too */
    case F_ACT: case F_ACT2:
        ((void (*)(void))f->val)();
        return FK_ALL;
    case F_TEXT:
    case F_PASS:
        strcpy(b, "Editing: "); strcat(b, f->label);
        form_draw_row(f, r, 0);
        put(r, F_labc, f->label, WHITE);
        fill(r, F_valc - 1, 1, 0x20, WHITE);
        n = edit_field(r, F_valc, F_valw, (char *)f->val, (u8)f->max, kind == F_PASS ? E_PASS : 0, b);
        if (n) form_dirty = 1;
        if (edit_exit == K_UP) return FK_PREV | 0x80;
        if (edit_exit == K_DOWN || edit_exit == K_RET) return FK_NEXT | 0x80;
        return FK_ROW | 0x80;     /* 0x80: key bar needs redrawing */
    }
    return FK_NO;
}

