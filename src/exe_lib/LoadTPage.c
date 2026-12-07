/** LoadTPage @ 0x80010304 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
extern void LoadImage(RECT_ *, unsigned long *);
extern unsigned short GetTPage(int, int, int, int);
unsigned short LoadTPage(unsigned long *pix, int tp, int abr, int x, int y, int w, int h)
{
    RECT_ rect;
    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0: rect.w = w / 4; break;
    case 1: rect.w = w / 2; break;
    case 2: rect.w = w; break;
    }
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}
