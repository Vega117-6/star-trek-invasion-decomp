/** StFreeRing @ 0x800475E0 (SLUS_009.24) [confirmed]
 * frees the ring slots from the given address (state 4 to 0), returns 0 if freed
 */
#include "common.h"

extern u32 *D_80069B20;
extern s32 D_80069B24;
extern s32 D_80069B0C;

s32 StFreeRing(u32 *base)
{
    s32 i;
    s32 k;
    s16 *h;
    u16 n;
    s16 *p;

    k = (base - (D_80069B20 + D_80069B24 * 8)) / 504;
    h = (s16 *)(D_80069B20 + k * 8);
    n = h[3];
    if (h[0] != 4) {
        return 1;
    }
    i = 0;
    if ((s16)n > 0) {
        do {
            p = (s16 *)(D_80069B20 + (i + k) * 8); *p = 0;
            i++;
        } while (i < (s16)n);
    }
    D_80069B0C = i + k;
    return 0;
}
