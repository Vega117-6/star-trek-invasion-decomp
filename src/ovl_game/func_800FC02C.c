/** Weapon_FireChargedPhotonicMissile @ 0x800FC02C (GAME.OVL) [confirmed]
 * Read: player only: WeaponCharge_Stop, Projectile_SpawnFromHardpoint(...,id,9,1) from hardpoint 8005BF04 toward
 * 8011E668, +8|=8 and replaces the trail with Trail_Spawn color 0xF0E080.
 */
#include "common.h"

typedef struct { s32 v[4]; } Vec4;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { u8 pad[8]; s32 target; } Weapon;
typedef struct { u8 pad0[8]; u16 flags; u8 pad1[0x4E]; s32 trail; } Proj;
typedef struct {
    u8 pad0[0xFC];
    s32 flags;
    u8 pad1[0x10];
    s16 x; u8 pad2[4];
    s16 y; u8 pad3[4];
    s16 z;
} Ship;

extern Vec4 D_8006CEA0;
extern s16 D_80058DCC[];
extern s32 D_80115EE4;
extern s32 D_80115EE8;
extern u8 D_8005BF04[];
extern u8 D_8011E668[];

void WeaponCharge_Stop(Ship *);
void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
Proj *Projectile_SpawnHardpointMissile(Ship *, s32, Vec4 *, Vec3 *, s32, s32, s32);
void Trail_Detach(s32);
s32 Trail_Spawn(Proj *, s32);

void Weapon_FireChargedPhotonicMissile(Ship *ship, Weapon *weapon) {
    Vec4 pos;
    Vec3 vel;
    Proj *proj;
    s32 flags, hp;
    pos = D_8006CEA0;
    flags = ship->flags;
    if (flags & 0x20000) {
        D_80115EE4 = 0xA0A0A0;
    } else if (flags & 0x40000) {
        D_80115EE8 = 0xA0A0A0;
    }
    WeaponCharge_Stop(ship);
    vel.x = ship->x;
    vel.y = ship->y;
    vel.z = ship->z;
    Ship_GetHardpointPos(ship, *(s32 *)(D_8005BF04 + D_80058DCC[0] * 0x1C0), &pos);
    hp = *(s32 *)(D_8011E668 + D_80058DCC[0] * 0xC8);
    proj = Projectile_SpawnHardpointMissile(ship, hp, &pos, &vel, weapon->target, 9, 1);
    if (proj != 0) {
        s32 trail;
        trail = proj->trail;
        proj->flags |= 8;
        if (trail != 0) {
            Trail_Detach(trail);
            proj->flags &= 0xDFFF;
            if ((proj->trail = Trail_Spawn(proj, 0xF0E080)) != 0) {
                proj->flags |= 0x2000;
            }
        }
    }
}
