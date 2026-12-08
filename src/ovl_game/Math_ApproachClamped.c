#include "common.h"
/** Math_ApproachClamped @ 0x80079FD8 (GAME.OVL) [confirmed]
 * Moves param_1 toward param_2 by |param_3| without overshooting (the step sign is ignored, step 0 = unchanged);
 * not a signed step as previously written; used by Player_UpdateFlight, Player_UpdateLockMode,
 * Fx_DrawShipSquash, Fx_UpdateShockwave.
 */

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

s32 Math_ApproachClamped(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_a0;
    s32 var_v0;

    var_a0 = arg0;
    if (arg2 < 0) {
        if (arg1 < var_a0) {
            var_a0 += arg2;
            goto block_10;
        }
        if (var_a0 < arg1) {
            var_a0 -= arg2;
            var_v0 = arg1 < var_a0;
            goto block_11;
        }
    } else if (arg2 > 0) {
        if (var_a0 < arg1) {
            var_a0 += arg2;
            var_v0 = arg1 < var_a0;
            goto block_11;
        }
        if (arg1 < var_a0) {
            var_a0 -= arg2;
block_10:
            var_v0 = var_a0 < arg1;
block_11:
            if (var_v0 != 0) {
                var_a0 = arg1;
            }
        }
    }
    return var_a0;
}
