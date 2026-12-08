#include "common.h"
/** Fx_SpawnDebrisPieces @ 0x8010CCB8 (GAME.OVL) [confirmed]
 * Param (obj, N, pos*, scale). N times: direction toward player 0x80115ED4 (player pos - pos), reduced >>2 until
 * <= 0x2000, normalized, + noise Rand(-3000,3000) per axis, * Rand(10,0x20) >> 5, and Fx_SpawnDebrisPiece.
 * Callers: Fx_SpawnShipExplosion, Fx_SpawnExplosionAt, Fx_SpawnRandomExplosionNear, Model_DrawNode,
 * Player_UpdateDeathSequence. The rain of pieces is thus launched toward the player.
 */

typedef struct Ship { u8 pad[0x14]; s32 x; s32 y; s32 z; } Ship;
typedef struct { s32 vx, vy, vz; } Vec3;
extern Ship *g_PlayerShips;
void Math_NormalizeVector(Vec3 *a, Vec3 *b);
s32 Math_RandRange(s32 a, s32 b);
void Fx_SpawnDebrisPiece(s32 a, Vec3 *v, s32 *pos, s32 c);

void Fx_SpawnDebrisPieces(s32 arg0, s16 count, s32 *pos, s16 arg3) {
    Vec3 v;
    s16 i;
    s16 r;

    for (i = 0; i < count; i++) {
        v.vx = g_PlayerShips->x - pos[0];
        v.vy = g_PlayerShips->y - pos[1];
        v.vz = g_PlayerShips->z - pos[2];
        while ((__builtin_abs(v.vx) | __builtin_abs(v.vy) | __builtin_abs(v.vz)) > 0x2000) {
            v.vx >>= 2;
            v.vy >>= 2;
            v.vz >>= 2;
        }
        Math_NormalizeVector(&v, &v);
        v.vx += Math_RandRange(-3000, 3000);
        v.vy += Math_RandRange(-3000, 3000);
        v.vz += Math_RandRange(-3000, 3000);
        r = Math_RandRange(10, 32);
        v.vx = (v.vx * r) >> 5;
        v.vy = (v.vy * r) >> 5;
        v.vz = (v.vz * r) >> 5;
        Fx_SpawnDebrisPiece(arg0, &v, pos, arg3);
    }
}
