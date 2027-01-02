#include "version.h"
/* The pre-loader: GUIDEMO itself, the only file the user starts. It looks at the machine first and loads
   nothing until it knows the program can run: halt, or load what this machine can use. One line per step,
   as it happens: [  OK  ] green, [ WARN ] yellow, [FAILED] red, a spinner while it works.
   It runs at $A800 and up (above the main program's file, and over the parts' slot), so the main program can load into place under it. The screen is the
   C64's own at $0400 with the ROM's uppercase set. The parts pass through $2000 on their way to the REU.
   Order: check, halt if a must-have is missing, load, turbo on, start. */
#include "charmap.h"
#include <string.h>
#include <cbm.h>
typedef unsigned char u8;
typedef unsigned int u16;
#define PEEK(a) (*(volatile u8*)(a))
#define POKE(a,v) (*(volatile u8*)(a)=(v))
#include "handoff.h"
#ifndef TESTHALT
#define TESTHALT 0
#endif
#include "needs.h"

#define SCR ((u8 *)0x0400)
#define COLR ((u8 *)0xD800)
#define PARTBUF 0x2000
#define WSCRATCH ((char *)0x5000)   /* the folder walk: 32 names x 32 a level */
#define WHITE 1
#define RED 2
#define CYAN 3
#define YELLOW 7
#define DKGRAY 11
#define LTGREEN 13
#define LTBLUE 14
#define LTGRAY 15

u16 __fastcall__ mhz_count(void);
u8 __fastcall__ sid_detect(u16 a);
u8 fast_now(void);
u8 kload(void);
u8 kprobe(void);
void clock_start(void);
u8 clock_tenths(void);
void nmi_off(void);
void go_main(void);
void reset_c64(void);
void spin_on(void);
void spin_off(void);
extern u8 *spin_at;
extern u8 kname[20], klen, kdev;
extern u16 kaddr, kend;
extern u8 ucmd[96], ulen, ust[2];
extern u8 *uptr;
#pragma zpsym ("uptr")
extern u16 ucount;
void uci_do(void);
void uci_send(void);
void uci_pkt(void);
u8 uci_ack(void);
void uci_next(void);

static u8 uci, reu, ntsc, device, dosload, mhz = 1, warned;
static u16 reu_kb;
static u8 brow;
static char bb[44];

/* ---- the screen ---- */
static void bput(u8 r, u8 c, const char *s, u8 col)
{
    u8 ch;
    u16 o = (u16)r * 40 + c;
    while ((ch = *s++) && c < 40) {
        if (ch >= 'a' && ch <= 'z') ch -= 96;
        else if (ch >= 'A' && ch <= 'Z') ch -= 64;
        else if (ch == '[') ch = 27;
        else if (ch == ']') ch = 29;
        else if (ch == '@') ch = 0;
        else if (ch >= 64 || ch < 32) ch = 32;
        SCR[o] = ch; COLR[o] = col; ++o; ++c;
    }
}

static void addn(u16 v)             /* a number at the end of bb */
{
    char t[6];
    u8 i = 5;
    t[5] = 0;
    do { t[--i] = '0' + v % 10; v /= 10; } while (v);
    strcat(bb, t + i);
}

static void frames(u8 n)
{
    while (n--) { while (PEEK(0xD012) != 0xFA) ; while (PEEK(0xD012) == 0xFA) ; }
}

#define B_OK 0
#define B_WARN 1
#define B_FAIL 2
static const char *const btag[3] = { "  OK  ", " WARN ", "FAILED" };
static const u8 bcol[3] = { LTGREEN, YELLOW, RED };

static void wipe(void) { memset(SCR + (u16)brow * 40, 0x20, 40); }

static void bline(u8 k, const char *t)
{
    wipe();
    bput(brow, 0, "[", WHITE); bput(brow, 1, btag[k], bcol[k]); bput(brow, 7, "]", WHITE);
    bput(brow, 9, t, WHITE);
    ++brow;
    if (k == B_WARN) warned = 1;
    frames(4);
}

static void bnote(const char *t, u8 col) { bput(brow++, 9, t, col); }

/* the same line while it's still being worked on */
static void busy(const char *t)
{
    wipe();
    bput(brow, 0, "[", WHITE); bput(brow, 7, "]", WHITE); bput(brow, 9, t, WHITE);
    spin_at = SCR + (u16)brow * 40 + 4;
    COLR[(u16)brow * 40 + 4] = LTGRAY;
    spin_on();
}

static void halt(void)
{
    ++brow;
    bput(brow, 0, "PRESS ANY KEY TO RESET", WHITE);
    while (cbm_k_getin()) ;
    while (!cbm_k_getin()) ;
    reset_c64();
}

/* a little dialog box: a white title bar with DEMO in it, a line of text, three buttons (quarter blocks) */
static const u8 icon[5][8] = {
    { 0x70, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x6E },
    { 0x5D, 0xA0, 0x84, 0x85, 0x8D, 0x8F, 0xA0, 0x5D },
    { 0x5D, 0x20, 0x43, 0x43, 0x43, 0x43, 0x20, 0x5D },
    { 0x5D, 0x6C, 0x7B, 0x6C, 0x7B, 0x6C, 0x7B, 0x5D },
    { 0x6D, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7D } };
static const u8 iconcol[5] = { YELLOW, WHITE, LTGRAY, CYAN, YELLOW };

static void logo(void)              /* a little dialog box drawn in PETSCII, the title to its right */
{
    u8 r, c;
    for (r = 0; r < 5; ++r)
        for (c = 0; c < 8; ++c) {
            SCR[r * 40 + c] = icon[r][c];
            COLR[r * 40 + c] = (c == 0 || c == 7) ? YELLOW : iconcol[r];
        }
    bput(0, 9, "GUI", WHITE); bput(0, 13, "DEMO", YELLOW); bput(0, 18, "V" VERSION, LTGRAY);
    bput(1, 9, "CBM TEXT GUI STANDARD", LTBLUE);
    bput(2, 9, "BY CHRIS KEWL", LTGRAY);
#ifdef PUBLIC                               /* a public release leaves the number off the build line */
    bput(4, 9, BUILDDATE, DKGRAY);
#else
    strcpy(bb, "BUILD "); addn(BUILD); strcat(bb, " " BUILDDATE);
    bput(4, 9, bb, DKGRAY);
#endif
}

/* ---- the checks ---- */
extern u8 rreg[7];
u8 __fastcall__ reu_go(u8 cmd);         /* load.s: moves it, compares, and moves it again if it didn't arrive */
static void reu_xfer(u16 c64, u8 bank, u8 page, u16 len, u8 cmd)
{
    *(u16 *)rreg = c64; rreg[2] = 0; rreg[3] = page; rreg[4] = bank; *(u16 *)(rreg + 5) = len;
    reu_go(cmd);
}

static u8 rb;

static u16 reu_size(void)
{
    u8 i = 0;
    /* write each bank's number into it; small REUs wrap, so bank 0 ends up holding 256 - banks */
    do { rb = i; reu_xfer((u16)&rb, i, 0, 1, 0x90); ++i; } while (i);
    rb = 0xEE;
    reu_xfer((u16)&rb, 0, 0, 1, 0x91);
    return rb ? (u16)(256 - rb) * 64 : 16384;
}

static void check_reu(void)
{
    u8 n = 4;
    u16 k;
    /* its address registers hold what is written. WORKAROUND W1 (#1329), three looks: an Ultimate II+ turns its REU off for a tenth of a
       millisecond, once, up to seconds after it starts a program. That's why reu_go checks every transfer too. */
    for (;;) {
        POKE(0xDF02, 0x55); POKE(0xDF03, 0xAA);
        if (PEEK(0xDF02) == 0x55 && PEEK(0xDF03) == 0xAA) {
            POKE(0xDF02, 0xAA); POKE(0xDF03, 0x55);
            if (PEEK(0xDF02) == 0xAA && PEEK(0xDF03) == 0x55) break;
        }
        if (!--n) return;
        frames(1);
    }
    n = 4;
    reu = 1;
    k = reu_size();
    do { reu_kb = k; k = reu_size(); } while (k != reu_kb && --n);      /* until two in a row agree */
}

/* ---- every SID, the way SIDAmp finds its second one ----
   A SID's oscillator 3 reads 0 (WORKAROUND W9, an ARMSID: $FF) for as long as its test bit is on, and moves when it runs. An empty address
   does neither. A copy of a SID found before moves that one too, so those are held still and watched. */
static u16 sids[8];
static u8 chip[8], nsid;
static void addhex(u16 v)
{
    u8 i, d, n = strlen(bb);
    bb[n++] = '$';
    for (i = 0; i < 4; ++i) { d = v >> 12; v <<= 4; bb[n++] = d < 10 ? '0' + d : 'A' - 10 + d; }
    bb[n] = 0;
}
static u8 quiet(u16 a) { u8 i, v; a += 27; v = PEEK(a); if (v && v != 0xFF) return 0; for (i = 0; i < 24; ++i) if (PEEK(a) != v) return 0; return 1; }
/* its saw counts up from 0, one step every 256 cycles: never back, never a big jump (an ARMSID can skip a few). Noise can't do that */
static u8 climbs(u16 a)
{
    u8 v, last = 0;
    u16 i;
    a += 27;
    for (i = 0; i < 20000; ++i) {
        v = PEEK(a);
        if (v == 0xFF && !last) continue;       /* an ARMSID before its first step */
        if (v < last || v > last + 11) return 0;
        last = v;
        if (v >= 64) return 1;
    }
    return 0;
}
static u8 is_sid(u16 b)
{
    u8 j, ok;
    for (j = 0; j < nsid; ++j) POKE(sids[j] + 18, 0x28);
    POKE(b + 24, 0x80); POKE(b + 4, 0); POKE(b + 11, 0);        /* silent */
    POKE(b + 14, 0); POKE(b + 15, 1); POKE(b + 18, 0x28);
    ok = quiet(b);
    if (ok) {
        POKE(b + 18, 0x20);
        ok = climbs(b);
        for (j = 0; j < nsid; ++j) if (!quiet(sids[j])) ok = 0;
        POKE(b + 18, 0x28);
        if (!quiet(b)) ok = 0;
    }
    POKE(b + 18, 0); POKE(b + 14, 0); POKE(b + 15, 0); POKE(b + 24, 0);
    for (j = 0; j < nsid; ++j) POKE(sids[j] + 18, 0);
    return ok;
}
static void find_sids(void)
{
    u16 a = 0xD420;
    sids[0] = 0xD400; nsid = 1;
    do {
        if (is_sid(a)) { sids[nsid] = a; ++nsid; }
        a += 32;
        if (a == 0xD800) {
#ifdef CART
            break;                      /* the cartridge's own registers are at $DE00 */
#else
            a = 0xDE00;
#endif
        }
        if (a == 0xDF00 && (reu || uci)) break;                 /* theirs are at $DF00 */
    } while (a != 0xE000 && nsid < 8);
}

static const u8 speeds[] = { 1, 2, 3, 4, 6, 8, 10, 12, 14, 16, 20, 24, 32, 40, 48, 64 };
static void measure(void)
{
    u8 i;
    u16 m = 398660ul / mhz_count();     /* tenths of a MHz */
    mhz = 1;
    for (i = 0; i < sizeof(speeds); ++i)
        if (m + 5 >= (u16)speeds[i] * 17 / 2) mhz = speeds[i];
}

/* Turbo on, and how fast that is. WORKAROUND W8: an Ultimate keeps the turbo off for the first 2.6 seconds of a program
   it starts, whatever $D031 says: wait for it, 3.5 seconds from the start at most. */
static void turbo_on(void)
{
    if (PEEK(0xD031) != 0xFF) {         /* it has turbo registers */
        busy("CHECKING CPU SPEED");
        POKE(0xD031, 0x8F);
        while (!fast_now() && clock_tenths() < 35) ;
        spin_off();
    }
    measure();
}

static void check(void)
{
    u16 c;
    u8 i, j, k;
    /* PAL or NTSC: does the raster reach line $137? */
    ntsc = 1;
    for (c = 0; c < 20000; ++c) if ((PEEK(0xD011) & 0x80) && PEEK(0xD012) >= 0x08) { ntsc = 0; break; }
    uci = PEEK(0xDF1D) == 0xC9;
    strcpy(bb, (PEEK(0xD030) & 0xFC) == 0xFC && PEEK(0xD030) != 0xFF ? "COMMODORE 128" : "COMMODORE 64");
    if (uci) {                          /* the Ultimate's own name */
        ucmd[0] = 4; ucmd[1] = 40; ucmd[2] = 0; ulen = 3;
        uptr = (u8 *)WSCRATCH; uci_do();
        i = ucount > 24 ? 24 : ucount; WSCRATCH[i] = 0;
        strcpy(bb, i ? WSCRATCH : "ULTIMATE");
    }
    strcat(bb, ntsc ? ", NTSC" : ", PAL");
    bline(B_OK, bb);
    if (!TESTHALT || TESTHALT == 2) check_reu();
    if (reu) {
        strcpy(bb, "REU: ");
        if (reu_kb >= 1024) { addn(reu_kb >> 10); strcat(bb, " MB"); } else { addn(reu_kb); strcat(bb, " KB"); }
        bline(B_OK, bb);
    }
    /* 2 = 8580, 3 = 6581; the test counts cycles, so it needs 1 MHz */
    find_sids();
    k = fast_now();
    for (i = 0; i < nsid; ++i) {
        chip[i] = 255;
        if (!k) { j = sid_detect(sids[i]); if (j == 3) chip[i] = 0; else if (j == 2) chip[i] = 1; }
    }
    for (i = 0; i < (nsid > 2 ? 1 : nsid); ++i) {
        strcpy(bb, "SID "); addn(i + 1); strcat(bb, " AT "); addhex(sids[i]);
        if (chip[i] < 2) strcat(bb, chip[i] ? ", 8580" : ", 6581");
        bline(B_OK, bb);
    }
    if (nsid > 2) {                     /* System Properties lists them all */
        strcpy(bb, "SID 2 TO "); addn(nsid); strcat(bb, ": "); addhex(sids[1]); strcat(bb, "-"); addhex(sids[nsid - 1]);
        bline(B_OK, bb);
    }
}

/* what the program needs against what's here. Must-haves before anything loads; the turbo comes on last,
   so only a program that can't run without it looks at it here. */
static u8 lacks(const need *n)
{
    if (n->what == N_ULT) return !uci;
    if (n->what == N_REU) return reu_kb < n->least;
    return mhz < n->least;
}

static void compare(void)
{
    u8 i, failed = 0;
    const need *n;
    for (i = 0; i < NNEEDS; ++i) {
        n = needs + i;
        if (n->what == N_MHZ) {
            if (!n->must) continue;
            turbo_on();
            POKE(0xD031, 0);            /* and off again: it loads at normal speed */
        }
        if (!lacks(n)) continue;
        if (!n->must) { bline(B_WARN, n->without); continue; }
        ++failed;
        if (n->what == N_ULT) strcpy(bb, "NEEDS AN ULTIMATE");
        else if (n->what == N_REU) { strcpy(bb, "NEEDS A "); addn(n->least); strcat(bb, " KB REU"); if (reu) { strcat(bb, ", HAS "); addn(reu_kb); } else strcat(bb, ", HAS NONE"); }
        else { strcpy(bb, "NEEDS "); addn(n->least); strcat(bb, " MHZ, HAS "); addn(mhz); }
        bline(B_FAIL, bb);
        bnote(n->fix1, LTGRAY); bnote(n->fix2, LTGRAY);
    }
    if (failed) {
        ++brow;
        bput(brow++, 0, "THIS PROGRAM CAN'T RUN HERE.", WHITE);
        bput(brow, 0, "NOTHING WAS LOADED.", WHITE);
        ++brow;
        halt();
    }
}

/* ---- WORKAROUND W3 (#1185) once $15 gives no answer ---- */
/* ---- finding the files: the start drive, drives 8-15, then the folders through the Ultimate's DOS ---- */
static const char *const fname[7] = { "GDMAIN.OBJ", "GDCFG.OBJ", "GDLIST.OBJ", "GDPICK.OBJ", "GDMISC.OBJ", "GDSAVE.OBJ", "GDABOUT.OBJ" };
static const char *const flabel[7] = { " (MAIN PROGRAM)", " (SETTINGS)", " (LISTS)", " (FOLDERS)", " (DIALOGS)", " (SAVING)", " (ABOUT)" };
static u8 hdr[2], lerr;
static char wpath[100];
static u16 wvisits;

static u8 ok00(void) { return ust[0] == '0' && ust[1] == '0'; }
static void dos(u8 cmd) { ucmd[0] = 1; ucmd[1] = cmd; ulen = 2; }

static u8 cdto(const char *p)
{
    u8 i;
    dos(0x11); for (i = 0; p[i]; ++i) ucmd[ulen++] = p[i];        /* CHANGE_DIR */
    uptr = hdr; uci_do();
    return ok00();
}

/* opens a file in the DOS folder: gdmain.obj.prg, or gdmain.obj */
static u8 dosopen(const char *s)
{
    u8 prg, i, c;
    for (prg = 1; prg != 255; --prg) {
        dos(0x02); ucmd[ulen++] = 0x01;                           /* OPEN_FILE, read */
        for (i = 0; (c = s[i]); ++i) ucmd[ulen++] = c >= 'A' && c <= 'Z' ? c + 32 : c;
        if (prg) { memcpy(ucmd + ulen, "\x2Eprg", 4); ulen += 4; }
        uptr = hdr; uci_do();
        if (ok00()) return 1;
    }
    return 0;
}
static void dosclose(void) { dos(0x03); uci_do(); }

/* is the main program here, and from this build? It is MAINLEN bytes, and its last two are the version and
   the build. Another build's folder is only remembered, in case there is nothing better. */
static char oldpath[100];
static u8 files_here(void)
{
    u8 ok;
    if (!dosopen(fname[0])) return 0;
    dos(0x06); ucmd[2] = (MAINLEN - 2) & 255; ucmd[3] = (MAINLEN - 2) >> 8; ucmd[4] = ucmd[5] = 0; ulen = 6;    /* FILE_SEEK */
    uptr = hdr; uci_do();
    dos(0x04); ucmd[2] = 2; ucmd[3] = 0; ulen = 4;                /* READ_DATA */
    hdr[0] = hdr[1] = 0; uptr = hdr; uci_do();
    ok = ucount == 2 && hdr[0] == VERTAG && hdr[1] == BUILD;
    dosclose();
    if (!ok && !oldpath[0]) strcpy(oldpath, wpath);
    return ok;
}

/* look in wpath, then up to 4 levels of folders under it (32 folders a level, 400 in all).
   It calls itself, so what each level keeps is in arrays by depth. */
static u8 wn[5], wi[5], wl[5];
static u8 walk(u8 depth)
{
    char *ent = WSCRATCH + 0x1400, *nm;
    u8 len, st;
    if (++wvisits > 400 || !cdto(wpath)) return 0;
    if (files_here()) return 1;
    if (depth >= 4) return 0;
    dos(0x13); uptr = hdr; uci_do();                              /* OPEN_DIR */
    if (!ok00()) return 0;
    wn[depth] = 0;
    dos(0x14); uci_send();                                        /* READ_DIR: a packet a name */
    for (;;) {
        ucount = 0; uptr = (u8 *)ent; uci_pkt();
        if (ucount >= 2 && (ent[0] & 0x10) && ent[1] != '.' && wn[depth] < 32) {
            len = ucount - 1 > 31 ? 31 : ucount - 1;
            nm = WSCRATCH + depth * 1024 + wn[depth] * 32;
            memcpy(nm, ent + 1, len);
            nm[len] = 0;
            ++wn[depth];
        }
        st = uci_ack();
        if (st != 0x30) break;
        uci_next();
    }
    wl[depth] = strlen(wpath);
    for (wi[depth] = 0; wi[depth] < wn[depth]; ++wi[depth]) {
        nm = WSCRATCH + depth * 1024 + wi[depth] * 32;
        if (wl[depth] + strlen(nm) + 2 > 98) continue;
        strcpy(wpath + wl[depth], nm); strcat(wpath, "/");
        if (walk(depth + 1)) return 1;
        wpath[wl[depth]] = 0;
    }
    return 0;
}

/* test folders on an FTP drive: a quick look before the long search */
static const char *const hints[2] = { "guidemo/softiec/", "gd123-test/softiec/" };

static void kset(const char *s, u8 dev) { strcpy((char *)kname, s); klen = strlen(s); kdev = dev; }

#ifdef CART
#include "cartlen.h"
extern u8 *csrc, *cdst;
extern u16 clen;
extern u8 cbank;
#pragma zpsym ("csrc")
#pragma zpsym ("cdst")
#pragma zpsym ("clen")
#pragma zpsym ("cbank")
extern u8 cart_code[], cart_end[];
static const u16 flen[7] = CARTLENS;
static const u8 fbank[7] = { 3, 9, 10, 11, 12, 13, 14 };
#endif
static u8 find(void)
{
    u8 d;
    kset(fname[0], device);
    if (!kprobe()) return 1;
    for (d = 8; d < 16; ++d) if (d != device) { kdev = d; if (!kprobe()) { device = d; return 1; } }
    if (!uci) return 0;
    dosload = 1;
    /* the folder the file browser ran us from (firmware with COPY_UI_PATH) */
    dos(0x15); uptr = (u8 *)wpath; uci_do();
    if (ok00() && ucount && ucount < 98) {
        wpath[ucount] = 0;
        if (cdto(wpath) && files_here()) return 1;
    }
#ifndef NOHINTS
    for (d = 0; d < 2; ++d) { strcpy(wpath, "/ftp/CBM Folder/"); strcat(wpath, hints[d]); if (cdto(wpath) && files_here()) return 1; }
#endif
    /* the drives 2 levels deep, the network the same (WORKAROUND W12: the list of drives leaves /ftp out), then the drives 4 deep */
    for (d = 0; d < 3; ++d) {
        strcpy(wpath, d == 1 ? "/ftp/" : "/"); wvisits = 0;
        if (walk(d == 2 ? 0 : 2)) return 1;
    }
    strcpy(wpath, oldpath);             /* only another build's files: loading them says so */
    return oldpath[0] && cdto(wpath);
}

static void locate(void)
{
    const char *p = wpath, *q;
    u8 n, ok;
#ifdef CART
    memcpy((void *)0x0340, cart_code, cart_end - cart_code);
    bline(B_OK, "GMOD2 CARTRIDGE");
    return;
#endif
    busy("LOOKING FOR THE PROGRAM FILES");
    ok = find();
    spin_off();
    if (!ok) {
        strcpy(bb, fname[0]); strcat(bb, " NOT FOUND");
        bline(B_FAIL, bb);
        if (uci) {
            bnote("STARTED FROM THE FILE BROWSER?", LTGRAY);
            bnote("USE MOUNT & RUN ON THE .D64, OR", LTGRAY);
            bnote("LOAD\"GUIDEMO\",11 FROM BASIC", LTGRAY);
        } else bnote("KEEP ALL ITS FILES TOGETHER", LTGRAY);
        halt();
    }
    if (dosload) {
        /* 24 letters: a long path shows its end, from a whole folder name */
        strcpy(bb, "FOLDER ");
        n = strlen(p);
        if (n > 24) {
            strcat(bb, "...");
            p += n - 21;
            q = strchr(p, '/');
            if (q && q[1]) p = q;
        }
        strcat(bb, p);
    } else { strcpy(bb, "PROGRAM DRIVE "); addn(device); }
    bline(B_OK, bb);
}

/* ---- loading. Every file ends with its version and build number, so a mix of old and new files is caught ---- */
static u8 getfile(u8 n, u16 to)
{
#ifdef CART
    csrc = (u8 *)0x8000; cdst = (u8 *)to; cbank = fbank[n]; clen = flen[n];
    ((void (*)(void))0x0340)();
    kend = to + flen[n];
    return 1;
#endif
    if (!dosload) {
        kset(fname[n], device); kaddr = to;
        lerr = kload();
        return !lerr;
    }
    if (!dosopen(fname[n])) { lerr = 4; return 0; }
    dos(0x04); ucmd[2] = 2; ucmd[3] = 0; ulen = 4;                /* READ_DATA: the load address */
    uptr = hdr; uci_do();
    if (ucount != 2) { dosclose(); lerr = 4; return 0; }
    uptr = (u8 *)to;
    do { dos(0x04); ucmd[2] = 0; ucmd[3] = 8; ulen = 4; uci_do(); } while (ucount);   /* 2K at a time */
    kend = (u16)uptr;
    dosclose();
    return 1;
}

static void part(u8 n, u16 to)
{
    u8 ok, b, v, t = 0;
    strcpy(bb, "LOADING "); strcat(bb, fname[n]); strcat(bb, flabel[n]);
    if (n) busy(bb); else { bb[7 + 11] = 0; busy(bb); }           /* (the long label only fits once it's done) */
    do {                                /* WORKAROUND W4: the Ultimate's IEC drive, reading over FTP, now and then ends a file early and says all is well: again */
        ok = getfile(n, to);
        b = PEEK(kend - 1); v = PEEK(kend - 2) == VERTAG;        /* build numbers start again with each version */
    } while (++t < 3 && (ok ? !v : (lerr != 4 && lerr != 5 && lerr != 30)));
    spin_off();
    if (ok && v && b == BUILD) {
        strcpy(bb, "LOADED "); strcat(bb, fname[n]); strcat(bb, n ? flabel[n] : (const char *)" (MAIN)");
#ifndef PUBLIC
        while (--t) strcat(bb, "*");                             /* test builds: a star for each extra try */
#endif
        bline(B_OK, bb);
        if (n) reu_xfer(to, 1, (n - 1) << 5, kend - 2 - to, 0x90);      /* 8K each, so all six fit in a 128K REU */
        return;
    }
    strcpy(bb, "LOADING "); strcat(bb, fname[n]);
    bline(B_FAIL, bb);
    if (ok) {
#ifdef PUBLIC
        bnote("DOESN'T MATCH THIS RELEASE", WHITE);
#else
        if (v) { strcpy(bb, "IT'S FROM BUILD "); addn(b); strcat(bb, ", NOT "); addn(BUILD); }
        else strcpy(bb, "DOESN'T MATCH THIS RELEASE");
        bnote(bb, WHITE);
#endif
        bnote("COPY ALL THE FILES AGAIN", LTGRAY);
    } else if (lerr == 4) bnote("FILE NOT FOUND", LTGRAY);
    else if (lerr == 5) bnote("DRIVE NOT ANSWERING", LTGRAY);
    else if (lerr == 30) bnote("STOPPED WITH RUN/STOP", LTGRAY);
    else bnote("LOAD ERROR", LTGRAY);
    halt();
}

void preload(void)
{
    u8 i;
    const need *n;
    clock_start();
    POKE(0xD020, 0); POKE(0xD021, 0);
    POKE(0xD015, 0);
    POKE(0xDD02, PEEK(0xDD02) | 3); POKE(0xDD00, PEEK(0xDD00) | 3);
    POKE(0xD018, 0x15); POKE(0xD016, 0xC8);
    POKE(657, 128);                     /* SHIFT + C= can't switch the font */
    nmi_off();                          /* RESTORE does nothing */
    device = PEEK(0xBA);
    memset(SCR, 0x20, 1000);
    POKE(0xD011, 0x1B);
    logo();
    brow = 6;
    check();
    compare();
    locate();
    if (reu_kb >= 128) for (i = 1; i < 7; ++i) part(i, PARTBUF);
    part(0, 0x0801);
    /* the turbo, last of all */
    turbo_on();
    strcpy(bb, "CPU: "); addn(mhz); strcat(bb, " MHZ");
    for (i = 0; i < NNEEDS; ++i) {
        n = needs + i;
        if (n->what == N_MHZ && !n->must && lacks(n)) { strcat(bb, ", "); strcat(bb, n->without); break; }
    }
    bline(i < NNEEDS ? B_WARN : B_OK, bb);
    HAND.magic[0] = 'C'; HAND.magic[1] = 'K'; HAND.build = BUILD;
    HAND.uci = uci; HAND.reu = reu; HAND.inreu = reu_kb >= 128; HAND.reu_kb = reu_kb;
    HAND.nsid = nsid; memcpy(HAND.sidadr, sids, sizeof(sids)); memcpy(HAND.sidchip, chip, sizeof(chip)); HAND.ntsc = ntsc; HAND.device = device; HAND.dosload = dosload; HAND.mhz = mhz;
    frames(warned ? (ntsc ? 120 : 100) : (ntsc ? 60 : 50));       /* a WARN gets 2 seconds to be read */
    POKE(0xD011, 0x0B);                 /* blank: the main program sets up its own screen */
    go_main();
}
