/* GUI Demo - Chris Kewl CBM Text-Based GUI Standard, shown for real */
#include "charmap.h"
#include <string.h>

typedef unsigned char u8;
typedef unsigned int u16;
typedef signed char s8;

#define SCR ((u8*)0xE000)   /* under the KERNAL ROM: write freely, read with hiread() */
#define COLR ((u8*)0xD800)
/* work memory: the dialog boxes keep what's behind them at its start */
#define WORK_SIZE 2854
extern u8 workmem[WORK_SIZE];
#define savescr (workmem)
#define savecol (workmem + 1000)
#define AT_BBS   2000               /* lists.c: the boards, 12 * 31 */
#define AT_SNAP  2372               /* set.h: Config's copy for Undo, 248 */
#define AT_ADDBBS 2620              /* lists.c: the Add BBS fields, 154 */
#define AT_OVS   2774               /* ovl.c: texts handed to another part, 80 */
#define PEEK(a) (*(volatile u8*)(a))
#define POKE(a,v) (*(volatile u8*)(a)=(v))

/* colors */
#define BLACK 0
#define WHITE 1
#define RED 2
#define CYAN 3
#define PURPLE 4
#define GREEN 5
#define BLUE 6
#define YELLOW 7
#define ORANGE 8
#define BROWN 9
#define LTRED 10
#define DKGRAY 11
#define MDGRAY 12
#define LTGREEN 13
#define LTBLUE 14
#define LTGRAY 15
#define REV 0x80

/* glyph escapes inside strings */
#define G_CHECK "\x01"
#define G_BALL  "\x02"
#define G_ELL   "\x03"
#define G_DOWN  "\x04"
#define G_RIGHT "\x05"
#define G_LEFT  "\x06"
#define G_UP    "\x07"
#define G_HEART "\x08"

/* screen codes */
#define SC_CHECK 0x7A
#define SC_BALL 0xC0
#define SC_BALLR 0xDD
#define SC_ELL 0xEB
#define SC_ELLR 0xED
#define SC_DOWN 0x60
#define SC_RIGHT 0x5B
#define SC_LEFT 0x1F
#define SC_UP 0x1E
#define SC_HEART 0x74
#define SC_STRIPE 0x5F
#define SC_LINE 0x40
#define SC_VLINE 0x5D
#define SC_UNDER 0x64
#define SC_BLOCK 0xA0
#define SC_CHECKER 0x66

/* keys (PETSCII from GETIN) */
#define K_UP 0x91
#define K_DOWN 0x11
#define K_LEFT 0x9D
#define K_RIGHT 0x1D
#define K_RET 0x0D
#define K_BACK 0x5F
#define K_STOP 0x03
#define K_SAVER 0x5E      /* the up arrow key: starts the screensaver */
#define K_F1 0x85
#define K_F3 0x86
#define K_F5 0x87
#define K_F7 0x88
#define K_F2 0x89
#define K_F4 0x8A
#define K_F6 0x8B
#define K_F8 0x8C
#define K_HOME 0x13
#define K_CLR 0x93
#define K_DEL 0x14
#define K_INST 0x94
#define K_NONE 0

/* bar roles */
#define R_TITLE 0
#define R_INFO 1
#define R_ALERT 2
#define R_WARN 3
#define R_DONE 4

/* sounds */
#define S_MOVE 1
#define S_PRESS 2
#define S_BACK 3
#define S_DONE 4
#define S_WARN 5
#define S_DING 6
#define S_ALERT 7

/* ---- scr.c ---- */
extern u8 dimmed;
extern const u16 rowoff[25];
u8 sc(u8 ch);
void put(u8 r, u8 c, const char *s, u8 col);
extern const char *sect_t[3];
const char *pathtail(const char *p, u8 w);   /* long path: ellipsis then its end */
extern u8 hour24, minute; char *timestr(u8 h, u8 m);
u8 putn(u8 r, u8 c, const char *s, u8 col, u8 n);   /* pads to n, cuts with ellipsis */
void putcut(u8 r, u8 c, const char *s, u8 col, u8 n); /* pads to n, cut silently */
void putch(u8 r, u8 c, u8 code, u8 col);
void fill(u8 r, u8 c, u8 n, u8 code, u8 col);
void clrrows(u8 r0, u8 r1); void clrin(u8 r0, u8 r1);
void putnum(u8 r, u8 c, u16 v, u8 col);
char *utoa_(u16 v);
void status_line(void);
void bar(u8 row, u8 n, const char **txt, const u8 *role);
void title(const char *t);
void sect_set(const char *l, const char *c, const char *r);
void section(void);
void msg(u8 role, const char *t);
void msg_clear(void);
void msg_silent(u8 role, const char *t);
void keybar(const char **labels, u8 graymask);   /* labels[8]: F1 F3 F5 F7 F2 F4 F6 F8 */
extern u8 in_saver, key_wait;
void pagekeys(u8 p, u8 last);   /* - Prev and + Next on row 23, gray when there's nowhere to go */
void keyflow(const char **row23, const char **row24, u8 capcol); /* cap,label pairs, NULL ends */
void dim(void);
void undim(void);
void box(u8 r, u8 h, const char *t, u8 fcol);
void box_inside(u8 r, u8 h);
void buttons(u8 r, u8 n, const char **lab, u8 sel);
void hint(const char *t);
void hint_at(u8 row, const char *t);
void scrollbar(u8 col, u8 r0, u8 h, u16 total, u16 shown, u16 top);
void newscreen(const char *t);

/* ---- input.c ---- */
extern u8 frame;
extern u8 pal;
extern u8 blink_on, blink_state;
extern u8 sounds, sndvol;
extern u8 saver_min, saver_kind, saver_col;
extern u8 joy_on, joy_port, joy_buttons, joy_hold;
u8 hold_frames(void);
extern void (*anim)(void);
extern u8 msg_timer;
void waitframe(void);
void tick(void);
u8 getkey(void);
u8 pollkey(void);
void sound(u8 n);
void waitframes(u8 n);
void blink_start(void);
u8 frames_per_sec(void);
u8 key_menu(void);
void screensaver(void);

/* ---- dlg.c ---- */
u8 dialog(u8 fcol, const char *t, const char *l1, const char *l2, const char *l3, u8 nb, const char **lab, u8 start);
u8 dlg_buttons(u8 r, u8 n, const char **lab, u8 sel);
u8 choice(const char *t, const char *q, const char **opt, u8 n, u8 cur);
u16 checks(const char *t, const char *q, const char **opt, u8 n, u16 on);
u8 colorpick(const char *t, const char *q, u8 cur);
u8 settime(void);
void work_demo(u8 kind);
u8 input_box(const char *t, const char *q, char *buf, u8 max, const char *okword);
void prog_bar(u8 r, u16 done, u16 total);
void work_box(u8 r, const char *t, const char *l1, u8 canstop);
u8 work_wait(u8 r, u16 total, u16 frames, u16 unknown_frames, u8 canstop, const char *unit);
u8 addbbs(char *name, char *host);
void testjoy(void);

/* ---- edit.c ---- */
#define E_NUM 1
#define E_PASS 2
#define E_NOKEYS 4
u8 edit_field(u8 r, u8 c, u8 w, char *buf, u8 max, u8 flags, const char *task);
extern u8 edit_exit, edit_first;

/* ---- form.c ---- */
#define F_HEAD 1
#define F_CHK 2
#define F_DROP 3
#define F_NUM 4
#define F_TEXT 5
#define F_PASS 6
#define F_ACT 7
#define F_COLOR 8
#define F_LINK 9
#define F_TIME 10
#define F_KEY 11
#define F_NOTE 12
#define F_BLANK 13
#define F_ACT2 14     /* two buttons side by side: label is the left one, opts the right one (a text, 11 letters each) */
#define F_FAST 0x80   /* needs a fast CPU */
#define ROW_OFF 0xFF  /* as a row's fmt: it does nothing right now, so it's gray */
#define F_ULT 0x40    /* needs an Ultimate */

typedef struct {
    u8 kind;
    const char *label;
    void *val;
    const char **opts;  /* drop choices; for NUM: unit format */
    u16 min, max, step; /* NUM range, TEXT max len */
    const char *hint;
    u8 fmt;             /* NUM: 0 plain (typable), 1 list in opts, 2 m:ss */
} frow;

void config(void);
extern u8 fast;
extern u8 listedge;
/* the border bars (border.s; the switch-off is resident) */
extern u8 bb_mode, bb_cnt;
void bb_off(void);
#define BB_CAN (mhz >= 40)
extern char *music_folder;
extern u8 *keyset;
const char *keyname(u8 k);
extern u8 F_labc, F_valc, F_valw, F_typed, F_side, form_dirty;
void form_draw_row(const frow *f, u8 r, u8 sel);
u8 form_key(const frow *f, u8 k, u8 r);
u8 row_dis(const frow *f);
u8 row_sel(const frow *f);
#define FK_NO 0
#define FK_ROW 1
#define FK_NEXT 2
#define FK_ALL 3
#define FK_PREV 4
u8 pick(const char *t, const char *q, const char **opt, u8 n, u8 start);
void dlg_open(void);
void dlg_close(void);
void restore_dimmed(u8 r0, u8 r1);
u8 dlg_top(u8 h);
u8 wraplines(const char *t);
u8 wrapput(u8 r, const char *t, u8 col);
void joyscan(void);
const char *numtext(const frow *f);

/* ---- screens.c ---- */
void mainmenu(void);
void help_at(u8 p);     /* 0: the main screen's page, 1: Config's */
#define help() help_at(0)
void extra(u8 n);        /* ovl.c: part 6 */
#define about() extra(0)
void quit(void);
void longlist(void);
extern u8 ll_favs;      /* Long List opens on: 1 = favorites */
extern u8 favs[32], nfavs;
#define ISFAV(s) ((favs[(s) >> 3] >> ((s) & 7)) & 1)
extern char favmsg[40];
u8 togfav(u8 i);        /* adds it, or asks and removes it: 0 = kept. Text for the status bar in favmsg */
void nowplaying(void);  /* the screen of one song, np_i */
extern u8 np_i;
u8 folderpick(char *path, const char *t);
void bbslist(void);
void crash(void);
void missing(void);
void messages(void);

/* ---- hw.c ---- */
extern u8 mhz, has_reu, has_uci, nsid, sidchip[8], ntsc, device;
extern u16 reu_kb, sidadr[8];
void take_handoff(void);
void reset_c64(void);
void copy_rom_font(void);
void copy_rom_font_from(u16 src);
/* the keys are always at the very bottom, the status bar right above them, the hint line above that.
   A screen with one row of keys has all three one row lower; keybar() sets one_row from its labels */
extern u8 one_row;
#define R_HINT (21 + one_row)
#define R_STAT (22 + one_row)
#define R_KEYS (23 + one_row)
void hint_line(u8 row, const char *t, const char *fact);   /* fact: 0 = a hint; else details, one at each end */
void hiread(void *dst, const void *src, u16 n);
void font_ck(void);
void font_rom(void);

/* ---- data ---- */
extern const u8 ckfont[2048];
extern const u8 qr[];
extern const u8 qr_n;
extern const char *const builddate;
extern const char *const buildtime;
extern const u8 buildnum;
extern const char *const buildline;
extern const char *const songs[];
extern const u8 nsongs;
extern const char *const artists[];
extern const u8 nartists;
extern const char *const drives[];
extern const u8 ndrives;
extern const char *const colnames[16];
