/** Script_Op_NotInComposite @ 0x8009EBF8 (GAME.OVL) [confirmed]
 * Opcode 70: negation of Mission_IsInComposite(b, a, 0xff).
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

s32 Mission_IsInComposite(s32, s32, M2C_UNK);       /* extern */
extern void *D_8011D558;

s32 Script_Op_NotInComposite(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(D_8011D558, s32 *, -8) = (s32) ((Mission_IsInComposite(M2C_FIELD(D_8011D558, s32 *, -4), M2C_FIELD(D_8011D558, s32 *, -8), 0xFF) & 0xFF) == 0);
    D_8011D558 -= 4;
    return arg2;
}
