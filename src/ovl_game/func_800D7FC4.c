#include "common.h"
/** Trail_Clear @ 0x800D7FC4 (GAME.OVL) [confirmed]
 * Zeroes +0 (reservation from Trail_AllocUnowned), +0x28 (flag) and +0x18 (length) of the trail, which
 * Trail_DrawAll then skips; only caller EnergyBarrier_Update (800dd260).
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

void Trail_Clear(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x18) = 0;
}
