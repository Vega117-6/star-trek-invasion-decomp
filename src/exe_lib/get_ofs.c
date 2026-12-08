#include "common.h"
/** get_ofs @ 0x80012974 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern unsigned char D_80013F9C[];
unsigned long get_ofs(int x, int y)
{
    if (D_80013F9C[0] == 1 || D_80013F9C[0] == 2)
        return 0xe5000000 | ((y & 0xfff) << 12) | (x & 0xfff);
    else
        return 0xe5000000 | ((y & 0x7ff) << 11) | (x & 0x7ff);
}
