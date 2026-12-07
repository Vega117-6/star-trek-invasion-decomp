/** LoadClut2 @ 0x80010458 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
extern int LoadImage(RECT_ *, unsigned long *);
extern unsigned short GetClut(int, int);
unsigned short LoadClut2(unsigned long *clut, int x, int y)
{
    RECT_ rect;
    rect.x = x; rect.y = y; rect.w = 16; rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}
