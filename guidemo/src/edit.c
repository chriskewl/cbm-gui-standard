#include "gui.h"

u8 edit_exit, edit_first;   /* edit_first: a key already typed that starts the editing */
static u8 E_warned;
static const char *E_task;
extern void (*blink_draw)(void);

static char undo[82];
static char *E_buf;
static u8 E_r, E_c, E_w, E_len, E_cur, E_off, E_flags, E_show;

static void E_draw(void)
{
    u8 la, ra, avail, need, vis, i, idx, ch, x, d = dimmed;
    dimmed = 0;
    E_len = strlen(E_buf);
    if (E_cur < E_off) E_off = E_cur;
    /* give back hidden text on the left when there is room again */
    while (E_off) {
        need = E_len - (E_off - 1) + (E_cur == E_len);
        if (need <= E_w - ((E_off - 1) > 0)) --E_off; else break;
    }
    for (;;) {
        la = E_off > 0;
        avail = E_w - la;
        need = E_len - E_off + (E_cur == E_len);
        ra = need > avail;
        vis = avail - ra;
        if (E_cur - E_off >= vis) { ++E_off; continue; }
        break;
    }
    x = E_c;
    if (la) putch(E_r, x++, SC_LEFT, YELLOW);
    for (i = 0; i < vis; ++i, ++x) {
        idx = E_off + i;
        if (idx < E_len) {
            ch = ((E_flags & E_PASS) && !E_show) ? '*' : E_buf[idx];
            if (idx == E_cur && blink_state) putch(E_r, x, sc(ch) ^ 0x80, WHITE);
            else putch(E_r, x, sc(ch), WHITE);
        } else if (idx == E_cur && blink_state) putch(E_r, x, SC_BLOCK, WHITE);
        else putch(E_r, x, SC_UNDER, MDGRAY);
    }
    if (ra) putch(E_r, x, SC_RIGHT, YELLOW);
    dimmed = d;
}

static void emsg(u8 role, const char *t)
{
    u8 d = dimmed;
    dimmed = 0; msg(role, t); dimmed = d;
    E_warned = 1;
}

static const char *const ek23[] = { "F1", "Done", "\x06", "Cancel", 0 };
static const char *const ek23p[] = { "F1", "Done", "\x06", "Cancel", "F3", "Show", 0 };
static const char *const ek24[] = { "HOME", "Start", "CLR", "Clear", "DEL", "Erase", 0 };

u8 edit_field(u8 r, u8 c, u8 w, char *buf, u8 max, u8 flags, const char *task)
{
    u8 k, ch, i, d = dimmed, res;
    E_buf = buf; E_r = r; E_c = c; E_w = w; E_flags = flags; E_show = 0;
    strcpy(undo, buf);
    E_len = strlen(buf); E_cur = E_len; E_off = 0;
    edit_exit = 0;
    dimmed = 0;
    keyflow((const char **)((flags & E_PASS) ? ek23p : ek23), (const char **)ek24, YELLOW);
    msg(R_ALERT, task);
    dimmed = d;
    E_task = task; E_warned = 0;
    blink_draw = E_draw;
    blink_start();
    for (;;) {
        if (edit_first) { k = edit_first; edit_first = 0; }
        else k = getkey();
        if (E_warned) {
            /* the warning goes once you do something else */
            E_warned = 0;
            dimmed = 0; msg_silent(R_ALERT, E_task); dimmed = d;
        }
        if (k == K_RET || k == K_F1 || k == K_UP || k == K_DOWN) { edit_exit = k; res = 1; break; }
        if (k == K_BACK || k == K_STOP) { strcpy(buf, undo); res = 0; sound(S_BACK); break; }
        ch = 0;
        if (k == K_LEFT) { if (E_cur) --E_cur; }
        else if (k == K_RIGHT) { if (E_cur < E_len) ++E_cur; }
        else if (k == K_HOME) E_cur = 0;
        else if (k == K_CLR) { buf[0] = 0; E_cur = 0; E_off = 0; }
        else if (k == K_DEL) {
            if (E_cur) { --E_cur; for (i = E_cur; i <= E_len; ++i) buf[i] = buf[i + 1]; }
        }
        else if (k == K_INST) {
            if (E_len >= max) emsg(R_WARN, "Field Full");
            else { for (i = E_len + 1; i > E_cur; --i) buf[i] = buf[i - 1]; buf[E_cur] = ' '; }
        }
        else if (k == K_F3 && (flags & E_PASS)) E_show ^= 1;
        else if (k >= 0x20 && k <= 0x3F) ch = k;
        else if (k >= 0x41 && k <= 0x5A) ch = k + 0x20;
        else if (k >= 0xC1 && k <= 0xDA) ch = k - 0x80;
        else if (k == 0x40) ch = '@';
        if (ch) {
            if ((flags & E_NUM) && (ch < '0' || ch > '9')) emsg(R_WARN, "Numbers Only");
            else if (E_len >= max) emsg(R_WARN, "Field Full");
            else {
                for (i = E_len + 1; i > E_cur; --i) buf[i] = buf[i - 1];
                buf[E_cur++] = ch;
            }
        }
        blink_start();
    }
    blink_on = 0; blink_draw = 0;
    dimmed = 0;
    msg_clear();
    dimmed = d;
    return res;
}
