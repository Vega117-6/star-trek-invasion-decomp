#include "common.h"
/** ClearOTag @ 0x800117C8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { unsigned addr: 24; unsigned len: 8; } P_TAG_;
extern char D_80010228[];
extern int (*D_80013F98)();
extern unsigned char D_80013F9E;
extern unsigned long D_80014058[];
unsigned long *ClearOTag(unsigned long *ot, int n)
{
    if (D_80013F9E >= 2) D_80013F98(D_80010228, ot, n);
    while (--n) {
        ((P_TAG_ *)ot)->len = 0;
        ((P_TAG_ *)ot)->addr = (unsigned long)(ot + 1);
        ot++;
    }
    *ot = (unsigned long)D_80014058 & 0xffffff;
    return ot;
}
