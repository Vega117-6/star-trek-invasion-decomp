#include "common.h"
/** Fx_FreeShockwaves @ 0x8010CF34 (GAME.OVL) [confirmed]
 * Sole caller Fx_FreeAll: Mem_Free(*0x8012097C).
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
extern s32 D_8012097C;

void Fx_FreeShockwaves(void) {
    Mem_Free(D_8012097C);
}
