/** Math_ApproachZero @ 0x80029690 (SLUS_009.24) [confirmed]
 * reduces the value param_2 towards zero (subtracts sign*step) and returns 0 if the sign would change.
 */
#include "common.h"

s32 Math_ApproachZero(s32 v, s32 step) {
    s32 s;
    s32 t;
    if (v < 0) {
        s = -1;
    } else {
        s = v != 0;
    }
    v += s * -step;
    if (v < 0) {
        t = -1;
    } else {
        t = v != 0;
    }
    if (s == t) {
        return v;
    }
    return 0;
}
