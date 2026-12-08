#include "common.h"
/** ClearImage2 @ 0x800115A0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { char pad[8]; int (*f8)(); int fC; } GPUFN_;
extern char D_800101F8[];
extern GPUFN_ *D_80013F94;
extern void checkRECT(char *, RECT_ *);
int ClearImage2(RECT_ *rect, unsigned char r, unsigned char g, unsigned char b)
{
    checkRECT(D_800101F8, rect);
    return D_80013F94->f8(D_80013F94->fC, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}
