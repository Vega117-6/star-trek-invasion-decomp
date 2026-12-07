/** Weapon_FireChargedPolaronBeam @ 0x800FB8BC (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop, for the hardpoints of the type with the weapon id bit (only the nearest ones if IA
 * 0x100) Projectile_SpawnFromHardpoint(...,id,9,1) = loaded class 9 missile; player +4 to ammo counters
 * 8005BE48/8005C008.
 */
#include "common.h"

typedef struct { s32 v[4]; } Vec4;
typedef struct { s32 x, y, z; } Vec3;
typedef struct { u8 pad[8]; s32 type; } Weapon;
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
    u8 pad2[0x10];
    s16 x;
    u8 pad3[4];
    s16 y;
    u8 pad4[4];
    s16 z;
} Ship;

extern Vec4 D_8006CEA0[];
extern s16 D_80058DCC;
extern s32 D_8005BE48[];
extern s32 D_8005C008[];
extern u8 D_8011E668[];
extern s32 D_80115EE4;
extern s32 D_80115EE8;
extern u8 *g_ShipTypes;

void WeaponCharge_Stop(Ship *);
s32 Weapon_SelectNearestHardpoints(Ship *, ShipType *, s32, s32);
void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
void *Projectile_SpawnHardpointMissile(Ship *, s32, Vec4 *, Vec3 *, s32, s32, s32);

void Weapon_FireChargedPolaronBeam(Ship *ship, Weapon *weapon) {
    Vec4 pos;
    Vec3 vel;
    ShipType *st;
    Slot *slot;
    s32 owner;
    s32 mask;
    s32 i;
    s32 one;
    pos = D_8006CEA0[0];
    WeaponCharge_Stop(ship);
    if (ship->flags & 0x60000) {
        owner = *(s32 *)(D_8011E668 + D_80058DCC * 0xC8);
        if (ship->flags & 0x20000) {
            D_80115EE4 = 0xA0A0A0;
            D_8005BE48[0] += 4;
        } else {
            D_80115EE8 = 0xA0A0A0;
            D_8005C008[0] += 4;
        }
    } else {
        owner = ship->owner;
    }
    vel.x = ship->x;
    vel.y = ship->y;
    vel.z = ship->z;
    st = (ShipType *)(g_ShipTypes + *(s16 *)((u8 *)ship->model + 0xC8) * 0x44);
    slot = st->slots;
    mask = -1;
    if ((ship->flags & 0x60100) == 0x100) {
        mask = Weapon_SelectNearestHardpoints(ship, st, 1 << weapon->type, 2);
    }
    i = 0;
    if (i < st->count) {
        one = 1;
        do {
            if ((slot->flags & (one << weapon->type)) && ((mask >> i) & 1)) {
                Ship_GetHardpointPos(ship, i, &pos);
                Projectile_SpawnHardpointMissile(ship, owner, &pos, &vel, weapon->type, 9, one);
                if (!(ship->flags & 0x100)) return;
            }
            i++;
            slot++;
        } while (i < st->count);
    }
}
