/** get_mode @ 0x80012784 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern unsigned char D_80013F9C;
unsigned long get_mode(int dfe, int dtd, int tpage)
{
    if (D_80013F9C == 1 || D_80013F9C == 2)
        return (dtd ? 0xe1000800 : 0xe1000000) | (dfe ? 0x1000 : 0) | (tpage & 0x27ff);
    else
        return (dtd ? 0xe1000200 : 0xe1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9ff);
}
