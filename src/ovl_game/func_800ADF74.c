/** Fx_ShutdownSparkPool @ 0x800ADF74 (GAME.OVL) [confirmed]
 * Verified: only Mem_Free(0x8011D61C); called by Game_Main at shutdown.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_8011D61C;

void Fx_ShutdownSparkPool(void) {
    Mem_Free(D_8011D61C);
}
