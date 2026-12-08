#include "common.h"
/** Script_Op_JumpIfFalse @ 0x8009E36C (GAME.OVL) [confirmed]
 * Opcodes 35 and 36: if the top of the stack is 0 jumps by a relative big-endian s16, otherwise skips the
 * operand; pops one value.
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

s32 Script_Op_JumpIfFalse(void **arg0, s32 arg1, s32 arg2) {
    void *temp_v0;
    void *var_v0;

    if (M2C_FIELD(D_8011D558, s32 *, -4) == 0) {
        temp_v0 = *arg0;
        var_v0 = temp_v0 + ((M2C_FIELD(temp_v0, u8 *, 0) << 8) | M2C_FIELD(temp_v0, u8 *, 1));
    } else {
        var_v0 = *arg0 + 2;
    }
    *arg0 = var_v0;
    D_8011D558 -= 4;
    return arg2;
}
