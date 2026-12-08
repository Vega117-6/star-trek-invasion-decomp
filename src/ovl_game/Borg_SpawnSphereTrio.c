#include "common.h"
/** Borg_SpawnSphereTrio @ 0x80106688 (GAME.OVL) [confirmed]
 * If 801206C8<6 tries 8 positions around the core +0x5C8 (angle 0x100+0x200*k, vectors 8006CF48/58), picks the
 * one nearest to the player and creates 3 spheres with Borg_SpawnSphere (k, k+1, k-1).
 */

typedef struct { s32 x, y, z; } Vec3;
typedef struct { s32 x, y, z, w; } Vec4;
extern u16 D_801206C8[];
extern Vec4 D_8006CF48;
extern Vec4 D_8006CF58;
extern u8 *D_80117144;
extern u8 *g_PlayerShips;

extern void Math_SetIdentityMatrix(void *m);
extern void Math_RotateMatrixY(void *src, void *dst, s32 angle);
extern void ApplyMatrixLV(void *m, void *in, void *out);
extern void Math_AddVec3(void *a, void *b);
extern u32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Borg_SpawnSphere(void *pos, void *m);

void Borg_SpawnSphereTrio(void) {
    s32 m10[8];
    s32 m30[8];
    Vec4 a;
    Vec4 b;
    Vec4 pos;
    Vec4 diff;
    u32 bestDist;
    s32 best;
    s32 i;
    Vec4 *which;
    s32 d0;
    u32 u0, u1, d;

    best = 0;
    a = D_8006CF48;
    b = D_8006CF58;
    if ((s16)D_801206C8[0] < 6) {
        Math_SetIdentityMatrix(m10);
        bestDist = 0x80000000;
        for (i = 0; i < 8; i++) {
            Math_RotateMatrixY(m10, m30, i * 0x200 + 0x100);
            ApplyMatrixLV(m30, &a, &pos);
            Math_AddVec3(&pos, *(u8 **)(D_80117144 + 0x5C8) + 0x14);
            diff.x = *(s32 *)(g_PlayerShips + 0x14) - pos.x;
            diff.y = *(s32 *)(g_PlayerShips + 0x18) - pos.y;
            diff.z = *(s32 *)(g_PlayerShips + 0x1C) - pos.z;
            d = Math_ApproxDistance3(diff.x, diff.y, diff.z);
            if (d <= bestDist) {
                best = i;
                bestDist = d;
            }
        }
        if (diff.y < 0) {
            a.y = -a.y;
            b.y = -b.y;
        }
        d0 = *(s32 *)(g_PlayerShips + 0x18) - *(s32 *)(*(u8 **)(D_80117144 + 0x5C8) + 0x18);
        u0 = __builtin_abs(d0 - a.y);
        u1 = __builtin_abs(d0 - b.y);
        if (u1 < u0) which = &b; else which = &a;
        Math_RotateMatrixY(m10, m30, (best << 9) | 0x100);
        ApplyMatrixLV(m30, which, &pos);
        Math_AddVec3(&pos, *(u8 **)(D_80117144 + 0x5C8) + 0x14);
        Borg_SpawnSphere(&pos, m30);
        D_801206C8[0]++;
        u0 = best + 1;
        if (u0 == 8) u0 = i = 0;
        Math_RotateMatrixY(m10, m30, (u0 << 9) | 0x100);
        ApplyMatrixLV(m30, which, &pos);
        Math_AddVec3(&pos, *(u8 **)(D_80117144 + 0x5C8) + 0x14);
        Borg_SpawnSphere(&pos, m30);
        D_801206C8[0]++;
        u0 = best - 1;
        Math_RotateMatrixY(m10, m30, (u0 << 9) | 0x100);
        ApplyMatrixLV(m30, which, &pos);
        Math_AddVec3(&pos, *(u8 **)(D_80117144 + 0x5C8) + 0x14);
        Borg_SpawnSphere(&pos, m30);
        D_801206C8[0]++;
    }
}
