/** _version @ 0x80013E44 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern volatile unsigned long *D_8001406C;
extern volatile unsigned long *D_80014070;
int _version(int mode)
{
    *D_80014070 = 0x10000007;
    if ((*D_8001406C & 0xffffff) != 2) {
        *D_8001406C = (*D_80014070 & 0x3fff) | 0xe1001000;
        *D_8001406C;
        if (!(*D_80014070 & 0x1000))
            return 0;
        if (!(mode & 8))
            return 1;
        *D_80014070 = 0x20000504;
        return 2;
    }
    if (!(mode & 8))
        return 3;
    *D_80014070 = 0x09000001;
    return 4;
}
