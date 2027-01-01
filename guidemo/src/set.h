typedef struct {
    u8 autostart, nextfolder, playmode, saver, listedge, listcols, timestyle, datestyle, sizes, numsep;
    u8 turbo, fastload, sounds, sndvol, joyon, joyport, joybtn, savercol, bletright, bgap, askfav, hintpos, hintinv, facts;
    u16 saverdelay, volume, songtime, port, joyhold;
    char name[41], host[81], pass[21], folder[64];
    u8 keys[4];
    u8 saveto, asknewer;       /* on an Ultimate: 1 = the backup too, every time; ask at the start if it's newer */
} settings;
extern settings S;
#define snap (*(settings *)(workmem + AT_SNAP))
void apply(void);
u8 unsaved(void);          /* a setting differs from what was saved: Config wears a yellow * everywhere */
void save_settings(u8 what);
u8 capture(u8 a);
