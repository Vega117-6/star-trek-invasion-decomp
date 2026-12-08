#include "common.h"
/** Math_IntPow @ 0x800B5690 (GAME.OVL) [confirmed]
 * Loop multiplying 1 by param_2 param_1 times: integer power.
 */

s32 Math_IntPow(s32 n, s32 base) {
    s32 unused[1];
    s32 r;
    s32 i;
    r = 1;
    for (i = 0; i < n; i++) {
        r *= base;
    }
    return r;
}
