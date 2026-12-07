/** Fx_SpawnHitDebris @ 0x8010E844 (GAME.OVL) [confirmed]
 * Param (ship, impact pos*). Sole caller Fx_TrySpawnHitDebris. Generates Rand(0,1) pieces (Fx_SpawnDebrisPiece
 * with scale -3, direction toward player 0x80115ED4 normalized + noise +-3000, halved) and 1 spark
 * (Fx_SpawnSpark, then position = impact, scale +0xFE = 0, velocity halved).
 */
#include "common.h"

typedef struct Ship { u8 pad[0x14]; s32 x; s32 y; s32 z; } Ship;
typedef struct Spark {
    u8 pad0[4];
    s32 px;
    s32 py;
    s32 pz;
    s32 v0;
    s32 v1;
    s32 v2;
    u8 pad1[0xE2];
    s16 timer;
} Spark;
extern Ship *D_80115ED4;
void Math_NormalizeVector(s32 *a, s32 *b);
s32 Math_RandRange(s32 a, s32 b);
void Fx_SpawnDebrisPiece(s32 *a, s32 *v, s32 *pos, s32 c);
Spark *Fx_SpawnSpark(s32 *a, s32 *v);

void Fx_SpawnHitDebris(s32 *obj, s32 *pos) {
    s32 v[3];
    s32 n;
    s32 i;
    Spark *sp;

    n = Math_RandRange(0, 1);
    for (i = 0; i < n; ) {
        v[0] = D_80115ED4->x - pos[0];
        v[1] = D_80115ED4->y - pos[1];
        v[2] = D_80115ED4->z - pos[2];
        Math_NormalizeVector(v, v);
        v[0] += Math_RandRange(-3000, 3000);
        v[1] += Math_RandRange(-3000, 3000);
        v[2] += Math_RandRange(-3000, 3000);
        i++;
        v[0] >>= 1; v[1] >>= 1; v[2] >>= 1;
        Fx_SpawnDebrisPiece(obj, v, pos, -3);
    }
    n = 1;
    i = 0;
    do {
        v[0] = D_80115ED4->x - obj[5];
        v[1] = D_80115ED4->y - obj[6];
        v[2] = D_80115ED4->z - obj[7];
        Math_NormalizeVector(v, v);
        v[0] += Math_RandRange(-3000, 3000);
        v[1] += Math_RandRange(-3000, 3000);
        v[2] += Math_RandRange(-3000, 3000);
        sp = Fx_SpawnSpark(obj, v);
        sp->px = pos[0];
        sp->py = pos[1];
        sp->pz = pos[2];
        sp->timer = 0;
        sp->v0 >>= 1;
        sp->v1 >>= 1;
        sp->v2 >>= 1;
        i++;
    } while (i < n);
}
