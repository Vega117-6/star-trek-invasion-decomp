/** MoveImage @ 0x80011704 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
typedef struct { char pad[8]; int (*f8)(); char pad2[0xC]; int f18; } GPUFN_;
extern char D_8001021C[];
extern GPUFN_ *D_80013F94;
extern unsigned long D_8001404C[], D_80014050[], D_80014054[];
extern void checkRECT(char *, RECT_ *);
int MoveImage(RECT_ *rect, int x, int y)
{
    checkRECT(D_8001021C, rect);
    if (rect->w == 0 || rect->h == 0) return -1;
    D_8001404C[0] = *(unsigned long *)&rect->x;
    D_80014050[0] = (y << 16) | (x & 0xffff);
    D_80014054[0] = *(unsigned long *)&rect->w;
    return D_80013F94->f8(D_80013F94->f18, D_8001404C - 2, 0x14, 0);
}
