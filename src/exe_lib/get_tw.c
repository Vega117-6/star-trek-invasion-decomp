/** get_tw @ 0x800129B8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
unsigned long get_tw(RECT_ *tw)
{
    unsigned long pat[4];
    if (tw) {
        pat[0] = (tw->x & 0xff) >> 3;
        pat[2] = (-tw->w & 0xff) >> 3;
        pat[1] = (tw->y & 0xff) >> 3;
        pat[3] = (-tw->h & 0xff) >> 3;
        return 0xe2000000 | (pat[1] << 15) | (pat[0] << 10) | (pat[3] << 5) | pat[2];
    }
    return 0;
}
