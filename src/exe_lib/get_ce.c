#include "common.h"
/** get_ce @ 0x800128A8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
extern unsigned char D_80013F9C;
extern short D_80013FA0, D_80013FA2;
unsigned long get_ce(short x, short y)
{
    
    x = x < 0 ? 0 : (x > D_80013FA0 - 1 ? D_80013FA0 - 1 : x);
    y = y < 0 ? 0 : (y > D_80013FA2 - 1 ? D_80013FA2 - 1 : y);
    if (D_80013F9C == 1 || D_80013F9C == 2)
        return 0xe4000000 | ((y & 0xfff) << 12) | (x & 0xfff);
    return 0xe4000000 | ((y & 0x3ff) << 10) | (x & 0x3ff);
}
