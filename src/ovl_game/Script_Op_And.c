#include "common.h"
/** Script_Op_And @ 0x8009DCF0 (GAME.OVL) [confirmed]
 * Opcode 31: logical and (a != 0 and b != 0).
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

extern void *D_8011D558;

s32 Script_Op_And(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_a0;
    void *temp_v1;

    temp_v1 = D_8011D558;
    var_a0 = 0;
    if (M2C_FIELD(temp_v1, s32 *, -8) != 0) {
        var_a0 = M2C_FIELD(temp_v1, s32 *, -4) != 0;
    }
    D_8011D558 = temp_v1 - 4;
    M2C_FIELD(temp_v1, s32 *, -8) = var_a0;
    return arg2;
}
