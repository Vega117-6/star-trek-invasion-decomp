/** Script_Op_Eq @ 0x8009D8CC (GAME.OVL) [confirmed]
 * Opcode 2 (table 0x80116150): replaces the top two values of stack 0x8011d558 with (a == b).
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

extern void *D_8011D558;

s32 Script_Op_Eq(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = D_8011D558;
    temp_v0 = M2C_FIELD(temp_a0, s32 *, -8);
    temp_a1 = M2C_FIELD(temp_a0, s32 *, -4);
    D_8011D558 = temp_a0 - 4;
    M2C_FIELD(temp_a0, s32 *, -8) = (s32) (temp_v0 == temp_a1);
    return arg2;
}
