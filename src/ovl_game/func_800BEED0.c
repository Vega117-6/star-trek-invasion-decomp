/** Ai_TryFireAtTarget @ 0x800BEED0 (GAME.OVL) [confirmed]
 * Read: filters (ship hidden +0xFC&0x10, suspended ext+0x168, obj+0x100&0x10000, minimum distance 5 frames from
 * ext+0x90), then if 8011B408 < range and |8011B40C|,|8011B410| < 0xA0 rolls Math_RandRange(0,1000) <
 * probability (scaled by difficulty 8005BD5A: x0.40 easy, x1.35 hard, only for ships with side +0xFC&0x4000 and
 * prob < 800), random dispersion of the matrix and Ai_FireAtSmallTarget / Ai_FireAtLargeTarget (for
 * type.category 0) or, for capitals, Ai_FireBeamAtTarget. Updates ext+0x90.
 */
#include "common.h"

s32 Ai_FireAtLargeTarget(void *, void *, void *, void *, void *);
s32 Ai_FireAtSmallTarget(void *, void *, void *, void *, void *);
s32 Ai_FireBeamAtTarget(void *, s32);
void Math_CopyMatrixRot(void *, void *);
s32 Math_RandRange(s32, s32);

extern s16 D_8011DAF6;
extern s16 D_8011DAF0;
extern s16 D_80058DCE;
extern s32 g_FrameCounter;
extern s16 D_8005BD5A;
extern s32 g_BearingDistance;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern s32 g_PlayerShips;
extern s32 D_80115ED8;
extern s32 g_RandomSeed;
extern u8 *g_ShipTypes;
extern u8 *D_8011D8B0;

typedef struct AiShip { u8 pad[0xFC]; s32 flags; } AiShip;

void Ai_TryFireAtTarget(u8 *ship, s32 maxDist, s32 chance, u8 *target) {
    u16 mat[16];
    u8 *ent;
    s32 flags;
    s32 v;
    s32 seed;
    s32 a;
    s32 b;
    s32 c;
    s32 px;
    s32 py;
    s32 pz;
    s16 type;
    u8 *shipType;
    u8 *other;

    if (D_8011DAF6 != 0 && D_8011DAF0 != 1) return;
    if (*(s32 *)(ship + 0x100) & 0x10000) return;
    flags = *(s32 *)(ship + 0xFC);
    if (flags & 0x10) return;
    ent = *(u8 **)ship;
    if (ent == 0) return;
    if (*(s32 *)(ent + 0x168) != 0) return;
    if (D_80058DCE != 0) {
        if (*(s32 *)(target + 0xFC) & 0x60000) return;
    }
    if (g_FrameCounter - *(s32 *)(ent + 0x90) < 5) return;
    if (flags & 0x4000) {
        if (chance < 0x320) {
            switch (D_8005BD5A) {
            case 0:
                chance = chance * 40 / 100;
                break;
            case 2:
                chance = chance * 135 / 100;
                break;
            }
        }
    }
    if (g_BearingDistance < maxDist) {
        v = g_BearingYaw;
        if (v < 0) v = -v;
        if (v < 0xA0) {
            v = g_BearingPitch;
            if (v < 0) v = -v;
            if (v < 0xA0) {
                if (target == (u8 *)g_PlayerShips || target == (u8 *)D_80115ED8) {
                    *(s32 *)(ship + 0x104) |= 0x80000000;
                }
                if (Math_RandRange(0, 1000) < chance) {
                    Math_CopyMatrixRot(ship + 0x10C, mat);
                    px = mat[2] - 0x40;
                    py = mat[5] - 0x40;
                    pz = mat[8] - 0x40;
                    seed = g_RandomSeed;
                    a = ((-seed) >> 3) ^ (seed << 5);
                    mat[2] = px + (a & 0x7F);
                    b = ((-a) >> 3) ^ (a << 5);
                    mat[5] = py + (b & 0x7F);
                    c = ((-b) >> 3) ^ (b << 5);
                    mat[8] = pz + (c & 0x7F);
                    *(volatile s32 *)&g_RandomSeed = a;
                    *(volatile s32 *)&g_RandomSeed = b;
                    *(volatile s32 *)&g_RandomSeed = c;
                    if (((AiShip *)ship)->flags & 0x100000) {
                        seed = ((-c) >> 3) ^ (c << 5);
                        *(volatile s32 *)&g_RandomSeed = seed;
                        if (seed & 1) {
                            Ai_FireBeamAtTarget(ship, *(s32 *)(*(u8 **)target + 0x50));
                        }
                    } else {
                        type = *(s16 *)(*(u8 **)ship + 0xC8);
                        shipType = g_ShipTypes + type * 0x44;
                        other = D_8011D8B0 + type * 12;
                        if (*(s16 *)(shipType + 0xA) == 0) {
                            if (*(s32 *)(target + 0xFC) & 0x100000) {
                                Ai_FireAtLargeTarget(ship, mat, target, shipType, other);
                            } else {
                                Ai_FireAtSmallTarget(ship, mat, target, shipType, other);
                            }
                        }
                    }
                    *(s32 *)(*(u8 **)ship + 0x90) = g_FrameCounter;
                }
                return;
            }
        }
    }
    *(s32 *)(ship + 0x104) &= 0x7FFFFFFF;
}
