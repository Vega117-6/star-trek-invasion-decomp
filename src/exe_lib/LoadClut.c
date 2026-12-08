#include "common.h"
/** LoadClut @ 0x800103F0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
extern int LoadImage(RECT_ *, unsigned long *);
extern unsigned short GetClut(int, int);
unsigned short LoadClut(unsigned long *clut, int x, int y)
{
    RECT_ rect;
    rect.x = x; rect.y = y; rect.w = 256; rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}
