#include "common.h"
/** Ship_HasHardpointAmmo @ 0x80084DD4 (GAME.OVL) [confirmed]
 * Read: n-th hardpoint with bit param_2 in the type (8011c2fc+(*ship+200)*0x44, masks +0x28, count +0x2c);
 * returns short [ship[0x51]+node*0x10+8] > 0 (node from 8005c9ec+idx*0x14+0x10); used by Carrier_*.
 */

typedef struct {
    s32 mask;
    s32 pad[3];
} HardpointDef;

typedef struct {
    u8 pad[0x28];
    HardpointDef *hardpoints;
    u8 count;
    u8 pad2[0x44 - 0x2D];
} ShipTypeDef;

typedef struct {
    u8 pad[0x10];
    s16 slot;
    s16 pad2;
} WeaponMount;

typedef struct {
    s16 pad[4];
    s16 ammo;
    s16 pad2[3];
} WeaponSlot;

typedef struct {
    WeaponMount *mounts;
    u8 pad[0x60];
} LoadoutDef;

typedef struct {
    u8 pad[0xC8];
    s16 type;
} ShipInfo;

typedef struct {
    ShipInfo *info;
    u8 pad[0x140];
    WeaponSlot *slots;
    u8 pad2[0x18];
    s16 loadout;
} Ship;

extern LoadoutDef D_8005C9EC[];
extern ShipTypeDef *g_ShipTypes;

s32 Ship_HasHardpointAmmo(Ship *ship, s32 kind, s32 n) {
    ShipTypeDef *t;
    HardpointDef *hp;
    u16 i;
    u16 count;
    u8 total;
    s32 mask;

    t = &g_ShipTypes[ship->info->type];
    total = t->count;
    count = 0;
    hp = t->hardpoints;

    for (i = 0; i < total; i++, hp++) {
        mask = 1 << kind;
        if (hp->mask & mask) {
            if (count++ >= n) {
                WeaponMount *m = D_8005C9EC[ship->loadout].mounts + i;
                WeaponSlot *s = ship->slots + m->slot;
                return s->ammo > 0;
            }
        }
    }
    return 0;
}
