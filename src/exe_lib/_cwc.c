/** _cwc @ 0x80013394 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern volatile unsigned long *D_80014070, *D_80014074, *D_80014078, *D_8001407C;
void _cwc(unsigned long addr)
{
    *D_80014070 = 0x04000002;
    *D_80014074 = addr;
    *D_80014078 = 0;
    *D_8001407C = 0x01000401;
}
