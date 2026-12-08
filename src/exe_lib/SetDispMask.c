#include "common.h"
/** SetDispMask @ 0x800112DC (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { char pad[0x10]; int (*f10)(); } GPUFN_;
extern char D_800101AC[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9E[];
extern void memset(unsigned char *, int, int);
void SetDispMask(int mask)
{
    if (D_80013F9E[0] >= 2) D_80013F98(D_800101AC, mask);
    if (mask == 0) memset(D_80013F9E + 0x6A, -1, 0x14);
    D_80013F94->f10(mask ? 0x03000000 : 0x03000001);
}
