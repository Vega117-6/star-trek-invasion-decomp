#include "common.h"
/** Math_LowestSetBit @ 0x8007C9C8 (GAME.OVL) [confirmed]
 * Returns the index of the first set bit (0..31) scanning param_1 >> 1
 */

s32 Math_LowestSetBit(u32 x) {
    s32 i;
    s32 n;
    n = 0;
    for (i = 0; i < 32; i++) {
        if (x & 1) {
            return n;
        }
        x >>= 1;
        n++;
    }
    return 0;
}
