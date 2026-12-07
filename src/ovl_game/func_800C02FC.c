/** Ai_UpdateAttackLargeShip @ 0x800C02FC (GAME.OVL) [confirmed]
 * States obj+0x166: 0 choose, 1 approach a hull point of the target at max speed (fire at 120000), 2 lateral
 * pass with a point at 62000-110000 (cross product), 3 wait 120-270 frames and repeat; if the target dies it
 * retargets (Ship_FindNearestEnemy filter 2 or Ai_TryRetargetFromOrder) or Ai_FinishOrder.
 */
#include "common.h"

extern s32 Ai_TryRetargetFromOrder(void *);
extern void *Ship_FindNearestEnemy(void *, s32);
extern void Ai_MoveShip(void *, s32);
extern void Ai_AssignLargeTarget(void *, void *);
extern void Ai_FinishOrder(void *);
extern s32 Ship_GetDistance(void *, void *);
extern s32 Math_RandRange(s32, s32);
extern void Ship_GetHullPointToward(void *, void *, void *, s32, s32);
extern void ApplyMatrixLV(void *, void *, s32 *);
extern void Ai_SteerTowards(void *, s32 *, s32, s32, s32);
extern void Ai_TryFireAtTarget(void *, s32, s32, void *);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void OuterProduct12(s32 *, s32 *, s32 *);
extern s32 rand(void);
extern s32 g_BearingDistance;
extern s32 g_BearingYaw;
extern s32 g_BearingPitch;
extern u8 *g_ShipTypes;

void Ai_UpdateAttackLargeShip(u8 *self) {

    s32 dir[3];
    s32 side[3];
    s32 perp[3];
    s32 pos[3];
    u8 *target;
    u8 *type;
    s32 r;

    target = *(u8 **)(self + 0xD8);
    type = g_ShipTypes + *(s16 *)(*(u8 **)self + 0xC8) * 0x44;
    if (*(s8 *)(target + 0xC) == 0) {
        if (*(s32 *)(self + 0x104) & 0x04000000) {
            if (Ai_TryRetargetFromOrder(self) == 0) {
                Ai_FinishOrder(self);
                return;
            }
        } else {
            target = Ship_FindNearestEnemy(self, 2);
            if (target != 0) {
                Ai_MoveShip(self, 0);
                Ai_AssignLargeTarget(self, target);
                return;
            }
            Ai_MoveShip(self, 0);
            Ai_FinishOrder(self);
            return;
        }
    }
    if (*(u8 *)(self + 0x166) == 3) {
        r = *(s32 *)(self + 0xB8) - 1;
        *(s32 *)(self + 0xB8) = r;
        if (r <= 0) {
            g_BearingDistance = Ship_GetDistance(self, target);
            if (g_BearingDistance > 0x11170) {
                *(u8 *)(self + 0x166) = 0;
            } else {
                *(s32 *)(self + 0xB8) = Math_RandRange(0x3C, 0x78);
            }
        }
    }
    if (*(u8 *)(self + 0x166) == 0) {
        g_BearingDistance = Ship_GetDistance(self, target);
        if (g_BearingDistance <= 0x1116F) {
            *(u8 *)(self + 0x166) = 2;
        } else {
            *(u8 *)(self + 0x166) = 1;
            Ship_GetHullPointToward(target, self + 0x14, self + 0xAC, 0, 0);
        }
    }
    if (*(u8 *)(self + 0x166) == 1) {
        *(s32 *)(*(u8 **)self + 0x28) = *(s32 *)(type + 0x10);
        ApplyMatrixLV(target + 0x10C, self + 0xAC, pos);
        pos[0] += *(s32 *)(target + 0x14);
        pos[1] += *(s32 *)(target + 0x18);
        pos[2] += *(s32 *)(target + 0x1C);
        Ai_SteerTowards(self, pos, 0, 0, 0);
        *(s32 *)(*(u8 **)self + 0x40) = g_BearingYaw;
        *(s32 *)(*(u8 **)self + 0x44) = g_BearingPitch;
        Ai_TryFireAtTarget(self, 0x1D4C0, 0x50, target);
        if (g_BearingDistance <= 0xD6D7) {
            *(u8 *)(self + 0x166) = 2;
        }
    }
    if (*(u8 *)(self + 0x166) == 2) {
        dir[0] = *(s32 *)(target + 0x14) - *(s32 *)(self + 0x14);
        dir[1] = *(s32 *)(target + 0x18) - *(s32 *)(self + 0x18);
        dir[2] = *(s32 *)(target + 0x1C) - *(s32 *)(self + 0x1C);
        Math_NormalizeVector(dir, dir);
        if (rand() & 1) {
            side[0] = -*(s16 *)(self + 0x10E);
            side[1] = -*(s16 *)(self + 0x114);
            side[2] = -*(s16 *)(self + 0x11A);
        } else {
            side[0] = *(s16 *)(self + 0x10E);
            side[1] = *(s16 *)(self + 0x114);
            side[2] = *(s16 *)(self + 0x11A);
        }
        OuterProduct12(dir, side, perp);
        perp[0] += (rand() & 0x1FF) - 0x100;
        perp[1] += (rand() & 0x1FF) - 0x100;
        perp[2] += (rand() & 0x1FF) - 0x100;
        perp[0] = *(s32 *)(self + 0x14) + ((perp[0] * Math_RandRange(0xF230, 0x1ADB0)) >> 12);
        perp[1] = *(s32 *)(self + 0x18) + ((perp[1] * Math_RandRange(0xF230, 0x1ADB0)) >> 12);
        perp[2] = *(s32 *)(self + 0x1C) + ((perp[2] * Math_RandRange(0xF230, 0x1ADB0)) >> 12);        Ai_SteerTowards(self, perp, 0, 0, 0);
        *(u8 *)(self + 0x166) = 3;
        *(s32 *)(self + 0xB8) = Math_RandRange(0x78, 0x10E);
        *(s32 *)(*(u8 **)self + 0x28) = *(s32 *)(type + 0x10);
        *(s32 *)(*(u8 **)self + 0x40) = g_BearingYaw;
        *(s32 *)(*(u8 **)self + 0x44) = g_BearingPitch;
    }
    Ai_MoveShip(self, 0);
}
