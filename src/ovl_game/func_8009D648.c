/** Script_ResetThreads @ 0x8009D648 (GAME.OVL) [confirmed]
 * Sets the counter 8011d594 to zero and memsets 0xe40 bytes (24 threads of 0x98) of the pool 8011c710.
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

M2C_UNK memset_80042F00(s32, M2C_UNK, M2C_UNK);     /* extern */
extern s32 D_80116144;
extern s8 D_8011D594;

void Script_ResetThreads(void) {
    D_8011D594 = 0;
    memset_80042F00(D_80116144, 0, 0xE40);
}
