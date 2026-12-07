/** Ship_ScaleByModelShift @ 0x80083E50 (GAME.OVL) [confirmed]
 * Scales the vector by 2^(ship+0xd): shift left if positive, right if negative
 */
#include "common.h"

void Ship_ScaleByModelShift(void *ship, s32 *vec) {
    s32 shift = *(s8 *)((u8 *)ship + 0xD);
    s32 amount = __builtin_abs(shift);

    if (shift < 0) {
        vec[0] >>= amount; vec[1] >>= amount; vec[2] >>= amount;
    } else {
        vec[0] <<= amount; vec[1] <<= amount; vec[2] <<= amount;
    }
}
