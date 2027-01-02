#include "version.h"
#include "gui.h"
#include "set.h"

u8 dimmed;



const u16 rowoff[25] = {0,40,80,120,160,200,240,280,320,360,400,440,480,520,560,600,640,680,720,760,800,840,880,920,960};

/* \x01.. glyph escapes */
static const u8 glyph[32] = {
    0x20, SC_CHECK, SC_BALL, SC_ELL, SC_DOWN, SC_RIGHT, SC_LEFT, SC_UP,
    SC_HEART, SC_STRIPE, 0x20, SC_BLOCK, SC_LINE, 0x20, SC_VLINE, 0x70,
    0x6E, 0x6D, 0x7D, SC_UNDER, SC_CHECKER, 0x6C, 0x7B, 0x7F,
    0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20 };

u8 sc(u8 ch)
{
    if (ch < 32) return glyph[ch];
    if (ch >= 'a' && ch <= 'z') return ch - 96;
    if (ch >= 'A' && ch <= 'Z') return ch;
    if (ch < 64) return ch;
    if (ch == '@') return 0;
    if (ch == '[') return 0x1B;
    if (ch == ']') return 0x1D;
    if (ch == '_') return SC_UNDER;
    if (ch == 0x5E) return SC_UP;       /* the up arrow key's own character (^ in ASCII) */
    return 0x20;
}

#include "xlat.inc"
extern u8 px_r, px_c, px_col, px_n, px_pad, px_code, graymode;
extern const char *px_s;
u8 putx(void);
void fillx(void);

void put(u8 r, u8 c, const char *s, u8 col)
{
    px_r = r; px_c = c; px_s = s; px_col = col; px_n = 40; px_pad = 0;
    putx();
}

void putcut(u8 r, u8 c, const char *s, u8 col, u8 n)
{
    px_r = r; px_c = c; px_s = s; px_col = col; px_n = n; px_pad = 1;
    putx();
}

void fill(u8 r, u8 c, u8 n, u8 code, u8 col)
{
    px_r = r; px_c = c; px_n = n; px_code = code; px_col = col;
    fillx();
}

void putch(u8 r, u8 c, u8 code, u8 col)
{
    px_r = r; px_c = c; px_n = 1; px_code = code; px_col = col;
    fillx();
}

u8 putn(u8 r, u8 c, const char *s, u8 col, u8 n)
{
    u8 len = strlen(s);
    if (len <= n) { putcut(r, c, s, col, n); return 0; }
    /* cut, trailing spaces trimmed, then the ellipsis */
    len = n - 1;
    while (len && s[len - 1] == ' ') --len;
    putcut(r, c, s, col, len);
    putch(r, c + len, SC_ELL, col);
    if (len + 1 < n) fill(r, c + len + 1, n - len - 1, 0x20, col);
    return 1;
}

/* the box's sides, from the title bar to the status bar. A scroll bar or a list's letters go over them */
static void side(u8 r) { putch(r, 0, SC_VLINE, DKGRAY); putch(r, 39, SC_VLINE, DKGRAY); }

void clrrows(u8 r0, u8 r1)
{
    memset(SCR + rowoff[r0], 0x20, (r1 - r0 + 1) * 40);
    memset(COLR + rowoff[r0], LTGRAY, (r1 - r0 + 1) * 40);
    for (; r0 <= r1; ++r0) if (r0 > 1 && r0 < R_STAT) side(r0);
}

/* the new rows' room, without the box's sides: wiping the scroll bar's column would make it blink at 1 MHz */
void clrin(u8 r0, u8 r1)
{
    for (; r0 <= r1; ++r0) { memset(SCR + rowoff[r0] + 1, 0x20, 38); memset(COLR + rowoff[r0] + 1, LTGRAY, 38); }
}

static char nbuf[7];
char *utoa_(u16 v)
{
    u8 i = 6;
    nbuf[6] = 0;
    do { nbuf[--i] = '0' + v % 10; v /= 10; } while (v);
    return nbuf + i;
}

void putnum(u8 r, u8 c, u16 v, u8 col) { put(r, c, utoa_(v), col); }

/* ---- status line (row 0) ---- */
void status_line(void)
{
    char b[12];
    u8 n;
    fill(0, 0, 40, 0x20, DKGRAY);
    put(0, 13, "GUI", WHITE);
    put(0, 17, "Demo", YELLOW);
    put(0, 22, "v" VERSION, WHITE);
    if (!S.facts) return;                /* CPU and REU, in Look: off unless someone wants them */
    strcpy(b, utoa_(mhz)); strcat(b, " MHz");
    put(0, 1, b, DKGRAY);
    if (has_reu) {
        if (reu_kb >= 1024) { strcpy(b, "REU "); strcat(b, utoa_(reu_kb >> 10)); strcat(b, "MB"); }
        else { strcpy(b, "REU "); strcat(b, utoa_(reu_kb)); strcat(b, "KB"); }
    } else strcpy(b, "No REU");
    n = strlen(b);
    put(0, 39 - n, b, DKGRAY);
}

/* ---- bars (title bar row 1, section bar row 22) ---- */
static const u8 rolecol[5] = { WHITE, LTBLUE, YELLOW, LTRED, LTGREEN };
static const u8 rolepri[5] = { 2, 3, 0, 1, 1 };
static u8 glow[40];
/* an item's width: never past the bar, whatever the text */
static u8 iw(const char *s) { unsigned n = strlen(s); return n > 34 ? 36 : n + 2; }

void bar(u8 row, u8 n, const char **txt, const u8 *role)
{
    u8 keep[3], i, j, k, m, pos[3], w[3], ok, x, d;
    for (i = 0; i < n; ++i) keep[i] = 1;
    for (;;) {
        /* collect kept items */
        m = 0;
        for (i = 0; i < n; ++i) if (keep[i]) { w[m] = iw(txt[i]); pos[m] = i; ++m; }
        if (m < 2) break;
        /* positions */
        if (m == 2) { j = 3; k = 37 - w[1]; ok = (j + w[0] < k - 1); }
        else { j = 34 - w[0] - w[1] - w[2]; ok = j < 34 && j >= 4; }    /* 2 columns or more on each side */
        if (ok) break;
        /* drop the least important kept item */
        k = 255; x = 0;
        for (i = 0; i < n; ++i) if (keep[i] && rolepri[role[i]] >= x) { x = rolepri[role[i]]; k = i; }
        keep[k] = 0;
    }
    memset(glow, 0, 40);
    /* items */
    m = 0;
    for (i = 0; i < n; ++i) if (keep[i]) pos[m++] = i;
    for (i = 0; i < m; ++i) w[i] = iw(txt[pos[i]]);
    for (i = 0; i < m; ++i) {
        if (m == 1) x = (40 - w[0]) / 2;
        else if (m == 2) x = i ? 37 - w[1] : 3;
        else x = i == 0 ? 3 : (i == 1 ? 3 + w[0] + (u8)(34 - w[0] - w[1] - w[2]) / 2 : 37 - w[2]);
        k = pos[i];
        for (d = 1; d <= 4; ++d) {
            j = (d <= 2) ? 2 : 1;
            if (x > d && glow[x - d] < j) glow[x - d] = j;
            if (x + w[i] - 1 + d < 39 && glow[x + w[i] - 1 + d] < j) glow[x + w[i] - 1 + d] = j;
        }
        for (j = 0; j < w[i]; ++j) glow[x + j] = 9;
        putch(row, x, 0x20, rolecol[role[k]] | REV);
        putn(row, x + 1, txt[k], rolecol[role[k]] | REV, w[i] - 2);
        putch(row, x + w[i] - 1, 0x20, rolecol[role[k]] | REV);
    }
    for (x = 0; x < 40; ++x)           /* the line, with corners at the screen's edges, always dark gray: the two bars box the screen in */
        if (glow[x] != 9) putch(row, x, x == 0 ? 0x6D + (row == 1) * 3 : x == 39 ? 0x7D - (row == 1) * 15 : SC_LINE, glow[x] == 2 ? LTGRAY : (glow[x] == 1 ? MDGRAY : DKGRAY));
}

void title(const char *t)
{
    u8 r = R_TITLE;
    bar(1, 1, &t, &r);
}

const char *sect_t[3];   /* the status bar's texts: ovl.c keeps them right across part switches */
static const char *msg_t;
static u8 msg_role;
u8 msg_timer;

void sect_set(const char *l, const char *c, const char *r)
{
    sect_t[0] = l; sect_t[1] = c; sect_t[2] = r;
}


void section(void)
{
    const char *t[3];
    u8 ro[3], n = 0, i;
    graymode = dimmed;
    if (msg_t) { t[0] = msg_t; ro[0] = msg_role; n = 1; }
    else if (sect_t[0]) { t[0] = sect_t[0]; ro[0] = R_INFO; n = 1; }
    for (i = 1; i < 3; ++i) if (sect_t[i]) { t[n] = sect_t[i]; ro[n] = R_INFO; ++n; }
    bar(R_STAT, n, t, ro);
    graymode = 0;
}

#pragma bss-name (push, "LOWBSS")   /* scratch: written before read */
static char msgbuf[40];
#pragma bss-name (pop)
static u8 msg_quiet;
/* the end of a path that fits in w: the folder it lands in matters most,
   so a long path loses its front and starts with the ellipsis */
#pragma bss-name (push, "LOWBSS")
static char ptail[41];
#pragma bss-name (pop)
const char *pathtail(const char *p, u8 w)
{
    u8 n = strlen(p);
    if (n <= w) return p;
    ptail[0] = 3;
    strcpy(ptail + 1, p + n - (w - 1));
    return ptail;
}

void msg(u8 role, const char *t)
{
    /* a message that doesn't fit ends in the ellipsis */
    if (strlen(t) > 34) { memcpy(msgbuf, t, 33); msgbuf[33] = 3; msgbuf[34] = 0; }
    else strcpy(msgbuf, t);
    msg_t = msgbuf; msg_role = role;
    msg_timer = (role == R_ALERT) ? 0 : frames_per_sec() * 3;
    if (!msg_quiet) {
        if (role == R_DONE) sound(S_DONE);
        else if (role == R_WARN) sound(S_WARN);
        /* an Alert message is silent: only one that needs the user plays Alert, once, where it starts */
    }
    section();
}

/* the same, with no sound (putting a status back) */
void msg_silent(u8 role, const char *t)
{
    msg_quiet = 1; msg(role, t); msg_quiet = 0;
}

void msg_clear(void)
{
    if (!msg_t) return;
    msg_t = 0; msg_timer = 0;
    section();
}

/* ---- key bar ---- */
static const u8 kcol[8] = { 1, 11, 21, 31, 1, 11, 21, 31 };
static const char *const kcap[8] = { "F1", "F3", "F5", "F7", "F2", "F4", "F6", "F8" };
const char **cur_keys;

u8 one_row;
void keybar(const char **labels, u8 graymask)
{
    u8 i, r, gray;
    cur_keys = labels;
    one_row = !(labels[4] || labels[5] || labels[6] || labels[7]);
    clrrows(R_KEYS, 24);
    if (one_row) side(22);              /* the box is a row taller */
    for (i = 0; i < 8; ++i) {
        if (!labels[i]) continue;
        r = i < 4 ? R_KEYS : 24;
        gray = graymask & (1 << i);          /* can't be used now: the key and its word both go gray */
        put(r, kcol[i], kcap[i], (gray ? DKGRAY : CYAN) | REV);
        put(r, kcol[i] + 3, labels[i], gray ? DKGRAY : WHITE);
    }
    if (labels[2] && labels[2][0] == 'C' && unsaved()) putch(R_KEYS, kcol[2] + 2, '*', YELLOW);   /* F5*Config */
}

void pagekeys(u8 p, u8 last)
{
    static const char *const pk[2] = { "-", "+" }, *const pl[2] = { "Prev", "Next" };
    u8 i, on;
    for (i = 0; i < 2; ++i) {
        on = i ? p < last : p;
        put(R_KEYS, kcol[i], pk[i], (on ? CYAN : DKGRAY) | REV);
        put(R_KEYS, kcol[i] + 3, pl[i], on ? WHITE : DKGRAY);
    }
}

void keyflow(const char **row23, const char **row24, u8 capcol)
{
    u8 x, r;
    const char **p;
    cur_keys = 0;
    clrrows(23, 24);
    for (r = 23; r <= 24; ++r) {
        p = (r == 23) ? row23 : row24;
        x = 1;
        while (p && *p) {
            put(r, x, p[0], capcol | REV);
            x += strlen(p[0]) + 1;
            put(r, x, p[1], WHITE);
            x += strlen(p[1]) + 2;
            p += 2;
        }
    }
}

/* ---- dimming ---- */
void dim(void)
{
    memcpy(savecol, COLR, 1000);
    hiread(savescr, SCR, 1000);
    memset(COLR, DKGRAY, 1000);
    dimmed = 1;
}

void undim(void)
{
    memcpy(SCR, savescr, 1000);
    memcpy(COLR, savecol, 1000);
    dimmed = 0;
}

/* ---- dialog box frame (34 wide, cols 3-36) ---- */
void box(u8 r, u8 h, const char *t, u8 fcol)
{
    u8 y, n, d = dimmed;
    dimmed = 0;
    putch(r, 3, 0x70, fcol); fill(r, 4, 32, SC_LINE, fcol); putch(r, 36, 0x6E, fcol);
    putch(r + h - 1, 3, 0x6D, fcol); fill(r + h - 1, 4, 32, SC_LINE, fcol); putch(r + h - 1, 36, 0x7D, fcol);
    for (y = r + 1; y < r + h - 1; ++y) {
        putch(y, 3, SC_VLINE, fcol); fill(y, 4, 32, 0x20, WHITE); putch(y, 36, SC_VLINE, fcol);
    }
    n = strlen(t) + 2;
    y = 3 + (34 - n) / 2;
    putch(r, y, 0x20, fcol | REV); put(r, y + 1, t, fcol | REV); putch(r, y + n - 1, 0x20, fcol | REV);
    dimmed = d;
}

void box_inside(u8 r, u8 h)
{
    u8 y;
    for (y = r + 1; y < r + h - 1; ++y) fill(y, 4, 32, 0x20, WHITE);
}

/* 1 button: centered 13; 2: columns of 15 (bars 13); 3: columns of 10 (bars 8) */
void buttons(u8 r, u8 n, const char **lab, u8 sel)
{
    u8 i, w, x, l, d = dimmed;
    dimmed = 0;
    fill(r, 4, 32, 0x20, WHITE);
    w = (n == 3) ? 8 : 13;
    for (i = 0; i < n; ++i) {
        if (n == 1) x = 13;
        else if (n == 2) x = 6 + i * 15;
        else x = 6 + i * 10;
        fill(r, x, w, 0x20, (i == sel ? CYAN : LTGRAY) | REV);
        l = strlen(lab[i]);
        put(r, x + (w - l) / 2, lab[i], (i == sel ? CYAN : LTGRAY) | REV);
    }
    dimmed = d;
}

/* the hint line. A hint (fact = 0) is centered or on the left (Hint Position). Details have the name on the
   left and one fact at the right end. Hint Style: plain, or a mid gray strip 38 wide. The words are in
   columns 2 to 37 either way, so nothing moves when the style changes */
void hint_line(u8 row, const char *t, const char *fact)
{
    /* a name is light gray, its fact and a hint are mid gray. Inverted is the same colors, flipped */
    u8 d = dimmed, n = strlen(t), f = fact ? strlen(fact) : 0, x = 2;
    u8 inv = S.hintinv && n ? REV : 0, col = (fact ? LTGRAY : MDGRAY) | inv, fc = MDGRAY | inv;
    dimmed = 0;
    fill(row, 1, 38, 0x20, inv ? col : BLACK);
    if (!f && !S.hintpos && n < 36) x = (40 - n) / 2;     /* alone on the line, a name goes where hints go */
    putn(row, x, t, col, f ? 35 - f : 38 - x);     /* padded to column 37 at most */
    if (f) { if (inv) fill(row, 37 - f, f + 2, 0x20, fc); put(row, 38 - f, fact, fc); }
    dimmed = d;
}

void hint_at(u8 row, const char *t) { hint_line(row, t, 0); }

void hint(const char *t) { hint_at(R_HINT, t); }

/* scroll bar: track of mid gray checker, light gray thumb sized to the share shown */
void scrollbar(u8 col, u8 r0, u8 h, u16 total, u16 shown, u16 top)
{
    u8 th, tp, y;
    if (total <= shown) return;          /* (its column was cleared, and has its side line again) */
    th = (u8)(((unsigned long)h * shown + total / 2) / total);
    if (th < 1) th = 1;
    if (top + shown >= total) tp = h - th;
    else tp = (u8)(((unsigned long)(h - th) * top + (total - shown) / 2) / (total - shown));
    for (y = 0; y < h; ++y) {
        if (y >= tp && y < tp + th) putch(r0 + y, col, SC_BLOCK, LTGRAY);
        else putch(r0 + y, col, SC_CHECKER, MDGRAY);
    }
}

void newscreen(const char *t)
{
    one_row = 0;
    clrrows(1, 24);
    status_line();
    title(t);
    sect_set(0, 0, 0);
}
