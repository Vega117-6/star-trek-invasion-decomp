#include "common.h"
/** DumpTPage @ 0x800106B4 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern int GetGraphType(void);
extern char D_80010000[];
extern int (*D_80013F98)(char *, ...);
void DumpTPage(unsigned short tpage)
{
    if (GetGraphType() == 1 || GetGraphType() == 2)
        D_80013F98(D_80010000, (tpage >> 9) & 3, (tpage >> 7) & 3, (tpage << 6) & 0x7c0, (tpage << 3) & 0x300);
    else
        D_80013F98(D_80010000, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7c0, ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
}
