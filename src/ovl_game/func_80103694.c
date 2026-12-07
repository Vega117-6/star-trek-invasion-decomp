/** BorgTube_InitElementMotion @ 0x80103694 (GAME.OVL) [confirmed]
 * Saves node (+0x24) offset relative to the part origin (Obj_GetPartOriginWorld, Vec3_Sub into +0x10), position
 * in +0, random duration from *(params) in +0x20; callers InitSphereMotion and UpdateDrone state 0
 */
#include "common.h"

extern s32 g_RandomSeed;
typedef struct { s32 a, b, c, d; } Q4;
s32 Obj_GetPartOriginWorld(s32, s32, void *);
s32 Vec3_Sub(void *, void *, void *);
void BorgTube_InitElementMotion(u8 *dst, u8 *src, u8 *q, s32 *arg3, s32 arg4) {
    s32 vec[3];
    s32 temp_v0, seed, range, t, a;
    u8 c;
    void *rangeInfo;

    *(s32 *)(dst + 0x24) = *(s32 *)(src + 0x58);
    c = arg4;
    Obj_GetPartOriginWorld(arg3[0], *(s32 *)(src + 0x58), vec);
    Vec3_Sub(dst + 0x10, q + 0x14, vec);
    *(Q4 *)dst = *(Q4 *)(q + 0x14);
    rangeInfo = *(void **)(src + 0x68);
    seed = g_RandomSeed;
    range = *(s16 *)rangeInfo;
    temp_v0 = ((s32)-seed >> 3) ^ (seed << 5);
    g_RandomSeed = temp_v0;
    *(u8 *)(dst + 0x22) = c;
    *(u8 *)(dst + 0x23) = c;
    *(s8 *)(dst + 0x28) = 1;
    *(s16 *)(dst + 0x20) = (s16)(range + (((temp_v0 & 0x7FFFFFFF) % range) >> 1));
}
