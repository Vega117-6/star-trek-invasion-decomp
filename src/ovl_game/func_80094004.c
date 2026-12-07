/** Ai_FireBeamAtTarget @ 0x80094004 (GAME.OVL) [confirmed]
 * Not only beams: chooses the aim point (Ship_FindVisibleAimPoint); if obstructed raises event 0x24 and falls
 * back to Ai_RunRandomActionByMask / Ai_FireRandomWeapon / Ai_StartRandomClassAction; otherwise
 * Beam_FireBetweenShips (duration 3..60 or 3, damage ext+0xCA, order 29). Callers Ai_TryFireAtTarget and
 * Ai_UpdateScriptedFire.
 */
#include "common.h"

extern s32 Ai_CanHitTarget(void *, void *, void *, s32);
extern void Ai_FireRandomSecondary(void *);
extern void Ai_FireRandomWeapon(void *, s32);
extern s32 Ai_RunRandomActionByMask(void *, void *, s32);
extern void ApplyTransposeMatrixLV(void *, void *, void *);
extern u8 *Beam_FireBetweenShips(void *, void *, void *, void *, s32, s32, s32, s32, s32);
extern s32 Math_RandRange(s32, s32);
extern void Script_RaiseEvent(s32, s32, s32, s32 *, s32);
extern s32 Ship_FindVisibleAimPoint(void *, void *, void *);
extern void Ship_GetHullPointToward(void *, void *, void *, s32, s32);
extern s32 g_RandomSeed;
extern u8 *g_ShipTypes;

void Ai_FireBeamAtTarget(u8 *self, u8 *ref) {
    s32 aim[3];
    s32 hit[3];
    s32 hitPoint[3];
    s32 args[2];
    u8 *target;
    u8 *type;
    u8 *beam;
    s32 found;
    s32 failed;
    s32 r;
    s32 hull;
    s32 seed;
    s32 a1;
    s32 level;
    s32 targetLevel;
    s32 selfLevel;

    if (ref == 0 || (*(s32 *)(self + 0x104) & 0x1000)) {
        return;
    }
    target = *(u8 **)(ref + 0x1C);
    type = g_ShipTypes + *(s16 *)(*(u8 **)self + 0xC8) * 0x44;
    if (*(s32 *)(self + 0x100) & 2) {
        found = 0;
        failed = 0;
        if (*(s32 *)(self + 0x3C) >= ((s32)(*(u16 *)(type + 0xE) << 16) >> 17)) {
            seed = g_RandomSeed; r = (-seed >> 3) ^ (seed << 5);
            g_RandomSeed = r;
            if ((r & 7) == 0) {
                if (*(s32 *)(self + 0x3C) < ((s32)(*(u16 *)(type + 0xE) << 16) >> 17)) {
                    goto block6;
                }
            } else {
                goto block7;
            }
        } else {
block6:
            seed = g_RandomSeed; r = (-seed >> 3) ^ (seed << 5);
            g_RandomSeed = r;
            if (r & 1) {
block7:
                if (!(*(s32 *)(self + 0x104) & 0x800)) {
                    if (Ship_FindVisibleAimPoint(self, target + 0x14, aim) != 0) {
                        ApplyTransposeMatrixLV(self + 0x10C, aim, aim);
                        found = 1;
                    } else {
                        failed = 1;
                    }
                }
            }
        }
        if ((found & 0xFF) == 0) {
            if (failed & 0xFF) {
                args[0] = *(s32 *)(*(u8 **)self + 0x50);
                args[1] = *(s32 *)(*(u8 **)target + 0x50);
                Script_RaiseEvent(**(s32 **)(*(u8 **)self + 0x50), 0xFF, 0x24, args, 2);
            }
            seed = g_RandomSeed;
            *(u8 **)(self + 0xD8) = target;
            r = (-seed >> 3) ^ (seed << 5);
            g_RandomSeed = r;
            found = 0;
            if (r & 3) {
                found = Ai_RunRandomActionByMask(self, type, 0x258000);
            }
            if (!(found & 0xFF) && (*(s32 *)(target + 0xFC) & 0x100) && Ai_CanHitTarget(self, target, hitPoint, 0) != 0) {
                    seed = g_RandomSeed; r = (-seed >> 3) ^ (seed << 5);
                g_RandomSeed = r;
                if (r & 1) {
                    Ai_FireRandomWeapon(self, 0);
                } else {
                    Ai_FireRandomSecondary(self);
                }
            }
            return;
        }
    } else {
        if (*(s32 *)(self + 0xFC) & 0x100) {
            Ship_GetHullPointToward(self, target + 0x14, aim, 0, 0);
            ApplyTransposeMatrixLV(self + 0x10C, aim, aim);
        } else {
            aim[2] = 0;
            aim[1] = 0;
            aim[0] = 0;
        }
    }
    if (*(s32 *)(target + 0xFC) & 0x100) {
        hull = Math_RandRange(-3, 3);
        Ship_GetHullPointToward(target, self + 0x14, hit, hull, Math_RandRange(-3, 3));
        ApplyTransposeMatrixLV(target + 0x10C, hit, hit);
    } else {
        hit[2] = 0;
        hit[1] = 0;
        hit[0] = 0;
    }
    selfLevel = *(u8 *)(self + 0xD);
    targetLevel = *(s8 *)(target + 0xD);
    level = (s8)selfLevel;
    if (level < targetLevel) {
        level = targetLevel;
    }
    if (level < 0) {
        level = 2;
    } else {
        if ((s8)selfLevel >= 2) {
            if (targetLevel >= 2) {
                level = Math_RandRange(4, 0xA);
            } else {
                level = Math_RandRange(4, 7);
            }
        } else {
            level = Math_RandRange(4, 7);
        }
    }
    seed = g_RandomSeed; r = (-seed >> 3) ^ (seed << 5);
    g_RandomSeed = r;
    if (r & 1) {
        a1 = Math_RandRange(3, 3);
    } else {
        a1 = Math_RandRange(3, 0x3C);
    }
    do { beam = Beam_FireBetweenShips(self, target, aim, hit, a1, level,
                                 *(s16 *)(*(u8 **)self + 0xCA), *(s16 *)(*(u8 **)self + 0xCA), -1); } while (0);
    if (*(s32 *)(self + 0x104) & 0x400) {
        *(s32 *)(beam + 0xD4) = *(s32 *)(beam + 0xD4) * 4;
    }
}
