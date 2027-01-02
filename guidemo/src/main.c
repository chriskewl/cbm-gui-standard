#include "gui.h"
#include "set.h"
#include <stdlib.h>

void nmi_setup(void);
void brkcrash(void);
void snd_setup(void);
void settings_init(void);
extern u8 sv_role;             /* form.c: there's a question about the backup */

typedef struct { const char *name; u8 place; const char *hint; } mitem;
static const mitem items[] = {
    { "Config", 1, "Every kind of setting, in groups." },
    { "Confirm Box", 0, "A Confirm: the safe button is lit." },
    { "Save Changes", 0, "A Confirm with three buttons." },
    { "Error Box", 0, "An Error: what went wrong, the fix." },
    { "Working Box", 0, "A wait you can stop." },
    { "Saving Box", 0, "A wait you can't stop: no Cancel." },
    { "Long Words", 0, "Words too long for buttons: a list." },
    { "Pick One", 0, "A Choice box: round marks, one ball." },
    { "Pick Several", 0, "A Choice box: square marks, checks." },
    { "Colors", 0, "The color picker: 16 colors, a grid." },
    { "Set Time", 0, "Hour, Minute, AM / PM. Or type it." },
    { "Input Box", 0, "A short question that needs typing." },
    { "Add BBS", 0, "A form inside a dialog box." },
    { "BBS List", 1, "Add, reorder and delete, numbered." },
    { "Folder Pick", 1, "The folder picker: drives, folders." },
    { "Long List", 1, "2 or 3 columns, a choice of edges." },
    { "Messages", 0, "Status bar messages, one per press." },
    { "Missing HW", 0, "Can't run without it: an Error box." },
    { "Joystick", 0, "The Test Joystick box." },
    { "Screensaver", 0, "Starts the screensaver now." },
    { "Crash Screen", 0, "A test crash report with a QR code." },
    { "Help", 1, "Help pages: the keys." },
    { "About", 1, "This program and this computer." },
    { "Quit", 0, "Asks first, then resets the C64." },
};
#define NITEMS (sizeof(items) / sizeof(items[0]))
static const char *const mainkeys[8] = { "Show", "Random", "Config", "Help", "Drive", "Favs", "About", "Quit" };
static u8 drive = 1;
u8 favs[32], nfavs;

static void m_item(u8 i, u8 hl)
{
    u8 r = 3 + i / 3, c = 1 + (i % 3) * 13;
    if (hl) { fill(r, c, 12, 0x20, CYAN | REV); putcut(r, c, items[i].name, CYAN | REV, 12); }
    else putcut(r, c, items[i].name, items[i].place ? LTBLUE : LTGRAY, 12);
}

static char cntb[10];
static void m_draw(u8 sel)
{
    u8 i;
    newscreen("Demo Menu");
    keybar((const char **)mainkeys, nfavs ? 0 : 0x20);   /* F4 Favs: dark gray with nothing to show */
    for (i = 0; i < NITEMS; ++i) m_item(i, i == sel);
    put(13, 1, "Light blue opens a screen. The rest", DKGRAY);
    put(14, 1, "open a dialog box over this one.", DKGRAY);
    hint(items[sel].hint);
    strcpy(cntb, utoa_(NITEMS)); strcat(cntb, " Demos");
    sect_set(0, cntb, 0);
    section();
}

static const char *const pick_opts[] = { "Loop All", "Loop 1", "All Once", "To End", "1 Song" };
static const char *const sev_opts[] = { "Folders", "Songs", "Lyrics", "Title Cards", "Stereo Parts" };
static u8 pick_cur, colr = LTBLUE;
static u16 sev_on = 3;
static char inbuf[31] = "My Mix";

/* returns 1 when the whole screen must be drawn again */
#pragma bss-name (push, "LOWBSS")   /* scratch: written before read, not cleared at start */
static char b[40], h[81];
#pragma bss-name (pop)
static u8 run(u8 i)
{
    const char *two[2], *three[3];
    u8 n, r;
    u16 w;
    switch (i) {
    case 0: config(); return 1;
    case 1:
        if (!nfavs) { msg(R_WARN, "No Favorites Yet"); break; }
        two[0] = "Clear"; two[1] = "Keep";
        strcpy(b, "Clear all "); strcat(b, utoa_(nfavs)); strcat(b, " favorites?");
        if (dialog(WHITE, "Clear Favorites", b, "They can't be brought back.", 0, 2, two, 1) == 0) {
            memset(favs, 0, 32); nfavs = 0;
            keybar((const char **)mainkeys, 0x20);
            msg(R_DONE, "Cleared: Favorites");
        }
        break;
    case 2:
        three[0] = "Save"; three[1] = "Discard"; three[2] = "Cancel";
        n = dialog(WHITE, "Unsaved Changes", "Save the playlist first?", "Discard throws the changes away.", 0, 3, three, 2);
        if (n == 0) msg(R_DONE, "Saved: Playlist");
        else if (n == 1) msg(R_DONE, "Discarded Changes");
        break;
    case 3:
        two[0] = "Pick Drive"; two[1] = "OK";
        if (dialog(LTRED, "Drive Not Answering", "Drive 9 is not answering.", "Turn it on, or pick another.", 0, 2, two, 1) == 0) {
            n = choice("Drive", "Pick the drive.", (const char **)drives, ndrives, drive);
            if (n != 255) { drive = n; strcpy(b, "Picked: Drive "); strcat(b, drives[n]); msg(R_DONE, b); }
        }
        break;
    case 4:
        r = 2 + (19 - 9) / 2;
        dlg_open();
        work_box(r, "Reading Folder", "/Usb1/CGSC/DC Star and CPR/", 1);
        n = work_wait(r, 454, 200, 100, 1, "Entries");
        dlg_close();
        if (n) msg(R_DONE, "Read: 454 Entries"); else msg(R_WARN, "Reading Canceled");
        break;
    case 5:
        r = 2 + (19 - 9) / 2;
        dlg_open();
        work_box(r, "Saving Playlist", "/Usb1/CGSC/My Mix.pls", 0);
        work_wait(r, 120, 150, 0, 0, "Songs");
        dlg_close();
        msg(R_DONE, "Saved: My Mix.pls");
        break;
    case 6:
        three[0] = "Restart From the Top"; three[1] = "Carry On From Here"; three[2] = "Cancel";
        n = dialog(WHITE, "Resume", "Where should playing start?", 0, 0, 3, three, 2);
        if (n == 0) msg(R_DONE, "Playing: From the Top");
        else if (n == 1) msg(R_DONE, "Playing: From Here");
        break;
    case 7:
        n = choice("Play Mode", "How should songs play?", (const char **)pick_opts, 5, pick_cur);
        if (n != 255) { pick_cur = n; strcpy(b, "Picked: "); strcat(b, pick_opts[n]); msg(R_DONE, b); }
        break;
    case 8:
        w = checks("Search In", "Which things to search?", (const char **)sev_opts, 5, sev_on);
        if (w != 0xFFFF) { sev_on = w; for (n = 0, r = 0; n < 5; ++n) r += (w >> n) & 1; strcpy(b, "Picked: "); strcat(b, utoa_(r)); strcat(b, " of 5"); msg(R_DONE, b); }
        break;
    case 9:
        n = colorpick("Text Color", "Which color for text?", colr);
        if (n != 255) { colr = n; strcpy(b, "Picked: "); strcat(b, colnames[n]); msg(R_DONE, b); }
        break;
    case 10:
        if (settime()) { strcpy(b, "Set: Clock "); strcat(b, timestr(hour24, minute)); msg(R_DONE, b); }
        break;
    case 11:
        if (input_box("Save Playlist", "Name the playlist:", inbuf, 30, "Save") == 0) {
            if (!inbuf[0]) msg(R_WARN, "A Name Is Needed");
            else { strcpy(b, "Saved: "); strcat(b, inbuf); msg(R_DONE, b); }
        }
        break;
    case 12:
        n = addbbs(b, h);
        if (n) { strcpy(h, "Added: "); strcat(h, b); msg(R_DONE, h); }
        break;
    case 13: bbslist(); return 1;
    case 14:
        strcpy(h, music_folder);
        if (folderpick(h, "Pick Music Folder")) { strcpy(b, "Picked: "); strcat(b, pathtail(h, 26)); msg(R_DONE, b); }
        return 1;
    case 15: longlist(); return 1;
    case 16: messages(); break;
    case 17: missing(); return 1;
    case 18: testjoy(); break;
    case 19: screensaver(); break;
    case 20: crash(); return 1;
    case 21: help(); return 1;
    case 22: about(); return 1;
    case 23: quit(); break;
    }
    return 0;
}

void mainmenu(void)
{
    u8 sel = 0, k, n, i;
    m_draw(sel);
    if (sv_role) { save_settings(2); m_draw(sel); }        /* the backup is newer, or there are no settings here yet */
    for (;;) {
        k = getkey();
        n = sel;
        if (k == K_DOWN) { if (sel + 3 < NITEMS) n = sel + 3; }
        else if (k == K_UP) { if (sel >= 3) n = sel - 3; }
        else if (k == K_RIGHT) { if (sel + 1 < NITEMS) n = sel + 1; }
        else if (k == K_LEFT) { if (sel) n = sel - 1; }
        else if (k == K_RET || k == K_F1 || k == K_F3) {
            if (k == K_F3) { sel = rand() % (NITEMS - 1); m_draw(sel); }
            sound(S_PRESS);
            if (run(sel)) m_draw(sel);
            continue;
        }
        else if (k == K_F5) { if (run(0)) m_draw(sel); continue; }
        else if (k == K_F7) { help(); m_draw(sel); continue; }
        else if (k == K_F6) { about(); m_draw(sel); continue; }
        else if (k == K_F8) { quit(); continue; }
        else if (k == K_F2) {
            n = choice("Drive", "Pick the drive.", (const char **)drives, ndrives, drive);
            if (n != 255 && n != drive) { char b[24]; drive = n; strcpy(b, "Picked: Drive "); strcat(b, drives[n]); msg(R_DONE, b); }
            continue;
        }
        else if (k == K_F4) {
            if (!nfavs) { msg(R_WARN, "No Favorites Yet"); continue; }
            ll_favs = 1; longlist(); ll_favs = 0; m_draw(sel); continue;
        }
#ifndef PUBLIC
        else if (k == 0x40) { __asm__("brk"); __asm__("nop"); m_draw(sel); continue; }      /* @ in a test build: a crash, to see its screen */
#endif
        else if ((k >= 0x41 && k <= 0x5A) || (k >= 0xC1 && k <= 0xDA)) {
            k = (k >= 0xC1) ? k - 0x80 : k;
            for (i = 1; i <= NITEMS; ++i) if ((items[(sel + i) % NITEMS].name[0] & 0xDF) == k) break;
            if (i > NITEMS) { msg(R_WARN, "Nothing Found"); continue; }
            n = (sel + i) % NITEMS;
        }
        if (n != sel) {
            sound(S_MOVE);
            m_item(sel, 0); sel = n; m_item(sel, 1);
            hint(items[sel].hint);
        }
    }
}

int main(void)
{
    take_handoff();       /* what the pre-loader found; it loaded everything too */
    POKE(0xD020, 0); POKE(0xD021, 0);
    POKE(0xD011, PEEK(0xD011) & 0xEF);    /* the display off, before anything of ours shows */
    waitframe();           /* (the picture being drawn goes on to its end: with turbo it would show our font) */
    memcpy((u8 *)0xE800, ckfont, 2048);    /* writes go to the RAM under the KERNAL */
    POKE(0xDD02, PEEK(0xDD02) | 3);
    POKE(0xDD00, PEEK(0xDD00) & 0xFC);      /* VIC bank 3: $C000-$FFFF */
    font_ck();
    memset(SCR, 0x20, 1000);
    POKE(650, 128);       /* every key repeats */
    POKE(657, 128);       /* SHIFT + C= can't switch the font */
    snd_setup();
    nmi_setup();          /* RESTORE does nothing */
#ifndef PUBLIC
    *(u16 *)0x0316 = (u16)brkcrash;
#endif
    POKE(0xD011, PEEK(0xD011) | 0x10);
    srand(PEEK(0xD012) | (PEEK(0xA2) << 8));
    settings_init();
    while (nfavs < 12) { favs[nfavs] = 0x08; ++nfavs; }     /* the demo starts with 12 */
    mainmenu();
    return 0;
}
