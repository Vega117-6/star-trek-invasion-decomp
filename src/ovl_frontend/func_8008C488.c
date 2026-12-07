/** Campaign_CountCompleted @ 0x8008C488 (FRONTEND.OVL) [confirmed]
 * Counts bits 0-29 of 0x8005BD6C (completed missions)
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

extern s32 D_8005BD6C;

s32 Campaign_CountCompleted(void) {
    s32 var_a0;
    s32 var_a1;
    s32 var_v1;

    var_a1 = 0;
    var_a0 = D_8005BD6C;
    var_v1 = 0x1D;
    do {
        if (var_a0 & 1) {
            var_a1 += 1;
        }
        var_v1 -= 1;
        var_a0 = var_a0 >> 1;
    } while (var_v1 >= 0);
    return var_a1;
}
