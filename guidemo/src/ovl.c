/* overlays: six parts share one slot and load from disk when needed */
#include "gui.h"
#include <cbm.h>

u8 cur_ov;
const char *const ovname[7] = { 0, "GDCFG.OBJ", "GDLIST.OBJ", "GDPICK.OBJ", "GDMISC.OBJ", "GDSAVE.OBJ", "GDABOUT.OBJ" };
#define sa ((char *)workmem + AT_OVS)
#define sb (sa + 40)

void o_config(void); void o_longlist(void); void o_bbslist(void); u8 o_addbbs(char *n, char *h);
u8 o_folderpick(char *p, const char *t); void o_crash(void); void o_missing(void); void o_messages(void);
u8 o_colorpick(const char *t, const char *q, u8 cur); u8 o_settime(void);
u8 o_input_box(const char *t, const char *q, char *buf, u8 max, const char *ok); void o_testjoy(void);

/* with an REU the pre-loader puts every part there, so a part comes back in a blink */
u8 cached[7];
#define OVSTART 0xB000
/* each part's real length: a fetch must not write over the work bytes of the part that called it */
extern char _OVRO3_RUN__[], _OVRO3_SIZE__[], _OVRO4_RUN__[], _OVRO4_SIZE__[], _OVBS5_RUN__[], _OVBS5_SIZE__[];
extern const u16 ovend[7];              /* where each whole part ends in memory (ovtab.s) */
extern u8 rreg[7];
u8 __fastcall__ reu_go(u8 cmd);         /* load.s */
void reu_part(u8 n, u8 cmd)
{
    *(u16 *)rreg = OVSTART; rreg[2] = 0; rreg[3] = (n - 1) << 5; rreg[4] = 1;     /* 8K each in bank 1, so a 128K REU will do */
    *(u16 *)(rreg + 5) = ovend[n] - 2 - OVSTART;
    reu_go(cmd);                                                /* $90 stash, $91 fetch */
}

/* ---- loading a part, the way SIDAmp loads its .OBJ files ----
   0: KERNAL LOAD from the program's drive
   1: through the Ultimate's command interface, from the DOS folder the pre-loader found */
u8 load_mode, lerr;
#ifdef CART
extern u8 *csrc, *cdst;
extern u16 clen;
extern u8 cbank;
#pragma zpsym ("csrc")
#pragma zpsym ("cdst")
#pragma zpsym ("clen")
#pragma zpsym ("cbank")
void cart_copy(void);
#endif
u8 kload(void);
extern u8 kname[20], klen, kdev;
extern u8 ucmd[96], ulen, ust[2];
extern u8 *uptr;
#pragma zpsym ("uptr")
extern u16 ucount;
void uci_do(void);
u8 hdr[2];

#ifndef CART
extern u16 kend;
static u8 kpart(u8 n, u8 dev)
{
    strcpy((char *)kname, ovname[n]); klen = strlen(ovname[n]); kdev = dev;
    lerr = kload();
    return !lerr;
}

#endif
u8 ok00(void) { return ust[0] == '0' && ust[1] == '0'; }

void dos(u8 cmd) { ucmd[0] = 1; ucmd[1] = cmd; ulen = 2; }
void dosname(const char *s, u8 prg)
{
    u8 c;
    while ((c = *s++)) { if (c >= 'A' && c <= 'Z') c += 32; ucmd[ulen++] = c; }   /* the real file name: lower case */
    if (prg) { ucmd[ulen++] = '.'; ucmd[ulen++] = 'p'; ucmd[ulen++] = 'r'; ucmd[ulen++] = 'g'; }
}

#ifndef CART
static u8 upart(u8 n)
{
    u8 prg;
    for (prg = 1; ; --prg) {
        dos(0x02); ucmd[ulen++] = 0x01; dosname(ovname[n], prg);     /* OPEN_FILE, read */
        uptr = hdr; uci_do();
        if (ok00()) break;
        if (!prg) { lerr = 4; return 0; }
    }
    dos(0x04); ucmd[2] = 2; ucmd[3] = 0; ulen = 4;                   /* READ_DATA: the load address */
    uptr = hdr; uci_do();
    if (ucount != 2) { dos(0x03); uci_do(); lerr = 4; return 0; }
    uptr = (u8 *)(hdr[0] | (hdr[1] << 8));
    do { dos(0x04); ucmd[2] = 0; ucmd[3] = 8; ulen = 4; uci_do(); } while (ucount);   /* 2K at a time */
    kend = (u16)uptr;
    dos(0x03); uci_do();                                              /* CLOSE_FILE */
    return 1;
}

static u8 part_load(u8 n)
{
    u8 t;
    for (t = 3; t; --t)                 /* a file can come up short without an error (boot.c): then again */
        if ((load_mode ? upart(n) : kpart(n, device)) && kend == ovend[n]) return 1;
    return 0;
}
#else
static u8 part_load(u8 n)               /* the cartridge: part n in bank 8 + n */
{
    csrc = (u8 *)0x8000; cdst = (u8 *)OVSTART; cbank = 8 + n;
    clen = ovend[n] - 2 - OVSTART;
    cart_copy();
    return 1;
}
#endif

static u8 load(u8 n)
{
    u8 d = dimmed;
    if (n == cur_ov || !n) return 1;
    if (cached[n]) { reu_part(n, 0x91); cur_ov = n; return 1; }
    if (!part_load(n)) {
        cur_ov = 0;
        dimmed = 0; msg(R_WARN, "Can't Load Part of GUI Demo"); dimmed = d;
        return 0;
    }
    cur_ov = n;
    return 1;
}

/* A part's status bar texts live in its slot: when another part loads over it they turn into
   code bytes and the bar would draw garbage. So going into another part puts the caller's texts
   aside and starts with none, and coming back puts them back. */
static const char *sect_keep[3];
static u8 sect_depth;
static u8 go(u8 n) { bb_off(); if (!sect_depth++) memcpy(sect_keep, sect_t, 6); sect_set(0, 0, 0); return load(n); }
/* (the main menu is always there, so going back to it loads nothing) */
static void back(u8 o) { if (sect_depth > 1) load(o); if (!--sect_depth) memcpy(sect_t, sect_keep, 6); }
void config(void) { u8 o = cur_ov; if (go(1)) o_config(); back(o); }
void longlist(void) { u8 o = cur_ov; if (go(2)) o_longlist(); back(o); }
void bbslist(void) { u8 o = cur_ov; if (go(2)) o_bbslist(); back(o); }
u8 addbbs(char *n, char *h) { u8 o = cur_ov, r = 0; if (go(3)) r = o_addbbs(n, h); back(o); return r; }
u8 folderpick(char *p, const char *t)
{
    u8 o = cur_ov, r = 0;
    strcpy(sa, t);
    if (go(3)) r = o_folderpick(p, sa);
    back(o);
    return r;
}
/* part 5: at the start, saving, the backup (save.c). Its message is in sa */
u8 o_saving(u8 what);
u8 sv_mode;
u8 saving(u8 what) { u8 o = cur_ov, r = 0; if (go(5)) r = o_saving(what); back(o); return r; }
u8 np_i;
void o_nowplaying(void);
void nowplaying(void) { u8 o = cur_ov; if (go(3)) o_nowplaying(); back(o); }
/* part 6: 0 About, 1 Test Connection, 2 Default Keys */
void o_extra(u8 n);
u8 qr_up;
void extra(u8 n)
{
    u8 o = cur_ov, r;
    if (go(6)) o_extra(n);
    back(o);
    if (qr_up) {            /* About's page stays whole while the caller's part loads; then its QR code and the glyphs for it go */
        for (r = 3; r < 18; ++r) memset(SCR + rowoff[r] + 1, 0x20, 15);
        memcpy((u8 *)0xE800, ckfont, 2048);
        qr_up = 0;
    }
}
void crash(void) { u8 o = cur_ov; if (go(4)) o_crash(); back(o); }
void missing(void) { u8 o = cur_ov; if (go(4)) o_missing(); back(o); }
void messages(void) { u8 o = cur_ov; if (go(4)) o_messages(); back(o); }
void testjoy(void) { u8 o = cur_ov; if (go(4)) o_testjoy(); back(o); }
u8 settime(void) { u8 o = cur_ov, r = 0; if (go(4)) r = o_settime(); back(o); return r; }
u8 colorpick(const char *t, const char *q, u8 cur)
{
    u8 o = cur_ov, r = 255;
    strcpy(sa, t); strcpy(sb, q);
    if (go(4)) r = o_colorpick(sa, sb, cur);
    back(o);
    return r;
}
u8 input_box(const char *t, const char *q, char *buf, u8 max, const char *ok)
{
    u8 o = cur_ov, r = 255;
    static char sc_[12];
    strcpy(sa, t); strcpy(sb, q); strcpy(sc_, ok);
    if (go(4)) r = o_input_box(sa, sb, buf, max, sc_);
    back(o);
    return r;
}

