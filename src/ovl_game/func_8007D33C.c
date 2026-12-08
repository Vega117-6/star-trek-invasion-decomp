#include "common.h"
/** Player_CancelManeuvers @ 0x8007D33C (GAME.OVL) [confirmed]
 * RENAMED: zeroes active+value of the four maneuver slots (state+0xCC/+0xD0, +0xE0/+0xE4, +0xF4/+0xF8,
 * +0x108/+0x10C) and the angular speeds +0x6E/+0x78; these are not thrust; called by Collision_BounceOffHull,
 * Asteroid_CollideShip, Arena_HandleShipAtBoundary, Cutscene_Start, Versus_ResetPlayerShip.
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

extern M2C_UNK D_8005BDA8;

void Player_CancelManeuvers(s32 arg0) {
    void *temp_v0;

    temp_v0 = (arg0 * 0x1C0) + (u8 *)&D_8005BDA8;
    M2C_FIELD(temp_v0, s16 *, 0x6E) = 0;
    M2C_FIELD(temp_v0, s16 *, 0x78) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xCC) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xE0) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xF4) = 0;
    M2C_FIELD(temp_v0, s16 *, 0x108) = 0;
    M2C_FIELD(temp_v0, s16 *, 0x10C) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xF8) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xD0) = 0;
    M2C_FIELD(temp_v0, s16 *, 0xE4) = 0;
}
