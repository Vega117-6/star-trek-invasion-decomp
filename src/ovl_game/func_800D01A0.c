/** Projectile_SpawnTurretShot @ 0x800D01A0 (GAME.OVL) [confirmed]
 * Proj_Alloc(0,5,2), i.e. class 5 (sprite shot) weapon 2 without owner record; writes +0x10 owner, position and
 * speed direction*param_3>>12, lifetime weapon 2 table +0x14*15, descriptor +0x6C=0 and zeroes ShipExt+0x144;
 * sole caller Turret_FireLeadShotAtPlayer 800D0AEC.
 */
#include "common.h"

void *Proj_Alloc(s32, s32, s32);
extern void *D_8011C308;

void *Projectile_SpawnTurretShot(void **owner, s32 *dir, s32 scale, s32 *origin) {
    void *proj;
    void *base;
    s32 val;
    s32 scaledZ;
    u16 rate;

    if (*owner == NULL) {
        return NULL;
    }
    *(s16 *)((u8 *)*owner + 0x144) = 0;
    proj = Proj_Alloc(0, 5, 2);
    if (proj != NULL) {
        *(void ***)((u8 *)proj + 0x10) = owner;
        val = origin[0];
        *(s32 *)((u8 *)proj + 0x38) = val;
        *(s32 *)((u8 *)proj + 0x2C) = val;
        val = origin[1];
        *(s32 *)((u8 *)proj + 0x3C) = val;
        *(s32 *)((u8 *)proj + 0x30) = val;
        val = origin[2];
        *(s32 *)((u8 *)proj + 0x40) = val;
        *(s32 *)((u8 *)proj + 0x34) = val;
        *(s32 *)((u8 *)proj + 0x44) = (s32)(dir[0] * scale) >> 12;
        *(s32 *)((u8 *)proj + 0x48) = (s32)(dir[1] * scale) >> 12;
        scaledZ = dir[2] * scale;
        *(u8 *)proj = 5;
        base = D_8011C308;
        *(s32 *)((u8 *)proj + 0x4C) = scaledZ >> 12;
        rate = *(u16 *)((u8 *)base + 0x7C);
        *(s32 *)((u8 *)proj + 0x6C) = 0;
        *(s16 *)((u8 *)proj + 6) = (s16)(rate * 15);
    }
    return proj;
}
