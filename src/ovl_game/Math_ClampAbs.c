#include "common.h"
/** Math_ClampAbs @ 0x8007E3D8 (GAME.OVL) [confirmed]
 * Returns param_1 clamped to ±param_2, keeping the sign
 */

s32 Math_ClampAbs(s32 v, s32 lim) {
    if (lim < __builtin_abs(v)) {
        if (v > 0) {
            return lim;
        }
        return -lim;
    }
    return v;
}
