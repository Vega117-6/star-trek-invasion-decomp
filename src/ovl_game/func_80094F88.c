#include "common.h"
/** Beam_FireBetweenShips @ 0x80094F88 (GAME.OVL) [confirmed]
 * Converts the two local points with the ship's scale shift (+0xD); in turret mode (8011E164!=0) and for a
 * target with flag 0x20000 adds random spread (+-0x403 on the axes of matrix +0x10C, 0x7D>>8 forward) and calls
 * Beam_FireAtTarget 800EC9A4; callers Ai_FireBeamAtTarget, Ai_UpdateBeamBarrage, Fx_DrawRift.
 */

typedef struct Ship {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[0x10C - 0xE];
    s16 m[3][3];
} Ship;

extern void Beam_FireAtTarget(void *, s32 *, void *, s32 *, s32, s32, s32, s32);
extern s32 g_RandomSeed;
extern s16 g_TurretMode;

void Beam_FireBetweenShips(Ship *a0, Ship *a1, s32 *a2, s32 *a3, s32 e4, s32 e5, s32 e6, s32 e7, s32 e8) {
    s32 src[3];
    s32 dst[3];
    s32 r;
    s32 s;
    s32 t;

    if (a0->shift > 0) {
        src[0] = a2[0] >> a0->shift;
        src[1] = a2[1] >> a0->shift;
        src[2] = a2[2] >> a0->shift;
    } else {
        src[0] = a2[0] << -a0->shift;
        src[1] = a2[1] << -a0->shift;
        src[2] = a2[2] << -a0->shift;
    }
    if (a1->shift > 0) {
        dst[0] = a3[0] >> a1->shift;
        dst[1] = a3[1] >> a1->shift;
        dst[2] = a3[2] >> a1->shift;
    } else {
        dst[0] = a3[0] << -a1->shift;
        dst[1] = a3[1] << -a1->shift;
        dst[2] = a3[2] << -a1->shift;
    }
    if (g_TurretMode != 0 && (*(s32 *)((u8 *)a1 + 0xFC) & 0x20000)) {
        s32 d0 = dst[0];
        s32 d1 = dst[1];
        s32 d2 = dst[2];
        s32 seed = g_RandomSeed;
        d0 += (a0->m[0][1] * 125) >> 8;
        dst[0] = d0;
        d1 += (a0->m[1][1] * 125) >> 8;
        dst[1] = d1;
        d2 += (a0->m[2][1] * 125) >> 8;
        dst[2] = d2;
        r = (-seed >> 3) ^ (seed << 5);
        t = (r & 0x7FF) - 0x403;
        d0 += (a0->m[0][0] * t) >> 12;
        dst[0] = d0;
        d1 += (a0->m[1][0] * t) >> 12;
        dst[1] = d1;
        d2 += (a0->m[2][0] * t) >> 12;
        dst[2] = d2;
        s = (-r >> 3) ^ (r << 5);
        t = (s & 0x7FF) - 0x403;
        d0 += (a0->m[0][2] * t) >> 12;
        dst[0] = d0;
        d1 += (a0->m[1][2] * t) >> 12;
        dst[1] = d1;
        d2 += (a0->m[2][2] * t) >> 12;
        dst[2] = d2;
        *(volatile s32 *)&g_RandomSeed = r;
        *(volatile s32 *)&g_RandomSeed = s;
    }
    Beam_FireAtTarget(a0, src, a1, dst, e4 + 0x10, e6, e7, e8);
}
