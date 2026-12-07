/** Math_DistanceRefined @ 0x800B4E9C (GAME.OVL) [confirmed]
 * Math_ApproxDistance3 of the difference between two int vectors and, if < 38000, exact recalculation with
 * Math_Sqrt; callers Ship_UpdateWarpIn and Player_UpdateLockMode.
 */
#include "common.h"

s32 Math_ApproxDistance3(s32, s32, s32);
s32 Math_Sqrt(s32);

s32 Math_DistanceRefined(s32 *a, s32 *b) {
    s32 d;
    s32 dx, dy, dz;

    d = Math_ApproxDistance3(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
    if (d <= 0x946F) {
        dx = a[0] - b[0];
        dy = a[1] - b[1];
        dz = a[2] - b[2];
        d = Math_Sqrt(dx * dx + dy * dy + dz * dz);
    }
    return d;
}
