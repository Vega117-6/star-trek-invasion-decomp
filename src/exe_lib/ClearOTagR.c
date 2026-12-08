#include "common.h"
/** ClearOTagR @ 0x80011880 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { char pad[0x2C]; unsigned long *(*clr)(unsigned long *, int); } GPUFN_;
extern char D_80010240[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9E;
extern unsigned long D_80014058[];
unsigned long *ClearOTagR(unsigned long *ot, int n)
{
    if (D_80013F9E >= 2) D_80013F98(D_80010240, ot, n);
    D_80013F94->clr(ot, n);
    *ot = (unsigned long)D_80014058 & 0xffffff;
    return ot;
}
