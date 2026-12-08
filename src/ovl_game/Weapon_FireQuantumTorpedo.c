#include "common.h"
/** Weapon_FireQuantumTorpedo @ 0x800B1E18 (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'QUANTUM TORPEDOES' by Weapon_BuildSecondaryList.
 */

typedef struct { s32 x, y, z, w; } Vec4;
typedef struct { s32 flags; s32 pad[3]; } HardpointDef;
typedef struct {
    u8 pad0[0x28];
    HardpointDef *hardpoints;
    u8 pad2C;
} ShipType;
typedef struct { u8 pad[0xC8]; s16 typeIndex; } ShipModel;
typedef struct {
    ShipModel *model;
    u8 pad4[0xD4];
    s32 torpedoType;
    u8 padDC[0x20];
    s32 flags;
    u8 pad100[0xC];
    s16 aim[9];
} Ship;
typedef struct { u8 pad[8]; s32 type; } Weapon;
typedef struct { s32 first; u8 pad[0xC4]; } TorpedoSlot;

extern Vec4 D_8006C91C[];
extern s16 D_80058DCC;
extern TorpedoSlot D_8011E668[];
extern u8 D_8005BDC4[];
extern ShipType *D_8011C2FC;

s32 WeaponType_CanFire(s32);
s32 Weapon_SelectNearestHardpoints(Ship *, ShipType *, s32, s32);
void Ship_GetHardpointPos(Ship *, s32, Vec4 *);
void Projectile_SpawnTorpedo(Ship *, s32, Vec4 *, s32 *, s32);

void Weapon_FireQuantumTorpedo(Ship *ship, Weapon *weapon) {
    Vec4 pos;
    s32 dir[3];
    s32 torpedo;
    s16 *aim;
    ShipType *type;
    HardpointDef *hp;
    s32 mask;
    s32 i;

    pos = D_8006C91C[0];
    if (ship->flags & 0x60000) {
        torpedo = D_8011E668[D_80058DCC].first;
        aim = (s16 *)(D_8005BDC4 + D_80058DCC * 0x1C0);
    } else {
        if (WeaponType_CanFire(weapon->type) == 0) return;
        aim = (s16 *)((u8 *)ship + 0x10C);
        torpedo = ship->torpedoType;
    }
    dir[0] = aim[2];
    dir[1] = aim[5];
    dir[2] = aim[8];
    if (ship->model == 0) return;
    type = (ShipType *)((u8 *)D_8011C2FC + ship->model->typeIndex * 0x44);
    hp = type->hardpoints;
    mask = -1;
    if ((ship->flags & 0x60100) == 0x100) {
        mask = Weapon_SelectNearestHardpoints(ship, type, 0x8000, 2);
    }
    for (i = 0; i < type->pad2C; i++) {
        if ((hp->flags & 0x8000) && ((mask >> i) & 1)) {
            Ship_GetHardpointPos(ship, i, &pos);
            Projectile_SpawnTorpedo(ship, torpedo, &pos, dir, 1);
            if ((ship->flags & 0x100) == 0) return;
        }
        hp++;
    }
}
