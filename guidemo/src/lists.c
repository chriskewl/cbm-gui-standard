#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY2")
#pragma rodata-name ("OVRO2")
#include <stdlib.h>
#include <cbm.h>

extern char *timestr(u8 h, u8 m);
extern u8 hour24, minute;
void set_listedge(u8 e);
void reset_c64(void);
extern const char **cur_keys;

/* ---------------- Long List: 3 or 2 columns, with Scroll Bar / A-Z Index / None ----------------
   18 rows, a blank one, then the whole name of the lit song on the hint line */
#define LL_ROWS 18
u8 ll_favs;
static u8 fmap[64], LL_n;           /* the favorites view: which songs, how many rows */
#define SG(i) (ll_favs ? fmap[i] : (i))
#define ISFAV(s) ((favs[(s) >> 3] >> ((s) & 7)) & 1)
static char findb[12];
static const char *const edgename[4] = { "Scroll Bar", "A-Z Index", "No Edge", "In Border" };
#define LL_BORDER (listedge == 3)

/* border.s */
extern u8 bb_bar[26], bb_let[26];
void __fastcall__ bb_col(u8 n);
void __fastcall__ bb_put(u8 v);
void bb_start(void);
static u8 LL_page, LL_pages, LL_cols, LL_per;

/* made-up times for the demo: 2:00 to 4:59, and some songs without one */
static u16 songsecs(u8 i) { return i % 7 == 4 ? 0 : 120 + (u16)i * 47 % 180; }

#pragma bss-name (push, "LOWBSS2")   /* scratch: written before read */
static char stb[5];
#pragma bss-name (pop)
static const char *songtime(u8 i)
{
    u16 t = songsecs(i);
    u8 s = t % 60;
    stb[0] = 0;
    if (t) { strcpy(stb, utoa_(t / 60)); stb[1] = ':'; stb[2] = '0' + s / 10; stb[3] = '0' + s % 10; stb[4] = 0; }
    return stb;
}

/* the details line (row 21): the whole name in white, its one fact in light gray, right-aligned to end
   in column 38, where the status bar's line ends. The edge bar stops at the last song, clear of it */
static void detail(const char *name, const char *fact)
{
    u8 n = strlen(fact), c = 39 - n;
    putn(21, 1, name, WHITE, n ? c - 2 : 38);
    if (n) { fill(21, c - 1, n + 1, 0x20, BLACK); put(21, c, fact, LTGRAY); }
}

static void ll_item(u8 i, u8 hl)
{
    u8 j = i - LL_page * LL_per, r = 2 + j / LL_cols, c = j % LL_cols, w = 12, col = LTGRAY, g = SG(i);
    /* the names run up to the edge column: 18 and 19, or 12 each. With the bars in the border
       that column is theirs too: 19 each, or 12, 12 and 13 */
    if (LL_cols == 2) { w = LL_BORDER ? 19 : 18 + c; c = c ? (LL_BORDER ? 21 : 20) : 1; }
    else { if (LL_BORDER && c == 2) ++w; c = 1 + c * 13; }
    if (hl) { col = CYAN | REV; fill(r, c, w, 0x20, col); detail(songs[g], songtime(g)); }
    putcut(r, c, songs[g], col, w);
    /* a favorite's heart is in the blank column before the name; no hearts where every row is one */
    putch(r, c - 1, !ll_favs && ISFAV(g) ? SC_HEART : 0x20, RED);
}

#pragma code-name (push, "CODE")      /* this one is in main memory: the part is full */
/* both bars into the border's sprites: the scroll bar beside the list, down to the last song, the letters
   beside the whole screen, so 25 fit */
static void ll_border(void)
{
    static u8 g[8];
    u8 r, y, l, last = 0, n = 0, i, th, tp;
    u8 p0 = LL_page * LL_per, p1 = p0 + LL_per - 1;
    u8 total = (LL_n + LL_cols - 1) / LL_cols, top = LL_page * LL_ROWS;
    if (p1 >= LL_n) p1 = LL_n - 1;
    th = (LL_ROWS * LL_ROWS + total / 2) / total; if (th > LL_ROWS) th = LL_ROWS;
    tp = top + LL_ROWS >= total ? LL_ROWS - th : ((u16)(LL_ROWS - th) * top + (total - LL_ROWS) / 2) / (total - LL_ROWS);
    bb_col(0);
    for (r = 0; r < 25; ++r) {
        l = r - 2;
        i = l >= tp && l < tp + th;
        bb_bar[r] = i ? LTGRAY : MDGRAY;
        for (y = 0; y < 8; ++y) bb_put(l >= LL_ROWS ? 0 : (i ? 0xFF : (y & 1 ? 0xAA : 0x55)));
    }
    for (i = 0; i < LL_n; ++i) if (songs[SG(i)][0] != last) { last = songs[SG(i)][0]; ++n; }
    tp = n <= 20 ? 2 : (n >= 25 ? 0 : (25 - n) / 2);
    bb_col(1);
    last = i = 0;
    for (r = 0; r < 25; ++r) {
        memset(g, 0, 8);
        if (r >= tp) {
            while (i < LL_n && songs[SG(i)][0] == last) ++i;
            if (i < LL_n) {
                last = songs[SG(i)][0];
                hiread(g, (void *)(0xE800 + (u16)sc(last) * 8), 8);
                bb_let[r] = (last >= songs[SG(p0)][0] && last <= songs[SG(p1)][0]) ? LTBLUE : DKGRAY;
            }
        }
        for (y = 0; y < 8; ++y) bb_put(g[y]);
    }
}
#pragma code-name (pop)

static void ll_edge(void)
{
    u8 r, i, l, last = 0, n = 0, skip = 0;
    if (LL_BORDER) { ll_border(); return; }
    for (r = 2; r < 2 + LL_ROWS; ++r) putch(r, 39, 0x20, BLACK);
    if (listedge == 0) scrollbar(39, 2, LL_ROWS, (LL_n + LL_cols - 1) / LL_cols, LL_ROWS, LL_page * LL_ROWS);
    else if (listedge == 1) {
        /* every letter on this page is white, like SIDAmp; the list is sorted */
        u8 p0 = LL_page * LL_per, p1 = p0 + LL_per - 1, lo, hi;
        if (p1 >= LL_n) p1 = LL_n - 1;
        lo = songs[SG(p0)][0]; hi = songs[SG(p1)][0];
        /* more letters than rows: leave off the first ones once this page is past them */
        for (i = 0; i <= p1; ++i) { l = songs[SG(i)][0]; if (l != last) { last = l; ++n; } }
        if (n > LL_ROWS) skip = n - LL_ROWS;
        last = n = 0;
        for (i = 0; i < LL_n && n < LL_ROWS; ++i) {
            l = songs[SG(i)][0];
            if (l == last) continue;
            last = l;
            if (skip) { --skip; continue; }
            putch(2 + n, 39, sc(l), (l >= lo && l <= hi) ? WHITE : DKGRAY); ++n;
        }
    }
}

#pragma bss-name (push, "LOWBSS2")
static char pgb[12];
#pragma bss-name (pop)
static void ll_page(u8 sel)
{
    u8 i, e;
    clrrows(2, 21);
    i = LL_page * LL_per;
    e = i + LL_per; if (e > LL_n) e = LL_n;
    for (; i < e; ++i) ll_item(i, i == sel);
    ll_edge();
    strcpy(pgb, "Page "); strcat(pgb, utoa_(LL_page + 1)); strcat(pgb, "/"); strcat(pgb, utoa_(LL_pages));
    sect_set(findb[0] ? findb : 0, edgename[listedge], pgb);
    section();
}

/* ASCII compare, either case (cc65's strncasecmp works on PETSCII) */
static u8 ncase(const char *a, const char *b, u8 n)
{
    u8 x, y;
    while (n--) {
        x = *a++; y = *b++;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return 0;
    }
    return 1;
}

#pragma bss-name (push, "LOWBSS2")   /* scratch: written before read */
static char playb[40];
#pragma bss-name (pop)
static void ll_play(u8 i)
{
    strcpy(playb, "Playing: "); strcat(playb, songs[SG(i)]);
    msg(R_DONE, playb);
}

void o_longlist(void)
{
    static const char *lk[8] = { "Play", "Random", "Config", "Help", "Layout", 0, "About", "Quit" };
    static const char *rk[2] = { "Remove", "Keep" };
    u8 sel = 0, k, n, i, fl = 0, fc, typing, said = 0;
    char fb[12];
    findb[0] = 0; fb[0] = 0;
redraw:
    k = LL_BORDER && !BB_CAN;
    if (k) set_listedge(0);
    LL_cols = S.listcols ? 2 : 3;
    LL_per = LL_cols * LL_ROWS;
    LL_n = nsongs;
    if (ll_favs) for (LL_n = i = 0; i < nsongs; ++i) if (ISFAV(i) && LL_n < 64) fmap[LL_n++] = i;
    if (sel >= LL_n) sel = LL_n - 1;
    lk[5] = ll_favs ? "List" : "Favs";
    LL_pages = (LL_n + LL_per - 1) / LL_per;
    newscreen(ll_favs ? "Playlist: Favorites" : "Playlist: /CGSC");
    keybar(lk, nfavs ? 0 : 0x20);
    LL_page = sel / LL_per;
    ll_page(sel);
    if (LL_BORDER) {
        /* where they stand: 3 pixels from the names, 4 more for each step of Border Gap (None, Half,
           Full: half a column each), the same on both sides.
           The letters are on the left, or on the right behind the scroll bar */
        i = S.bgap * 4;
        POKE(0xD00C, 347 - 256 + i);
        POKE(0xD00E, S.bletright ? 359 - 256 + i : 21 - i);
        POKE(0xD010, S.bletright ? 0xC0 : 0x40);
        bb_start();
    } else bb_off();
    if (k) msg(R_WARN, "The Border Bars Need the Turbo");
    if (said) { said = 0; msg(R_DONE, playb); }
    for (;;) {
        k = getkey();
        n = sel; fc = 0;
        typing = (k >= 0x41 && k <= 0x5A) || (k >= 0xC1 && k <= 0xDA) || k == ' ' || (k >= '0' && k <= '9') || (k == K_DEL && fl);
        if (!typing && fl) { fl = 0; fb[0] = 0; findb[0] = 0; fc = 1; }
        if (k == K_BACK || k == K_STOP) { bb_off(); sound(S_BACK); return; }
        if (k == K_F5) { config(); goto redraw; }
        if (k == K_F7) { bb_off(); help(); goto redraw; }
        if (k == K_F6) { bb_off(); about(); goto redraw; }
        if (k == K_F8) { quit(); continue; }
        if (k == K_F2) { S.listcols ^= 1; sound(S_PRESS); goto redraw; }
        if (k == K_F4) {                 /* the favorites, or the whole list again: the same song stays lit */
            if (!nfavs) { msg(R_WARN, "No Favorites Yet"); continue; }
            sound(S_PRESS);
            if (ll_favs) sel = fmap[sel];
            else { for (n = i = 0; i < sel; ++i) if (ISFAV(i)) ++n; sel = n; }
            ll_favs ^= 1;
            goto redraw;
        }
        if (k == K_RET || k == K_F1) { sound(S_PRESS); ll_play(sel); }
        else if (k == K_F3) { n = rand() % LL_n; sound(S_PRESS); ll_play(n); }
        else if (k == K_DOWN) { if (sel + LL_cols < LL_n) n = sel + LL_cols; }
        else if (k == K_UP) { if (sel >= LL_cols) n = sel - LL_cols; }
        else if (k == K_RIGHT) { if (sel + 1 < LL_n) n = sel + 1; }
        else if (k == K_LEFT) { if (sel) n = sel - 1; }
        else if (k == '+') { n = sel + LL_per < LL_n ? sel + LL_per : LL_n - 1; }
        else if (k == '-') { n = sel >= LL_per ? sel - LL_per : 0; }
        else if (k == '*') {
            i = SG(sel);
            if (ISFAV(i)) {
                if (S.askfav && dialog(WHITE, "Remove Favorite", songs[i], " ", "Are you sure you wish to remove this from Favorites?", 2, rk, 1)) continue;
                strcpy(playb, "Removed: "); --nfavs;
            } else { strcpy(playb, "Favorited: "); ++nfavs; }
            favs[i >> 3] ^= 1 << (i & 7);
            strcat(playb, songs[i]);
            if (ll_favs) {               /* it leaves this view; the last one takes the view with it */
                if (!nfavs) { ll_favs = 0; sel = i; }
                said = 1; goto redraw;
            }
            ll_item(sel, 1); keybar(lk, nfavs ? 0 : 0x20);
            msg(R_DONE, playb);
        } else if (typing) {
            /* typing searches: jump to the first match, the text on the status bar */
            if (k == K_DEL) --fl;
            else if (fl < 10) fb[fl++] = (k >= 0xC1) ? k - 0x80 + 32 : (k >= 0x41 && k <= 0x5A ? k + 32 : k);
            fb[fl] = 0; fc = 1;
            if (fl) {
                strcpy(findb, "Find: "); strcat(findb, fb);
                for (i = 0; i < LL_n; ++i) if (ncase(songs[SG(i)], fb, fl)) break;
                if (i == LL_n) { sect_set(findb, edgename[listedge], pgb); msg(R_WARN, "Nothing Found"); continue; }
                n = i;
            } else findb[0] = 0;
        }
        if (n != sel) {
            sound(S_MOVE);
            i = sel; sel = n;
            if (sel / LL_per != LL_page) { LL_page = sel / LL_per; ll_page(sel); continue; }
            ll_item(i, 0); ll_item(sel, 1);
        }
        if (fc) { sect_set(findb[0] ? findb : 0, edgename[listedge], pgb); section(); }
    }
}

/* ---------------- BBS list: add, reorder, delete ---------------- */
/* the boards live in the boot loader's memory, after the dialog boxes' save buffers (nbbs starts at 0, so it fills itself) */
#define BBSBYTES (12 * 31)
#define bbs ((char (*)[31])(workmem + AT_BBS))
static u8 nbbs;
static const char *const bbs0[8] = { "Cottonwood BBS", "Particles BBS", "Level 29", "The Hidden", "Dreamworld", "Antidote BBS", "Boar's Head", "Commodore Cafe" };

static u8 bl_x, bl_numw, bl_w;
static void bl_layout(void)
{
    u8 i, m = 0, l;
    for (i = 0; i < nbbs; ++i) { l = strlen(bbs[i]); if (l > m) m = l; }
    bl_numw = nbbs >= 10 ? 3 : 2;
    bl_w = bl_numw + 1 + m;
    bl_x = (40 - bl_w) / 2;
}

static void numstr(char *b, u8 i, u8 w)
{
    b[0] = 0;
    if (w == 3 && i + 1 < 10) strcat(b, " ");
    strcat(b, utoa_(i + 1)); strcat(b, ".");
}

static void bl_item(u8 i, u8 hl)
{
    char b[5];
    u8 r = 5 + i, nc = bl_x + bl_numw + 1;
    numstr(b, i, bl_numw);
    put(r, bl_x, b, hl ? WHITE : MDGRAY);
    if (hl) { fill(r, nc - 1, bl_w - bl_numw + 1, 0x20, CYAN | REV); put(r, nc, bbs[i], CYAN | REV); }
    else { fill(r, nc - 1, bl_w - bl_numw + 1, 0x20, BLACK); put(r, nc, bbs[i], LTGRAY); }
}

#pragma bss-name (push, "LOWBSS2")   /* scratch: written before read */
static char blb[12];
#pragma bss-name (pop)
static void bl_page(u8 sel)
{
    u8 i;
    clrrows(2, 21);
    bl_layout();
    put(3, (40 - 13) / 2, "Dialing Order", WHITE);
    for (i = 0; i < nbbs; ++i) bl_item(i, i == sel);
    if (!nbbs) put(5, 12, "No boards yet.", DKGRAY);
    hint("RETURN dials. F2 moves boards.");
    strcpy(blb, utoa_(nbbs)); strcat(blb, nbbs == 1 ? " Board" : " Boards");
    sect_set(0, blb, 0); section();
}

/* the Reorder dialog box (the order it started with waits under the KERNAL, at $E400) */
#define SAVED ((u8 *)0xE400)
static u8 RO_r, RO_top, RO_vis;
static void ro_item(u8 i, u8 mode)    /* 0 plain, 1 selected, 2 carried */
{
    char b[5];
    u8 y = RO_r + 4 + i - RO_top, nw = nbbs >= 10 ? 3 : 2, nc = 5 + nw + 1;
    numstr(b, i, nw);
    fill(y, 4, 31, 0x20, WHITE);
    put(y, 5, b, mode ? WHITE : MDGRAY);
    if (mode == 1) { fill(y, nc - 1, 33 - nc, 0x20, CYAN | REV); put(y, nc, bbs[i], CYAN | REV); }
    else if (mode == 2) {
        putch(y, nc - 1, SC_UP, YELLOW);
        fill(y, nc, 32 - nc, 0x20, WHITE | REV); put(y, nc, bbs[i], WHITE | REV);
        putch(y, 32, SC_DOWN, YELLOW);
    } else put(y, nc, bbs[i], LTGRAY);
}

static void ro_all(u8 sel, u8 carry)
{
    u8 i;
    for (i = RO_top; i < RO_top + RO_vis; ++i) ro_item(i, i == sel ? (carry ? 2 : 1) : 0);
    if (nbbs > RO_vis) scrollbar(35, RO_r + 4, RO_vis, nbbs, RO_vis, RO_top);
}

static void reorder(u8 sel)
{
    static const char *lab[2] = { "OK", "Cancel" };
    u8 h, carry = 0, inb = 0, bsel = 0, k, i;
    char t[31];
    const char *alert = "Moving";
    u8 ra = R_ALERT;
    hiread(SAVED, bbs, BBSBYTES);
    RO_vis = nbbs > 8 ? 8 : nbbs; RO_top = sel >= RO_vis ? sel - RO_vis + 1 : 0;
    h = RO_vis + 8;
    RO_r = 2 + (19 - h) / 2;
    dlg_open();
    box(RO_r, h, "Reorder", WHITE);
    put(RO_r + 2, 5, "Pick a board, then move it.", WHITE);
    ro_all(sel, 0);
    buttons(RO_r + h - 3, 2, lab, 255);
    hint_at(21, "RETURN picks it up.");
    sound(S_DING);
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { hiread(bbs, SAVED, BBSBYTES); sound(S_BACK); break; }
        if (inb) {
            if (k == K_UP) { inb = 0; sel = nbbs - 1; buttons(RO_r + h - 3, 2, lab, 255); ro_all(sel, 0); hint_at(21, "RETURN picks it up."); }
            else if (k == K_LEFT) { bsel = 0; buttons(RO_r + h - 3, 2, lab, 0); hint_at(21, "RETURN keeps the new order."); }
            else if (k == K_RIGHT) { bsel = 1; buttons(RO_r + h - 3, 2, lab, 1); hint_at(21, "RETURN throws the changes away."); }
            else if (k == K_RET) {
                sound(S_PRESS);
                if (bsel) hiread(bbs, SAVED, BBSBYTES);
                dlg_close();
                if (!bsel) msg(R_DONE, "New Order Kept");
                return;
            }
            sound(S_MOVE);
            continue;
        }
        if (k == K_RET) {
            sound(S_PRESS);
            carry ^= 1;
            ro_all(sel, carry);
            hint_at(21, carry ? "Up and down move it. RETURN drops it." : "RETURN picks it up.");
            dimmed = 0;
            if (carry) bar(22, 1, &alert, &ra); else restore_dimmed(22, 22);
            dimmed = 1;
            continue;
        }
        if (k == K_DOWN && sel + 1 >= nbbs && !carry) {
            inb = 1; bsel = 0; ro_all(255, 0);
            buttons(RO_r + h - 3, 2, lab, 0); hint_at(21, "RETURN keeps the new order."); sound(S_MOVE);
            continue;
        }
        i = sel;
        if (k == K_DOWN && sel + 1 < nbbs) ++sel;
        else if (k == K_UP && sel) --sel;
        else continue;
        if (carry) { strcpy(t, bbs[i]); strcpy(bbs[i], bbs[sel]); strcpy(bbs[sel], t); }
        if (sel < RO_top) RO_top = sel;
        if (sel >= RO_top + RO_vis) RO_top = sel - RO_vis + 1;
        ro_all(sel, carry);
        sound(S_MOVE);
    }
    dlg_close();
}

void o_bbslist(void)
{
    static const char *const bk[8] = { "Dial", "Add", "Config", "Help", "Move", "Delete", "About", "Quit" };
    static const char *dl[2] = { "Delete", "Keep" };
    char b[40], host[81];
    u8 sel = 0, k, n, r;
    if (!nbbs) { for (n = 0; n < 8; ++n) strcpy(bbs[n], bbs0[n]); nbbs = 8; }
redraw:
    newscreen("BBS List");
    keybar((const char **)bk, nbbs ? 0 : 0x31);
    bl_page(sel);
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) { sound(S_BACK); return; }
        if (k == K_F5) { config(); goto redraw; }
        if (k == K_F7) { help(); goto redraw; }
        if (k == K_F6) { about(); goto redraw; }
        if (k == K_F8) { quit(); continue; }
        if (k == K_F3) {
            if (nbbs >= 12) { msg(R_WARN, "The List Is Full (12)"); continue; }
            if (addbbs(bbs[nbbs], host)) { sel = nbbs++; bl_page(sel); strcpy(b, "Added: "); strcat(b, bbs[sel]); msg(R_DONE, b); }
            continue;
        }
        if (!nbbs) continue;
        if (k == K_UP && sel) { bl_item(sel, 0); --sel; bl_item(sel, 1); sound(S_MOVE); }
        else if (k == K_DOWN && sel + 1 < nbbs) { bl_item(sel, 0); ++sel; bl_item(sel, 1); sound(S_MOVE); }
        else if (k == K_RET || k == K_F1) {
            sound(S_PRESS);
            r = 2 + (19 - 9) / 2;
            dlg_open();
            strcpy(b, "Calling: "); strcat(b, bbs[sel]);
            work_box(r, "Dialing", b, 1);
            n = work_wait(r, 5, 80, 90, 1, "Rings");
            dlg_close();
            msg(R_WARN, n ? "Line Busy - Try Again Later" : "Dialing Canceled");
        } else if (k == K_F2) {
            sound(S_PRESS);
            reorder(sel);
            bl_page(sel);
        } else if (k == K_F4) {
            strcpy(b, "Delete "); strcat(b, bbs[sel]); strcat(b, "?");
            if (dialog(WHITE, "Delete Board", b, "It can't be brought back.", 0, 2, dl, 1) == 0) {
                for (n = sel; n + 1 < nbbs; ++n) strcpy(bbs[n], bbs[n + 1]);
                --nbbs;
                if (sel >= nbbs && sel) --sel;
                bl_page(sel);
                if (!nbbs) keybar((const char **)bk, 0x31);
                msg(R_DONE, "Deleted: Board");
            }
        }
    }
}
