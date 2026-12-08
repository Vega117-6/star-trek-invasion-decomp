#include "common.h"
/** Fx_GetNetVertexWeight @ 0x801014E4 (GAME.OVL) [confirmed]
 * For a grid index of the 8x8 grid returns 8 on the edge, otherwise 2*max(|4-x|,|4-y|).
 */

s32 Fx_GetNetVertexWeight(s32 index) {
    s32 tmp;
    s32 row;
    s32 col;
    s32 d1;
    s32 d2;

    tmp = index;
    if (index < 0) {
        tmp = index + 7;
    }
    col = tmp >> 3;
    row = col;
    col = index - (row * 8);
    if (row == 0) {
        d1 = 8;
    } else if (col == 0) {
        d1 = 8;
    } else if (row >= 7) {
        d1 = 8;
    } else if (col >= 7) {
        d1 = 8;
    } else {
        d1 = 4 - row;
        if (d1 < 0) {
            d1 = -d1;
        }
        d2 = __builtin_abs(4 - col);

        if (d1 < d2) {
            d1 = d2;
        }
        d1 *= 2;
    }
    return d1;
}
