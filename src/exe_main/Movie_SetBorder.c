#include "common.h"
/** Movie_SetBorder @ 0x80042A5C (SLUS_009.24) [confirmed]
 * Read: computes the coordinates of the 4 frame lines around the movie rectangle (x-1, y-1, x+width...) and
 * writes them into primitives +0x14; called by Movie_Draw.
 */

void Movie_SetBorder(u8 *arg0) {
    s16 *p;
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    p = *(s16 **)(arg0 + 0x14);
    x = *(u16 *)(arg0 + 0x4);
    y = *(u16 *)(arg0 + 0x6);
    w = *(u16 *)(arg0 + 0x8);
    h = *(u16 *)(arg0 + 0xA);

    p[4] = x - 1;
    p[5] = y - 1;
    p[6] = x + w;
    p[7] = y - 1;
    p += 8;
    p[4] = x - 1;
    p[5] = y + h;
    p[6] = x + w;
    p[7] = y + h;
    p += 8;
    p[4] = x - 1;
    p[5] = y - 1;
    p[6] = x - 1;
    p[7] = y + h;
    p += 8;
    p[4] = x + w;
    p[5] = y - 1;
    p[6] = x + w;
    p[7] = y + h;
}
