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

s32 func_800194F0(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    var_v0 = var_a1 < var_a0;
    if (var_a1 < 0) {
        var_a1 = -var_a1;
        var_v0 = var_a1 < var_a0;
    }
    var_a2 = var_a1;
    if (var_v0 == 0) {
        var_a2 = var_a0;
        var_a0 = var_a1;
    }
    return (s32) ((var_a0 * 0x10) + (var_a2 * 5)) >> 4;
}
