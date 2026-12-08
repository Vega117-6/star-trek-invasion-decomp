#include "common.h"
/** Ship_UnscaleByModelShift @ 0x80083EB0 (GAME.OVL) [confirmed]
 * Inverse of Ship_ScaleByModelShift: shift right if ship+0xd is positive, left if negative
 */

void Ship_UnscaleByModelShift(void *ship, s32 *vec) {
    s32 shift = *(s8 *)((u8 *)ship + 0xD);
    s32 amount = __builtin_abs(shift);

    if (shift < 0) {
        vec[0] <<= amount; vec[1] <<= amount; vec[2] <<= amount;
    } else {
        vec[0] >>= amount; vec[1] >>= amount; vec[2] >>= amount;
    }
}
