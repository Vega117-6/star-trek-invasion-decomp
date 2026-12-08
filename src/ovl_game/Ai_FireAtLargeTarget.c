#include "common.h"
/** Ai_FireAtLargeTarget @ 0x800BF6BC (GAME.OVL) [confirmed]
 * For capital targets: below half hull tries Ai_RunRandomActionByMask(0x258000) 1 time in 8, then
 * Ai_ChooseWeaponIndex; above, fires only within 4x the target's radius (2x if obj+0x54+0x6C == 1, otherwise 7
 * times in 8 it does not fire); then Ai_FireWeapon.
 */

s32 Ai_ChooseWeaponIndex(s32, u8 *, void *);
void Ai_FireWeapon(void *, s32, u8, s32, s32);
s32 Ai_RunRandomActionByMask(void *, void *, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
extern s32 g_RandomSeed;

void Ai_FireAtLargeTarget(u8 *self, s32 unused, u8 *target, u8 *weapon, s32 arg4) {
    u8 mode;
    s32 skip;
    s32 weaponIndex;
    u8 *turret;
    s32 r;
    s32 dist;
    s32 flags;
    s32 seed;

    flags = *(s32 *)(self + 0x100);
    skip = 0;
    turret = 0;
    mode = 1;
    if (flags & 0x10) {
        turret = self + 0x54;
    }
    if (*(s32 *)(self + 0x3C) < ((s32)(*(u16 *)(weapon + 0xE) << 16) >> 17)) {
        weaponIndex = 0;
        if (turret == 0 || *(u8 *)(turret + 0x6C) != 1) {
            dist = Math_ApproxDistance3(*(s32 *)(target + 0x14) - *(s32 *)(self + 0x14),
                                        *(s32 *)(target + 0x18) - *(s32 *)(self + 0x18),
                                        *(s32 *)(target + 0x1C) - *(s32 *)(self + 0x1C));
            if (dist >= *(s32 *)(target + 0xF8) * 4) {
                seed = g_RandomSeed;
                r = (-seed >> 3) ^ (seed << 5);
                skip = r & 7;
                g_RandomSeed = r;
                if (skip == 0) {
                    mode = 0;
                    goto fire;
                }
            } else {
                goto fire;
            }
        } else {
            dist = Math_ApproxDistance3(*(s32 *)(target + 0x14) - *(s32 *)(self + 0x14),
                                        *(s32 *)(target + 0x18) - *(s32 *)(self + 0x18),
                                        *(s32 *)(target + 0x1C) - *(s32 *)(self + 0x1C));
            if (dist >= *(s32 *)(target + 0xF8) * 2) {
                seed = g_RandomSeed;
                r = (-seed >> 3) ^ (seed << 5);
                g_RandomSeed = r;
                if ((r & 3) == 0) {
                    mode = 0;
                }
            }
            goto fire;
        }
    } else {
        seed = g_RandomSeed;
                r = (-seed >> 3) ^ (seed << 5);
        g_RandomSeed = r;
        if ((r & 7) == 0 && Ai_RunRandomActionByMask(self, weapon, 0x258000) != 0) {
            skip = 1;
        }
        if (skip == 0) {
            weaponIndex = Ai_ChooseWeaponIndex(arg4, &mode, self);
fire:
            if (skip == 0) {
                Ai_FireWeapon(self, arg4, mode, weaponIndex, 0);
            }
        }
    }
}
