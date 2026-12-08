#include "common.h"
/** Ship_UpdateDelayedFlash @ 0x800896B8 (GAME.OVL) [confirmed]
 * Read: increments +0xb8, at value 0x1e Fx_SpawnWhiteFlash(pos +0x14,0x32) and calls +0x4C; installed by
 * Ship_ExplodeSimple.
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

M2C_UNK Fx_SpawnWhiteFlash(void *, M2C_UNK);        /* extern */

void Ship_UpdateDelayedFlash(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) + 1;
    M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
    if (temp_v0 == 0x1E) {
        Fx_SpawnWhiteFlash(arg0 + 0x14, 0x32);
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
    }
}
