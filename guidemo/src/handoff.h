/* What the pre-loader found, passed on to the main program in the last bytes of the parts' slot.
   The main program copies it first thing and checks nothing again. */
typedef struct {
    u8 magic[2];            /* "CK" */
    u8 build;
    u8 uci, reu, inreu;     /* inreu: every part is in the REU, 8K each in bank 1 */
    u16 reu_kb;
    u8 nsid;                /* how many SIDs, 1 to 8 */
    u16 sidadr[8];
    u8 sidchip[8];          /* 0 6581, 1 8580, 255 can't tell */
    u8 ntsc, device;
    u8 dosload;             /* 1: files come through the Ultimate's command interface, not a drive */
    u8 mhz;                 /* measured, turbo on */
} handoff;
#define HAND (*(handoff *)0xCFC0)
