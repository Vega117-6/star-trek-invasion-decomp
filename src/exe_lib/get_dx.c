#include "common.h"
/** get_dx @ 0x80012A3C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
extern unsigned char D_80013F9C;
extern unsigned char D_80013F9F;
int get_dx(RECT_ *disp)
{
    switch (D_80013F9C) {
    case 1:
        return D_80013F9F ? 1024 - disp->x - disp->w : disp->x;
    case 2:
        return D_80013F9F ? 1024 - disp->x - disp->w / 2 : disp->x / 2;
    default:
        return disp->x;
    }
}
