#include "common.h"
/** Script_Op_PushGlobalVarRef @ 0x8009EA94 (GAME.OVL) [confirmed]
 * Opcode 64: like opcode 39 but also saves the address of the value in 0x8011d57c (lvalue for assignments).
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

extern s32 D_8011C294;
extern s32 *D_8011D558;
extern s32 D_8011D57C;

s32 Script_Op_PushGlobalVarRef(u8 **arg0, s32 arg1, s32 arg2) {
    s32 *temp_a1;
    u8 *temp_v1;
    void *temp_v1_2;

    temp_a1 = D_8011D558;
    D_8011D558 = temp_a1 + 1;
    temp_v1 = *arg0;
    *arg0 = temp_v1 + 1;
    temp_v1_2 = D_8011C294 + (*temp_v1 * 0xC);
    D_8011D57C = temp_v1_2 + 4;
    *temp_a1 = M2C_FIELD(temp_v1_2, s32 *, 4);
    return arg2;
}
