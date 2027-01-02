#include "gui.h"
#include "handoff.h"

/* what the pre-loader found */
u8 mhz, has_reu, has_uci, nsid, sidchip[8], ntsc, device;
u16 reu_kb, sidadr[8];
u8 workmem[WORK_SIZE];
extern u8 cached[7], load_mode;

void take_handoff(void)
{
    u8 i;
    if (HAND.magic[0] != 'C' || HAND.magic[1] != 'K' || HAND.build != buildnum) reset_c64();   /* not started by it */
    HAND.magic[0] = 0;
    has_uci = HAND.uci; has_reu = HAND.reu; reu_kb = HAND.reu_kb;
    nsid = HAND.nsid; memcpy(sidadr, HAND.sidadr, 16); memcpy(sidchip, HAND.sidchip, 8); ntsc = HAND.ntsc; pal = !ntsc;
    device = HAND.device; load_mode = HAND.dosload; mhz = HAND.mhz;
    for (i = 1; i < 7; ++i) cached[i] = HAND.inreu;
}

/* the C64's ROM font (lowercase set) copied under the KERNAL at $F000, for the crash screen */
void copy_rom_font_from(u16 src)
{
    u16 i;
    u8 old = PEEK(0x01);
    __asm__("sei");
    POKE(0x01, (old & 0xF8) | 0x01);   /* char ROM at $D000, BASIC and KERNAL out: the C stack at $AFxx stays RAM */
    for (i = 0; i < 2048; ++i) *(u8 *)(0xF000 + i) = *(u8 *)(src + i);
    POKE(0x01, old);
    __asm__("cli");
}

void font_ck(void) { POKE(0xD018, 0x8A); }   /* screen $E000, ck.fnt $E800 */
void font_rom(void) { POKE(0xD018, 0x8C); }  /* screen $E000, ROM font copy $F000 */

/* read RAM under the KERNAL ROM (the screen lives there) */
void hiread(void *dst, const void *src, u16 n)
{
    u8 old = PEEK(0x01);
    __asm__("sei");
    POKE(0x01, (old & 0xF8) | 0x05);   /* KERNAL out, I/O still in */
    memcpy(dst, src, n);
    POKE(0x01, old);
    __asm__("cli");
}

void copy_rom_font(void) { copy_rom_font_from(0xD800); }   /* the lowercase set */
