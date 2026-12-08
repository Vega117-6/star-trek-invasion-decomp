#include "common.h"
/** _cwb @ 0x80013344 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern volatile unsigned long *D_8001406C, *D_80014070;
int _cwb(unsigned long *p, int n)
{
    int pad[1];
    *D_80014070 = 0x04000000;
    while (n--) *D_8001406C = *p++;
    return 0;
}
