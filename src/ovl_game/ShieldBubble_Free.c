#include "common.h"
/** ShieldBubble_Free @ 0x800DA320 (GAME.OVL) [confirmed]
 * Mem_Free(g8011e0e8), one-line body; only caller Fx_FreeAll 800d6860, mirror of Init.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_8011E0E8;

void ShieldBubble_Free(void) {
    Mem_Free(D_8011E0E8);
}
