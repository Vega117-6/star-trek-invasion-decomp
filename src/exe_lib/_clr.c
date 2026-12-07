/** _clr @ 0x80012BEC (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
extern short D_80013FA0, D_80013FA2;
extern volatile unsigned long *D_80014070;
extern unsigned long D_800140C0[], D_800140E4[];
extern int _param(int);
extern int _cwc(unsigned long *);
int _clr(RECT_ *rect, unsigned long color)
{
    rect->w = rect->w < 0 ? 0 : (rect->w > D_80013FA0 - 1 ? D_80013FA0 - 1 : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_80013FA2 - 1 ? D_80013FA2 - 1 : rect->h);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        D_800140C0[0] = ((unsigned long)D_800140E4 & 0xFFFFFF) | 0x08000000;
        D_800140C0[1] = 0xE3000000;
        D_800140C0[2] = 0xE4FFFFFF;
        D_800140C0[3] = 0xE5000000;
        D_800140C0[4] = 0xE6000000;
        D_800140C0[5] = (*D_80014070 & 0x7FF) | 0xE1000000 | ((color >> 31) << 10);
        D_800140C0[6] = (color & 0xFFFFFF) | 0x60000000;
        D_800140C0[7] = *(unsigned long *)&rect->x;
        D_800140C0[8] = *(unsigned long *)&rect->w;
        D_800140E4[0] = 0x3FFFFFF;
        D_800140C0[10] = _param(3) | 0xE3000000;
        D_800140C0[11] = _param(4) | 0xE4000000;
        D_800140C0[12] = _param(5) | 0xE5000000;
    } else {
        D_800140C0[0] = 0x5FFFFFF;
        D_800140C0[1] = 0xE6000000;
        D_800140C0[2] = (*D_80014070 & 0x7FF) | 0xE1000000 | ((color >> 31) << 10);
        D_800140C0[3] = (color & 0xFFFFFF) | 0x02000000;
        D_800140C0[4] = *(unsigned long *)&rect->x;
        D_800140C0[5] = *(unsigned long *)&rect->w;
    }
    _cwc(D_800140C0);
    return 0;
}
