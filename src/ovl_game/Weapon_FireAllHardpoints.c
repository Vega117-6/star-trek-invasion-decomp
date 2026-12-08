#include "common.h"
/** Weapon_FireAllHardpoints @ 0x800B0884 (GAME.OVL) [confirmed]
 * Read: for each hardpoint of the ship type (8011C2FC+class*0x44, +0x28 list, +0x2C count) with the weapon-id
 * bit calls Ship_GetHardpointPos and Projectile_SpawnFromHardpoint(ship,target,pos,dir,id,9,0);
 * WeaponType_CanFire for AI, for players uses 8005BDC4 and colours 80115EE4/E8.
 */

typedef struct { s32 v[4]; } Vec4;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { u8 pad[8]; s32 type; } Weapon;
typedef struct { u8 pad[4]; s16 x; u8 pad1[4]; s16 y; u8 pad2[4]; s16 z; } PosSrc;
typedef struct { s32 flags; s32 a, b, c; } Slot;
typedef struct {
    u8 pad0[0x28];
    Slot *slots;
    u8 count;
} ShipType;
typedef struct Ship {
    s32 *model;
    u8 pad0[0xD4];
    s32 owner;
    u8 pad1[0x20];
    s32 flags;
} Ship;
typedef struct Proj {
    u8 pad[0x78];
    u8 damage;
} Proj;

extern Vec4 D_8006C91C[];
extern s16 D_80058DCC;
extern u8 D_8005BDC4[];
extern u8 D_8011E668[];
extern s32 D_80115EE4;
extern s32 D_80115EE8;
extern u8 *D_8011C2FC;

s32 WeaponType_CanFire(s32);
s32 Weapon_SelectNearestHardpoints(Ship *, ShipType *, s32, s32);
void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
Proj *Projectile_SpawnHardpointMissile(Ship *, s32, Vec4 *, Vec3 *, s32, s32, s32);

Proj *Weapon_FireAllHardpoints(Ship *ship, Weapon *weapon) {
    Vec4 pos;
    Vec3 vel;
    PosSrc *src;
    ShipType *st;
    Slot *slot;
    Proj *proj;
    s32 owner;
    s32 mask;
    s32 i;
    s32 bit;
    pos = D_8006C91C[0];
    proj = 0;
    if (ship->flags & 0x60000) {
        owner = *(s32 *)(D_8011E668 + D_80058DCC * 0xC8);
        src = (PosSrc *)(D_8005BDC4 + D_80058DCC * 0x1C0);
        if (ship->flags & 0x20000) {
            D_80115EE4 = 0xA0A0A0;
        } else {
            D_80115EE8 = 0xA0A0A0;
        }
    } else {
        if (!WeaponType_CanFire(weapon->type)) return 0;
        owner = ship->owner;
        src = (PosSrc *)((u8 *)ship + 0x10C);
    }
    vel.x = src->x;
    vel.y = src->y;
    vel.z = src->z;
    if (ship->model == 0) return 0;
    st = (ShipType *)(D_8011C2FC + *(s16 *)((u8 *)ship->model + 0xC8) * 0x44);
    slot = st->slots;
    mask = -1;
    if ((ship->flags & 0x60100) == 0x100) {
        mask = Weapon_SelectNearestHardpoints(ship, st, 1 << weapon->type, 2);
    }
    for (i = 0; i < st->count; i++, slot++) {
        bit = 1 << weapon->type;
        if ((slot->flags & bit) && ((mask >> i) & 1)) {
            Ship_GetHardpointPos(ship, i, &pos);
            proj = Projectile_SpawnHardpointMissile(ship, owner, &pos, &vel, weapon->type, 9, 0);
            if (proj) {
                if (ship->flags & 0x100000) proj->damage <<= 1;
                if (!(ship->flags & 0x60100)) return proj;
            }
        }
    }
    return proj;
}
