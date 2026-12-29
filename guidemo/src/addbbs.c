#include "gui.h"
/* ---- Add BBS: a form inside a dialog box (in part 3, with the folder picker: part 2 is full).
   Its own file: cc65 puts all of a file's strings into the last rodata-name it was given ---- */
#pragma code-name ("OVERLAY3")
#pragma rodata-name ("OVRO3")
#define a_name ((char *)workmem + AT_ADDBBS)
#define a_host (a_name + 31)
#define a_user (a_host + 81)
#define a_pass (a_user + 21)
static u16 a_port = 6400;
static const frow arow[] = {
    { F_TEXT, "Name", a_name, 0, 0, 30, 0, "Just type the name." },
    { F_TEXT, "Host", a_host, 0, 0, 80, 0, "Just type the host." },
    { F_NUM, "Port", &a_port, 0, 1, 65535u, 1, "Left and right: 1 to 65535. Or type.", 0 },
    { F_TEXT, "User", a_user, 0, 0, 20, 0, "Just type. You can leave it empty." },
    { F_PASS, "Password", a_pass, 0, 0, 20, 0, "Just type. F3 shows it as you type." },
};

static const char *const savehint = "F1 or Save BBS adds it.";
u8 o_addbbs(char *name, char *host)
{
    static const char *lab[2] = { "Save BBS", "Cancel" };
    static const char *dlab[2] = { "Discard", "Keep Editing" };
    u8 r = 2 + (19 - 13) / 2, sel = 0, k, n, i, inb = 0, bsel = 0, res = 0;
    a_name[0] = a_host[0] = a_user[0] = a_pass[0] = 0; a_port = 6400;
    F_labc = 5; F_valc = 15; F_valw = 19; F_typed = 0; form_dirty = 0;
    dlg_open();
again:
    box(r, 13, "Add BBS", WHITE);
    put(r + 2, 5, "Add a board to the list.", WHITE);
    for (i = 0; i < 5; ++i) form_draw_row(&arow[i], r + 4 + i, i == sel && !inb);
    buttons(r + 10, 2, lab, inb ? bsel : 255);
    hint_at(R_HINT, inb ? savehint : arow[sel].hint);
    sound(S_DING);
    for (;;) {
        k = getkey();
        if (k == K_BACK || k == K_STOP) goto cancel;
        if (k == K_F1) goto save;
        if (inb) {
            if (k == K_UP) { inb = 0; sel = 4; }
            else if (k == K_LEFT) bsel = 0;
            else if (k == K_RIGHT) bsel = 1;
            else if (k == K_RET) { if (bsel) goto cancel; goto save; }
            else continue;
            sound(S_MOVE);
            buttons(r + 10, 2, lab, inb ? bsel : 255);
            form_draw_row(&arow[sel], r + 4 + sel, !inb);
            hint_at(R_HINT, inb ? savehint : arow[sel].hint);
            continue;
        }
        if (k == K_UP || k == K_DOWN) {
            F_typed = 0;
            form_draw_row(&arow[sel], r + 4 + sel, 0);
            if (k == K_UP && sel) --sel;
            else if (k == K_DOWN) { if (sel < 4) ++sel; else { inb = 1; bsel = 0; } }
            sound(S_MOVE);
            if (!inb) form_draw_row(&arow[sel], r + 4 + sel, 1);
            buttons(r + 10, 2, lab, inb ? bsel : 255);
            hint_at(R_HINT, inb ? savehint : arow[sel].hint);
            continue;
        }
        n = form_key(&arow[sel], k, r + 4 + sel);
        if (n == FK_NO) continue;
        if (n & 0x80) restore_dimmed(R_STAT, 24);
        n &= 0x7F;
        if (edit_exit == K_F1) { edit_exit = 0; goto save; }
        form_draw_row(&arow[sel], r + 4 + sel, 0);
        if (n == FK_NEXT) { if (sel < 4) ++sel; else { inb = 1; bsel = 0; } }
        else if (n == FK_PREV && sel) --sel;
        if (!inb) form_draw_row(&arow[sel], r + 4 + sel, 1);
        buttons(r + 10, 2, lab, inb ? bsel : 255);
        hint_at(R_HINT, inb ? savehint : arow[sel].hint);
        continue;
save:
        n = 255;
        if (!a_name[0]) n = 0; else if (!a_host[0]) n = 1;
        if (n != 255) {
            dimmed = 0; msg(R_WARN, n ? "Host Is Needed" : "Name Is Needed"); dimmed = 1;
            if (!inb) form_draw_row(&arow[sel], r + 4 + sel, 0);
            inb = 0; sel = n;
            form_draw_row(&arow[sel], r + 4 + sel, 1);
            buttons(r + 10, 2, lab, 255);
            put(r + 4 + sel, 5, arow[sel].label, LTRED);
            continue;
        }
        strcpy(name, a_name); strcpy(host, a_host);
        res = 1;
        break;
cancel:
        if (form_dirty) {
            /* the same frame, new inside */
            box_inside(r, 13);
            box(r, 13, "Throw Away?", WHITE);
            put(r + 2, 5, "Throw away this board?", WHITE);
            put(r + 3, 5, "What you typed will be lost.", LTGRAY);
            hint_at(R_HINT, "");
            if (dlg_buttons(r + 10, 2, dlab, 1) != 0) { box_inside(r, 13); goto again; }
        }
        sound(S_BACK);
        break;
    }
    dlg_close();
    F_labc = 3; F_valc = 20; F_valw = 18;
    return res;
}
