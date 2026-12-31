/* part 5: where the settings are kept.
     A disk              on that disk
     An IEC folder       /Flash/saves on the Ultimate, and a backup in the program's own folder
     A cartridge         /Flash/saves, and a backup in /saves on the SD card, or on a USB stick if there's no card.
                         The cartridge's own chip as well, for VICE and real boards.
   The Flash copy wins. If it's gone (an Ultimate update can erase it), the newest backup is put back there. */
#include "gui.h"
#include "set.h"
#pragma code-name ("OVERLAY5")
#pragma rodata-name ("OVRO5")
#pragma bss-name ("OVBS5")         /* its variables too: main memory is full */
#pragma data-name ("OVBS5")        /* (apart from the code: the compiler puts them in front of each function) */
#define NAME "GUIDEMO.INI"
#define ID 0x4744                  /* "GD" */
#define FMT 2                      /* goes up when the settings change: an older program leaves a newer file alone */
#define WORDS ((sizeof(settings) + 1) / 2)
#define sa ((char *)workmem + AT_OVS)           /* the message for the status bar */
extern u8 load_mode, sv_mode, device;

/* ---- the check sum, over snap ---- */
static u16 sum(void)
{
    u16 i, t = 0x55AA;
    const u16 *p = (const u16 *)&snap;
    for (i = 0; i < WORDS; ++i) t += p[i];
    return t;
}

#ifdef CART
/* ---- the cartridge's EEPROM (GMod2: a 93C86, 1024 words of 16 bits): the same words as in the file.
   Only words that changed are written. ---- */
#define EE (*(volatile u8 *)0xDE00)
static void ee_out(u16 v, u8 n)
{
    u8 b;
    while (n--) {
        b = (v >> n) & 1 ? 0x50 : 0x40;
        EE = b; EE = b | 0x20; EE = b;
    }
}
static void ee_cmd(u16 c) { EE = 0; EE = 0x40; ee_out(c, 13); }
static u16 ee_read(u16 a)
{
    u16 v = 0;
    u8 n;
    ee_cmd(0x1800 | a);
    for (n = 16; n; --n) { EE = 0x60; EE = 0x40; v = (v << 1) | (EE >> 7); }
    EE = 0; EE = 0x40;
    return v;
}
static u8 ee_word(u16 a, u16 v)
{
    u16 t;
    if (ee_read(a) == v) return 1;
    ee_cmd(0x1400 | a); ee_out(v, 16);
    EE = 0; EE = 0x40;                          /* it writes now: data out goes high when it's done */
    for (t = 0; t < 20000; ++t) if (EE & 0x80) break;
    return ee_read(a) == v;
}
static u8 chip_save(void)
{
    u16 i;
    u16 *p = (u16 *)&snap;
    u8 ok;
    ee_cmd(0x1300);                             /* writing on */
    ok = ee_word(0, ID) & ee_word(1, FMT) & ee_word(2, sizeof(settings));
    for (i = 0; i < WORDS; ++i) ok &= ee_word(i + 3, p[i]);
    ok &= ee_word(WORDS + 3, sum());
    ee_cmd(0x1000);                             /* and off */
    EE = 0; EE = 0x40;
    return ok;
}
static u8 chip_load(void)
{
    u16 i;
    u16 *p = (u16 *)&snap;
    if (ee_read(0) != ID || ee_read(1) != FMT || ee_read(2) != sizeof(settings)) return 0;
    for (i = 0; i < WORDS; ++i) p[i] = ee_read(i + 3);
    return ee_read(WORDS + 3) == sum();
}
#endif

/* ---- the places. 0-19: /SD, /Usb0, /Usb1, /Usb2, five each: the drive itself, then Part0-Part3 (a stick with
   more than one partition shows them as folders). Then the Flash Disk, the program's folder, and the drive
   it was loaded from. All but the last go through the Ultimate's command interface. ---- */
#define FLASH 20
#define HERE 21
#define DRIVE 22
static const char *const drv[5] = { "/SD", "/Usb0", "/Usb1", "/Usb2", "/Flash" };
extern u8 ucmd[96], ulen;
extern u8 *uptr;
#pragma zpsym ("uptr")
extern u16 ucount;
void uci_do(void);
u8 ok00(void);
void dos(u8 cmd);
#define CHUNK 64
static u8 buf[CHUNK + 40];
static u8 omode;
static u8 dskerr;
#ifdef CART
#define dsk 0                   /* a cartridge has no program drive */
#define k_put(c)
#define k_get() 0
#define k_st() 0
#define k_in(n) 0
#define k_out(n) 0
#else
static u8 dsk, tur;
#endif

static void say(u8 cmd, u8 d, const char *f)    /* a command and a path: place d, then f */
{
    u8 c, i;
    char *p = sa + 40;
    *p = 0;
    if (d < HERE) {
        strcpy(p, drv[d / 5]);
        if (d % 5) { strcat(p, "/Part0"); p[strlen(p) - 1] += d % 5 - 1; }
    }
    if (d == HERE) { strcat(p, f + 7); strcat(p, ".SEQ"); }     /* no /saves/ in its own folder, and the name the IEC drive gives it */
    else strcat(p, f);
    dos(cmd);
    if (cmd == 0x02) ucmd[ulen++] = omode;       /* OPEN_FILE: the mode */
    for (i = 0; (c = p[i]); ++i) ucmd[ulen++] = (c >= 'A' && c <= 'Z') ? c + 32 : c;
    if (cmd == 0x08) ucmd[ulen++] = 0;          /* FILE_STAT wants the end marked */
    uptr = buf; uci_do();
}

#ifdef CART
static u8 fopen_(u8 d, u8 mode) { omode = mode; say(0x02, d, "/saves/" NAME); return ok00(); }    /* mode: 1 read, 10 write a new one */
static u8 fclose_(void) { dos(0x03); uptr = buf; uci_do(); return ok00(); }
#else
/* ---- the drive, through the KERNAL ---- */
u8 k_open(u8 n);
void __fastcall__ k_close(u8 n);
u8 __fastcall__ k_in(u8 n);
u8 __fastcall__ k_out(u8 n);
void k_clr(void);
u8 k_get(void);
void __fastcall__ k_put(u8 c);
u8 k_st(void);
extern u8 kname[20], klen, kdev;
static u8 kop(u8 n, const char *s) { strcpy((char *)kname, s); klen = strlen(s); kdev = device; return k_open(n); }
static u8 kstat(void)                           /* the drive's answer: its text to buf, its number back */
{
    u8 i = 0, c;
    memset(buf, 0, 42);
    if (!k_in(15)) do { c = k_get(); if (i < 40) buf[i++] = c; } while (c != 13 && !k_st());
    k_clr();
    return i > 2 ? (buf[0] - '0') * 10 + buf[1] - '0' : 74;
}
static void slow(void) { tur = PEEK(0xD031); POKE(0xD031, 0); }     /* a real drive needs exact timing */

static u8 fopen_(u8 d, u8 mode)                 /* mode: 1 read, 10 write a new one */
{
    dsk = d == DRIVE;
    if (!dsk) { omode = mode; say(0x02, d, "/saves/" NAME); return ok00(); }
    slow();
    dskerr = 74;
    if (!kop(15, mode == 1 ? "" : "S0:" NAME)) {
        if (mode != 1 && kstat() == 26) dskerr = 26;           /* write protected */
        else if (!kop(2, mode == 1 ? NAME ",S,R" : NAME ",S,W")) dskerr = kstat();
        if (!dskerr) return 1;
        k_close(2);
    }
    k_close(15); POKE(0xD031, tur);
    return 0;
}
static u8 fclose_(void)
{
    if (!dsk) { dos(0x03); uptr = buf; uci_do(); return ok00(); }
    k_clr(); k_close(2); dskerr = kstat(); k_close(15);
    POKE(0xD031, tur);
    return !dskerr;
}
#endif

/* ---- the file is text a person can read and fix: NAME=VALUE, a CR after each. The names are in the order of
   the settings (set.h): 24 bytes, 5 numbers, 4 texts, 4 keys, 1 byte. A line that's missing, unknown or
   out of range changes nothing, so it leaves the default. ---- */
static const char names[] = "AUTOSTART\0NEXTFOLDER\0PLAYMODE\0SAVER\0LISTEDGE\0LISTCOLUMNS\0TIMESTYLE\0DATESTYLE\0SIZES\0NUMBERS\0"
    "TURBO\0FASTLOAD\0SOUNDS\0SOUNDVOLUME\0JOYSTICK\0JOYPORT\0BUTTONS\0SAVERCOLOR\0LETTERS\0GAP\0ASKREMOVE\0HINTPOS\0HINTSTYLE\0CPUREU\0"
    "SAVERDELAY\0VOLUME\0SONGTIME\0PORT\0HOLDTIME\0NAME\0HOST\0PASSWORD\0FOLDER\0PAUSE\0NEXT\0PREVIOUS\0FAVORITE\0BACKUP";
#define NSET 38
#define CR "\n"                 /* a real CR, $0D: cc65 swaps \n and \r on the C64, and \x0D too */
static const u8 most[24] = { 1,1,4,2,3,1,1,1,1,1, 8,1,3,2,1,1,2,15,1,2,1,1,1,1 };
static const u16 most2[5] = { 4, 10, 600, 65535u, 4 };
static const u8 least2[5] = { 0, 1, 30, 1, 0 };
static const u8 toff[4] = { 0, 41, 122, 143 }, tlen[4] = { 40, 80, 20, 63 };
static char line[96];
static u8 bn, bi, eof;

static void out(const char *t)                  /* text to the file, a chunk at a time; 0 = the rest */
{
    u8 c;
    for (;;) {
        c = t ? *t++ : 0;
        if (t && !c) return;
        if (t) line[bn++] = c;
        if (bn == CHUNK || (!t && bn)) {
            dos(0x05); ucmd[2] = 0; ucmd[3] = 0; memcpy(ucmd + 4, line, bn); ulen = 4 + bn; uptr = buf; uci_do();
            if (!ok00()) eof = 1;
            bn = 0;
        }
        if (!t) return;
    }
}
static void put_(const char *t)
{
    if (!dsk) { out(t); return; }
    while (*t) k_put(*t++);
    if (k_st()) eof = 1;
}
static u8 in(void)                              /* the next character of the file, 0 at its end */
{
    u8 c;
    if (dsk) {
        if (eof) return 0;
        c = k_get();
        if (k_st()) eof = 1;
        return c;
    }
    if (bi == bn) {
        if (eof) return 0;
        dos(0x04); ucmd[2] = CHUNK; ucmd[3] = 0; ulen = 4; uptr = buf; uci_do();
        bn = ucount; bi = 0;
        if (bn < CHUNK) eof = 1;
        if (!bn) return 0;
    }
    return buf[bi++];
}
static u16 num(const char *p)                   /* 65535 for anything that isn't a number */
{
    u16 v = 0;
    if (!*p) return 65535u;
    for (; *p; ++p) { if (*p < '0' || *p > '9') return 65535u; v = v * 10 + *p - '0'; }
    return v;
}
#define B(x) ((u8 *)&(x))
static u8 file_load(u8 d)                       /* over what's in snap. 0 no file or no good, 1 loaded, 2 a newer program's */
{
    u8 c, n, i, got = 0;
    u16 v;
    const char *q;
    char *e;
    if (!fopen_(d, 1)) return 0;
    if (dsk && k_in(2)) { fclose_(); return 0; }
    bn = bi = eof = 0;
    do {
        n = 0;
        while ((c = in()) && c != 13 && c != 10) if (n < 95) line[n++] = c;
        line[n] = 0;
        for (e = line; *e && *e != '='; ++e) ;
        if (!*e) continue;
        *e++ = 0; v = num(e);
        if (!strcmp(line, "FORMAT")) { if (v > FMT) { got = 255; break; } ++got; continue; }
        for (q = names, i = 0; i < NSET; ++i) { if (!strcmp(line, q)) break; q += strlen(q) + 1; }
        if (i == NSET) continue;
        ++got;
        if (i < 24) { if (v <= most[i]) B(snap)[i] = v; }
        else if (i < 29) { if (*e && v <= most2[i - 24] && v >= least2[i - 24]) ((u16 *)(B(snap) + 24))[i - 24] = v; }
        else if (i < 33) { i -= 29; if (strlen(e) <= tlen[i]) strcpy(snap.name + toff[i], e); }
        else if (i < 37) { if (v < 256) snap.keys[i - 33] = v; }
        else if (v < 2) snap.backup = v;
    } while (c || !eof);
    fclose_();
    return got == 255 ? 2 : got > 1;
}
static u8 file_save(u8 d)
{
    u8 i;
    const char *q;
    i = file_load(d);
    memcpy(&snap, &S, sizeof(S));
    if (i == 2) { dskerr = 255; return 0; }
    if (d < HERE) say(0x16, d, "/saves");       /* CREATE_DIR: it may be there already */
    if (!fopen_(d, 10)) return 0;
    if (dsk && k_out(2)) { fclose_(); return 0; }
    bn = eof = 0;
    put_("FORMAT="); put_(utoa_(FMT)); put_(CR);
    for (q = names, i = 0; i < NSET; ++i) {
        put_(q); put_("="); q += strlen(q) + 1;
        if (i >= 29 && i < 33) put_(S.name + toff[i - 29]);
        else {
            u16 v = S.backup;
            if (i < 24) v = B(S)[i]; else if (i < 29) v = ((u16 *)(B(S) + 24))[i - 24]; else if (i < 37) v = S.keys[i - 33];
            put_(utoa_(v));
        }
        put_(CR);
    }
    if (!dsk) out(0);
    i = eof;
    if (!fclose_() || i) return 0;
#ifndef CART
    if (dsk && sv_mode) return 1;               /* the backup in an IEC folder: the drive said it's fine. Reading it
                                                   back is slow, and can give the Ultimate's own older copy */
#endif
    memset(&snap, 0, sizeof(S)); snap.backup = 2;
    memcpy(snap.name, S.name, 206);             /* (what's behind the end of each text) */
    snap.name[0] ^= 1;
    i = file_load(d) == 1 && (d == HERE || !memcmp(&snap, &S, sizeof(S)));     /* read it back. On a network
        folder (HERE) the Ultimate can answer with its own older copy, so there a good file is enough */
    memcpy(&snap, &S, sizeof(S));
    return i;
}

#ifdef CART
#define BACKUPS 20
static u8 bootpart(u8 d)                        /* a partition a PC starts from (it has an EFI folder): hands off */
{
    if (!(d % 5)) return 0;
    say(0x08, d, "/EFI");                       /* FILE_STAT */
    return ok00();
}
#endif
static u16 day, clock_;
static u8 dated(u8 d)                           /* the file's date to buf 4-7; a clock nobody set says 2015 or less */
{
    say(0x08, d, "/saves/" NAME);
    if (!ok00()) return 0;
    if (((u16 *)buf)[2] < (36u << 9)) ((u16 *)buf)[2] = ((u16 *)buf)[3] = 0;
    return 1;
}
static u8 newest(void)                          /* the newest backup's place, 255 none */
{
#ifdef CART
    u8 d, best = 255;
    u16 a, b;
    for (d = 0; d < BACKUPS; ++d) {
        if (!dated(d)) continue;
        a = ((u16 *)buf)[2]; b = ((u16 *)buf)[3];
        if (best != 255 && (a < day || (a == day && b <= clock_))) continue;
        if (file_load(d) != 1) continue;
        best = d; day = a; clock_ = b;
    }
    return best;
#else
    day = 0;
    if (load_mode) { if (dated(HERE)) day = ((u16 *)buf)[2]; return HERE; }
    return DRIVE;
#endif
}

/* 0 = one place only (a disk, or a cartridge's chip), 1 = the Flash Disk and a backup */
static void where(void)
{
    sv_mode = 0;
    if (!has_uci) return;
#ifndef CART
    if (!load_mode) {                           /* a folder on the Ultimate's own IEC drive, or a disk? */
        u8 i;
        slow();
        if (!kop(15, "UI")) kstat();
        k_close(15);
        POKE(0xD031, tur);
        for (i = 0; i < 30; ++i) if (!memcmp(buf + i, "ULTIMATE", 8)) sv_mode = 1;
        return;
    }
#endif
    sv_mode = 1;
}

static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
static u8 start(void)
{
    u8 d, f;
    where();
    if (sv_mode) {
        memcpy(&snap, &S, sizeof(S));
        f = file_load(FLASH);
        if (f != 1) {
            d = newest();
            if (d != 255 && file_load(d) == 1) {
                memcpy(&S, &snap, sizeof(S));
                if (!f && !file_save(FLASH)) return 0;
                strcpy(sa, "Restored From "); strcat(sa, d < HERE ? drv[d / 5] : (const char *)"This Folder");
                if (day) {
                    strcat(sa, ", "); f = strlen(sa);
                    memcpy(sa + f, months + ((day >> 5 & 15) - 1) * 3, 3); sa[f + 3] = ' '; sa[f + 4] = 0;
                    strcat(sa, utoa_(day & 31));
                }
                return R_DONE;
            }
#ifdef CART
            if (!chip_load())
#endif
            return 0;
        }
    } else {
#ifdef CART
        if (!chip_load()) return 0;
#else
        memcpy(&snap, &S, sizeof(S));
        if (file_load(DRIVE) != 1) return 0;
#endif
    }
    memcpy(&S, &snap, sizeof(S));
    return 0;
}

static settings old;
static u8 store2(void)                          /* gives the message's role, its text in sa */
{
    u8 f, d = 255;
#ifdef CART
    u8 chip = chip_save();
#endif
    if (!sv_mode) {
#ifdef CART
        if (chip && mhz > 1) {                  /* turbo: an Ultimate, so the chip isn't a real one */
            strcpy(sa, "Saved Until Power Off: UCI Is Off");
            return R_WARN;
        }
        strcpy(sa, chip ? "Saved: Settings" : "Can't Save on This Cartridge");
        return chip ? R_DONE : R_WARN;
#else
        if (file_save(DRIVE)) { strcpy(sa, "Saved: Settings"); return R_DONE; }
        strcpy(sa, "Can't Save: ");
        strcat(sa, dskerr == 255 ? "File Is Newer" : dskerr == 26 ? "Write Protected" : dskerr == 72 || dskerr == 67 ? "Disk Full" : dskerr == 74 ? "No Disk" : "Drive Error ");
        if (sa[strlen(sa) - 1] == ' ') strcat(sa, utoa_(dskerr));
        return R_WARN;
#endif
    }
    f = file_save(FLASH);
    if (S.backup) {
#ifdef CART
        for (d = 0; d < BACKUPS; ++d) if (!bootpart(d) && file_save(d)) break;
        if (d == BACKUPS) d = 255;
#else
        d = load_mode ? HERE : DRIVE;
        if (!file_save(d)) d = 255;
#endif
    }
    if (d == 255 && !f) {
#ifdef CART
        if (chip) { strcpy(sa, "Saved Until Power Off: No Drive"); return R_WARN; }
#endif
        strcpy(sa, "Can't Save: No Drive to Write To");
        return R_WARN;
    }
    strcpy(sa, "Saved: ");
    if (f) strcat(sa, d != 255 ? "Flash, Backup " : S.backup ? "Flash Only, No Backup" : "Flash, Backup Is Off");
    if (d != 255) {
        if (d < HERE) { if (f) strcat(sa, "on "); strcat(sa, drv[d / 5]); }
        else strcat(sa, "in Folder");
        if (!f) strcat(sa, ", Not in Flash");
    }
    return R_DONE;
}

static u8 store(void)                           /* what couldn't be saved keeps its yellow star */
{
    u8 r;
    memcpy(&old, &snap, sizeof(S));
    memcpy(&snap, &S, sizeof(S));
    r = store2();
    memcpy(&snap, r == R_WARN && sa[0] == 'C' ? &old : &S, sizeof(S));       /* "Can't Save..." */
    return r;
}

/* 0 at the start, 1 save, 2 the backup is being turned off: sure? */
u8 o_saving(u8 what)
{
    static const char *b[2] = { "Turn Off", "Keep Backup" };
    if (!what) return start();
    if (what == 1) return store();
    return !dialog(WHITE, "Backup Saves", "Turn the backup off?",
        "An Ultimate update can erase the Flash Disk, and your settings with it.", 0, 2, b, 1);
}
