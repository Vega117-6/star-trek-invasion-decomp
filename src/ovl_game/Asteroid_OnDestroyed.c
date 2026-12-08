#include "common.h"
/** Asteroid_OnDestroyed @ 0x800C5C38 (GAME.OVL) [confirmed]
 * Installed in +0x50 by Asteroid_SetupLargeAsteroid: Fx_SpawnSparkBurst(200,0x40), Fx_SpawnShipBreakup, 6
 * fragments with Asteroid_SpawnFragments(300,0x3C,0x129) and destructor +0x4C.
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

M2C_UNK Asteroid_SpawnFragments(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Fx_SpawnModelBreakup(s32, void *, s16, s8, void *, s32); /* extern */
M2C_UNK Fx_SpawnSparkBurst(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */

void Asteroid_OnDestroyed(void *arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x14;
    Fx_SpawnSparkBurst(temp_s1, 0xC8, 0x40, 0x808080, 0xF);
    Fx_SpawnModelBreakup(temp_s1, arg0 + 0x10C, M2C_FIELD(arg0, s16 *, 0x160), M2C_FIELD(arg0, s8 *, 0xD), arg0, temp_s1);
    Asteroid_SpawnFragments(temp_s1, 6, 0x12C, 0x3C, 0x129);
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
