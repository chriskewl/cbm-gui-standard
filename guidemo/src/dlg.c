#include "gui.h"
#include <cbm.h>

static u8 depth;
extern const char **cur_keys;
extern u8 joy_raw, joy_b2, joy_b3;
void joyscan(void);
extern void (*blink_draw)(void);

void dlg_open(void) { if (!depth++) dim(); }
void dlg_close(void) { if (!--depth) undim(); }

u8 dlg_top(u8 h) { return 2 + (19 - h) / 2; }

/* put rows r0..r1 back to how they were behind the box, dimmed */
void restore_dimmed(u8 r0, u8 r1)
{
    memcpy(SCR + rowoff[r0], savescr + rowoff[r0], (r1 - r0 + 1) * 40);
    memset(COLR + rowoff[r0], DKGRAY, (r1 - r0 + 1) * 40);
}

u8 dlg_buttons(u8 r, u8 n, const char **lab, u8 sel)
{
    u8 k;
    buttons(r, n, lab, sel);
    for (;;) {
        k = getkey();
        if (k == K_LEFT && sel > 0) { --sel; sound(S_MOVE); buttons(r, n, lab, sel); }
        else if (k == K_RIGHT && sel < n - 1) { ++sel; sound(S_MOVE); buttons(r, n, lab, sel); }
        else if (k == K_RET) { sound(S_PRESS); return sel; }
        else if (k == K_BACK || k == K_STOP) { sound(S_BACK); return 255; }
    }
}

/* ---- list dialog: 0 = plain pick list, 1 = pick one (radio), 2 = pick several ---- */
static const char **L_opt;
static u8 L_mode, L_n, L_cur, L_top, L_vis, L_r, L_y0;
static u16 L_bits;

static void L_item(u8 i, u8 hl)
{
    u8 y = L_y0 + (i - L_top), on;
    if (L_mode == 0) {
        fill(y, 4, 31, 0x20, hl ? CYAN | REV : LTGRAY);
        putcut(y, 5, L_opt[i], hl ? CYAN | REV : LTGRAY, 29);
        return;
    }
    on = (L_mode == 1) ? (i == L_cur) : ((L_bits >> i) & 1);
    fill(y, 4, 31, 0x20, WHITE);
    if (hl) {
        putch(y, 5, L_mode == 1 ? '(' : 0x1B, CYAN | REV);
        putch(y, 6, on ? (L_mode == 1 ? SC_BALL : SC_CHECK) : 0x20, CYAN | REV);
        putch(y, 7, L_mode == 1 ? ')' : 0x1D, CYAN | REV);
    } else {
        putch(y, 5, L_mode == 1 ? '(' : 0x1B, MDGRAY);
        putch(y, 6, on ? (L_mode == 1 ? SC_BALL : SC_CHECK) : 0x20, LTGREEN);
        putch(y, 7, L_mode == 1 ? ')' : 0x1D, MDGRAY);
    }
    putcut(y, 9, L_opt[i], hl ? WHITE : LTGRAY, 26);
}

static void L_all(u8 sel)
{
    u8 i;
    for (i = L_top; i < L_top + L_vis; ++i) L_item(i, i == sel);
    if (L_n > L_vis) scrollbar(35, L_y0, L_vis, L_n, L_vis, L_top);
}

static u8 listdlg(u8 mode, const char *t, const char *q, const char **opt, u8 n, u8 cur, const char *btn)
{
    static const char *okc[2] = { "OK", "Cancel" };
    const char *one[1];
    u8 h, sel, bsel = 0, nb, k, inb = 0;
    L_mode = mode; L_opt = opt; L_n = n; L_cur = cur;
    L_vis = n > 10 ? 10 : n;
    k = wraplines(q);
    h = L_vis + 7 + k;
    L_r = dlg_top(h);
    L_y0 = L_r + 3 + k;
    nb = mode ? 2 : 1;
    one[0] = btn;
    dlg_open();
    box(L_r, h, t, WHITE);
    wrapput(L_r + 2, q, WHITE);
    sel = (mode == 1 && cur < n) ? cur : 0;
    L_top = 0;
    if (sel >= L_vis) L_top = sel - L_vis + 1;
    L_all(sel);
    buttons(L_r + h - 3, nb, mode ? okc : one, 255);
    hint_at(R_HINT, mode == 1 ? "RETURN Picks One." : (mode == 2 ? "RETURN Checks or Unchecks." : "RETURN picks it."));
    sound(S_DING);
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { sound(S_BACK); sel = 255; break; }
        if (inb) {
            if (k == K_UP) {
                inb = 0; sel = (mode == 1) ? L_cur : n - 1;
                if (sel < L_top) L_top = sel;
                if (sel >= L_top + L_vis) L_top = sel - L_vis + 1;
                buttons(L_r + h - 3, nb, mode ? okc : one, 255); L_all(sel); sound(S_MOVE);
                hint_at(R_HINT, mode == 1 ? "RETURN Picks One." : (mode == 2 ? "RETURN Checks or Unchecks." : "RETURN picks it."));
            }
            else if (k == K_LEFT && bsel) { --bsel; sound(S_MOVE); buttons(L_r + h - 3, nb, okc, bsel); }
            else if (k == K_RIGHT && bsel < nb - 1) { ++bsel; sound(S_MOVE); buttons(L_r + h - 3, nb, okc, bsel); }
            else if (k == K_RET) {
                sound(S_PRESS);
                if (mode == 0 || bsel == 1) sel = 255;
                else sel = (mode == 1) ? L_cur : 0;
                break;
            }
            continue;
        }
        if (k == K_UP && sel > 0) {
            L_item(sel, 0); --sel;
            if (sel < L_top) { L_top = sel; L_all(sel); } else L_item(sel, 1);
            sound(S_MOVE);
        } else if (k == K_DOWN) {
            sound(S_MOVE);
            if (sel < n - 1) {
                L_item(sel, 0); ++sel;
                if (sel >= L_top + L_vis) { L_top = sel - L_vis + 1; L_all(sel); } else L_item(sel, 1);
            } else {
                L_item(sel, 0); inb = 1; bsel = 0;
                buttons(L_r + h - 3, nb, mode ? okc : one, 0);
            }
        } else if (k == K_RET) {
            sound(S_PRESS);
            if (mode == 0) break;
            if (mode == 1) {
                /* picked: the ball moves, and the highlight goes to OK, one more RETURN keeps it */
                L_cur = sel; L_all(255);
                inb = 1; bsel = 0;
                buttons(L_r + h - 3, nb, okc, 0);
                hint_at(R_HINT, "RETURN keeps it. Up picks again.");
            }
            else { L_bits ^= (1u << sel); L_item(sel, 1); }
        }
    }
    dlg_close();
    return sel;
}

u8 pick(const char *t, const char *q, const char **opt, u8 n, u8 start)
{
    (void)start;
    return listdlg(0, t, q, opt, n, 0, "Cancel");
}

u8 choice(const char *t, const char *q, const char **opt, u8 n, u8 cur)
{
    return listdlg(1, t, q, opt, n, cur, 0);
}

u16 checks(const char *t, const char *q, const char **opt, u8 n, u16 on)
{
    L_bits = on;
    if (listdlg(2, t, q, opt, n, 0, 0) == 255) return 0xFFFF;
    return L_bits;
}

/* ---- wrapping: a box's lines are at most 30 characters; longer text goes on more lines ---- */
#pragma bss-name (push, "LOWBSS4")   /* scratch: written before read */
static char wl[32];
#pragma bss-name (pop)
static const char *wp;
/* the next line of wp into wl; 0 when there is none */
static u8 wrapnext(void)
{
    u8 n = 0, cut = 0;
    if (!wp || !*wp) return 0;
    while (wp[n] && n < 30) { if (wp[n] == ' ') cut = n; ++n; }
    if (wp[n] && cut) n = cut;            /* break at the last space that fits */
    memcpy(wl, wp, n); wl[n] = 0;
    wp += n;
    while (*wp == ' ') ++wp;
    return 1;
}

u8 wraplines(const char *t)
{
    u8 n = 0;
    wp = t;
    while (wrapnext()) ++n;
    return n;
}

u8 wrapput(u8 r, const char *t, u8 col)
{
    u8 n = 0;
    wp = t;
    while (wrapnext()) put(r + n++, 5, wl, col);
    return n;
}

/* ---- message boxes: Confirm (white), Error (light red), with buttons ---- */
u8 dialog(u8 fcol, const char *t, const char *l1, const char *l2, const char *l3, u8 nb, const char **lab, u8 start)
{
    u8 h, r, i, lim, res, n;
    lim = (nb == 3) ? 8 : 13;
    for (i = 0; i < nb; ++i)
        if (nb > 1 && strlen(lab[i]) > lim) {
            /* too long for a button: becomes a Choice list, the safe word as its button */
            res = listdlg(0, t, l1, lab, nb - 1, 0, lab[nb - 1]);
            return res == 255 ? nb - 1 : res;
        }
    /* the box grows with the text: white first, then light gray */
    n = wraplines(l1);
    if (l2) n += wraplines(l2);
    if (l3) n += wraplines(l3);
    h = 6 + n;
    r = dlg_top(h);
    dlg_open();
    box(r, h, t, fcol);
    i = r + 2;
    i += wrapput(i, l1, WHITE);
    if (l2) i += wrapput(i, l2, LTGRAY);
    if (l3) i += wrapput(i, l3, LTGRAY);
    sound(fcol == LTRED ? S_WARN : S_DING);
    res = dlg_buttons(r + h - 3, nb, lab, start);
    dlg_close();
    if (res == 255) res = nb - 1;    /* backing out = the safe button */
    return res;
}

/* ---- progress bar: 30 wide, checkerboard scrolls one step a frame ---- */
static const u8 checker[4] = { 0x66, 0xDC, 0x5E, 0xE8 };
static u8 P_r;
static u16 P_done, P_total;

void prog_bar(u8 r, u16 done, u16 total)
{
    u8 i, n, ch, d = dimmed;
    dimmed = 0;
    ch = checker[(u8)(3 - (frame & 3))];
    if (total == 0) {
        fill(r, 5, 30, ch, LTGREEN);
    } else {
        n = (u8)((unsigned long)done * 30 / total);
        for (i = 0; i < 30; ++i) {
            if (i < n) putch(r, 5 + i, SC_BLOCK, LTGREEN);
            else putch(r, 5 + i, ch, MDGRAY);
        }
    }
    dimmed = d;
}

static void P_anim(void) { prog_bar(P_r, P_done, P_total); }

void work_box(u8 r, const char *t, const char *l1, u8 canstop)
{
    static const char *cancel[1] = { "Cancel" };
    box(r, 9, t, YELLOW);
    putn(r + 2, 5, l1, WHITE, 30);
    if (canstop) buttons(r + 6, 1, cancel, 0);
    else put(r + 6, 5, "Please wait.", LTGRAY);
}

/* runs a pretend job: 'frames' long, total unknown for the first 'unknown_frames' */
u8 work_wait(u8 r, u16 total, u16 frames, u16 unknown_frames, u8 canstop, const char *unit)
{
    u16 t = 0, cnt;
    u8 k;
    char b[32];
    P_r = r + 3;
    anim = P_anim;
    for (;;) {
        waitframe(); tick();
        k = cbm_k_getin();
        if (canstop && (k == K_STOP || k == K_RET || k == K_BACK)) { sound(S_BACK); anim = 0; return 0; }
        ++t;
        if (t <= unknown_frames) { cnt = (u16)((unsigned long)total * t / (frames + unknown_frames)); P_total = 0; }
        else { cnt = (u16)((unsigned long)total * t / (frames + unknown_frames)); P_total = total; }
        if (cnt > total) cnt = total;
        P_done = cnt;
        strcpy(b, unit); strcat(b, " "); strcat(b, utoa_(cnt));
        if (P_total) { strcat(b, " of "); strcat(b, utoa_(total)); }
        dimmed = 0; putn(r + 4, 5, b, LTGRAY, 30); dimmed = 1;
        if (t >= frames + unknown_frames) break;
    }
    anim = 0;
    prog_bar(P_r, total, total);
    waitframes(15);
    return 1;
}

