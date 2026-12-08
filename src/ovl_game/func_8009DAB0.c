#include "common.h"
/** Script_Op_Assign @ 0x8009DAB0 (GAME.OVL) [confirmed]
 * Opcode 22: writes the top of the stack into the variable pointed to by 0x8011d57c (lvalue) and pops two
 * values.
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
extern s32 *D_8011D57C;

s32 Script_Op_Assign(s32 arg0, s32 arg1, s32 arg2) {
    *D_8011D57C = M2C_FIELD(D_8011D558, s32 *, -4);
    D_8011D558 -= 8;
    return arg2;
}
