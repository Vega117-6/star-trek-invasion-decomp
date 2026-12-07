/** Weapon_FirePhotonTorpedo @ 0x800B05EC (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'PHOTON TORPEDOES' by Weapon_BuildSecondaryList: for hardpoints with flag 0x4000
 * calls Projectile_SpawnTinted.
 */
#include "common.h"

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
typedef struct {
    struct Ship *self;
} Dummy;
typedef struct Ship {
    s32 *model;
    u8 pad0[0xF8];
    s32 flags;
    u8 pad1[8];
    u8 hp[1];
} Ship;

extern Vec4 D_8006C91C[];
extern s16 D_80058DCC;
extern u8 D_8005BDC4[];
extern u8 *D_8011C2FC;

s32 WeaponType_CanFire(s32);
s32 Weapon_SelectNearestHardpoints(Ship *, ShipType *, s32, s32);
void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
void Projectile_SpawnTorpedo(Ship *, s32, Vec4 *, Vec3 *, s32);

void Weapon_FirePhotonTorpedo(Ship *ship, Weapon *weapon) {
    Vec4 pos;
    Vec3 vel;
    PosSrc *src;
    ShipType *st;
    Slot *slot;
    s32 mask;
    s32 i;
    pos = D_8006C91C[0];
    if (ship->flags & 0x60000) {
        src = (PosSrc *)(D_8005BDC4 + D_80058DCC * 0x1C0);
    } else {
        if (!WeaponType_CanFire(weapon->type)) return;
        src = (PosSrc *)((u8 *)ship + 0x10C);
    }
    vel.x = src->x;
    vel.y = src->y;
    vel.z = src->z;
    if (ship->model == 0) return;
    st = (ShipType *)(D_8011C2FC + *(s16 *)((u8 *)ship->model + 0xC8) * 0x44);
    slot = st->slots;
    mask = -1;
    if ((ship->flags & 0x60100) == 0x100) {
        mask = Weapon_SelectNearestHardpoints(ship, st, 0x4000, 2);
    }
    for (i = 0; i < st->count; i++, slot++) {
        if ((slot->flags & 0x4000) && ((mask >> i) & 1)) {
            Ship_GetHardpointPos(ship, i, &pos);
            Projectile_SpawnTorpedo(ship, 0, &pos, &vel, 0);
            if ((ship->flags & 0x100) == 0) return;
        }
    }
}
