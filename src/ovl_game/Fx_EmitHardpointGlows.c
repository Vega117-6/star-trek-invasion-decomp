#include "common.h"
/** Fx_EmitHardpointGlows @ 0x80113438 (GAME.OVL) [confirmed]
 * Param (ship, group/index param_2, base size). Sole caller Ai_UpdateCloakAttack (0x80112E5C, 0x80112F38).
 * Direction = -2 * ship Z axis of the matrix (short +0x110, +0x116, +0x11C), color = Rand(0xAA,0xFF), size +=
 * xorshift & 0x7FF. For points N = 0..3 of type 9 (Ship_GetNthHardpointOfType(ship, param_2, 9, ...)): world
 * position with Ship_LocalToWorldScaled, + direction, and Fx_AddHardpointGlow(pos, dir, color, size). What point
 * type 9 is is not verified (elsewhere: fighter launch points).
 */

typedef struct { s32 x, y, z; } Vec3;

extern s32 D_8005695C;
s32 Math_RandRange(s32 lo, s32 hi);
void Ship_GetNthHardpointOfType(void *ship, s32 a1, s32 type, Vec3 *out, s32 n, s32 z);
void Ship_LocalToWorldScaled(void *ship, Vec3 *in, Vec3 *out, s32 z);
void Vec3_AddInPlace(Vec3 *a, Vec3 *b);
void Fx_AddHardpointGlow(Vec3 *pos, Vec3 *vel, s32 a, s32 b);

void Fx_EmitHardpointGlows(u8 *ship, s32 arg1, s32 arg2) {
    Vec3 pos;
    Vec3 vel;
    s32 bright;
    s32 seed;

    vel.x = -(*(s16 *)(ship + 0x110) * 2);
    vel.y = -(*(s16 *)(ship + 0x116) * 2);
    vel.z = -(*(s16 *)(ship + 0x11C) * 2);
    bright = Math_RandRange(0xAA, 0xFF);
    seed = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
    D_8005695C = seed;
    arg2 += seed & 0x7FF;
    Ship_GetNthHardpointOfType(ship, arg1, 9, &pos, 0, 0);
    Ship_LocalToWorldScaled(ship, &pos, &pos, 0);
    Vec3_AddInPlace(&pos, &vel);
    Fx_AddHardpointGlow(&pos, &vel, bright, arg2);
    Ship_GetNthHardpointOfType(ship, arg1, 9, &pos, 1, 0);
    Ship_LocalToWorldScaled(ship, &pos, &pos, 0);
    Vec3_AddInPlace(&pos, &vel);
    Fx_AddHardpointGlow(&pos, &vel, bright, arg2);
    Ship_GetNthHardpointOfType(ship, arg1, 9, &pos, 2, 0);
    Ship_LocalToWorldScaled(ship, &pos, &pos, 0);
    Vec3_AddInPlace(&pos, &vel);
    Fx_AddHardpointGlow(&pos, &vel, bright, arg2);
    Ship_GetNthHardpointOfType(ship, arg1, 9, &pos, 3, 0);
    Ship_LocalToWorldScaled(ship, &pos, &pos, 0);
    Vec3_AddInPlace(&pos, &vel);
    Fx_AddHardpointGlow(&pos, &vel, bright, arg2);
}
