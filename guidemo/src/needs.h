/* What this program needs. The rest of the pre-loader is the same in every program; this table is
   what changes. A row is a must-have (the pre-loader halts without it) or a nice-to-have (a yellow
   WARN line says what the program does without it). Texts: 31 letters a line. */
#define N_ULT 0             /* the Ultimate command interface */
#define N_REU 1             /* least: KB */
#define N_MHZ 2             /* least: MHz with the turbo on */
typedef struct {
    u8 what, must;
    u16 least;
    const char *without;    /* the WARN: what's missing, and what that costs */
    const char *fix1, *fix2;/* the halt: how to fix it */
} need;

#define FIX_ULT "USE AN ULTIMATE, WITH COMMAND", "INTERFACE TURNED ON IN ITS MENU"
#define FIX_REU "TURN ON THE REU IN THE ULTIMATE", "MENU, OR PLUG ONE IN"
#define FIX_MHZ "SET TURBO CONTROL TO TURBO", "REGISTERS IN THE ULTIMATE MENU"

static const need needs[] = {
#if TESTHALT == 2           /* tests/gdhalt2: can't run without turbo */
    { N_MHZ, 1, 40, "", FIX_MHZ },
#elif TESTHALT              /* gdhalt: acts as if there is no REU, and can't run without it */
    { N_REU, 1, 512, "", FIX_REU },
#else
    { N_REU, 0, 512, "NO REU: PARTS LOAD WHEN NEEDED", FIX_REU },
    { N_ULT, 0, 0, "NO ULTIMATE: NO FOLDER PICKER", FIX_ULT },
    { N_MHZ, 0, 40, "NO BORDER BARS", FIX_MHZ },
#endif
};
#define NNEEDS (sizeof(needs) / sizeof(needs[0]))
