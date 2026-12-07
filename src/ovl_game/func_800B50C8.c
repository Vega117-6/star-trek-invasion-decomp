/** Math_Sign @ 0x800B50C8 (GAME.OVL) [confirmed]
 * Returns 1 if argument positive, -1 if negative, 0 if zero (param >> 31); called by Player_UpdateManeuver.
 */
#include "common.h"

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 Math_Sign(s32 arg0) {
    s32 var_v0;

    var_v0 = 1;
    if (arg0 <= 0) {
        var_v0 = arg0 >> 0x1F;
    }
    return var_v0;
}
