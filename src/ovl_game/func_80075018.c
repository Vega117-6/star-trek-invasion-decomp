#include "common.h"
/** Proj_OnImpactClass11 @ 0x80075018 (GAME.OVL) [confirmed]
 * +0x54 callback installed by Proj_FireClass11 (80075364); only action is
 * Fx_SpawnSpriteBurst(projectile+0x2C,3,0) on impact.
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

M2C_UNK Fx_SpawnSpriteBurst(s32, M2C_UNK, M2C_UNK); /* extern */

void Proj_OnImpactClass11(s32 arg0) {
    Fx_SpawnSpriteBurst(arg0 + 0x2C, 3, 0);
}
