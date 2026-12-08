#include "common.h"
/** Pickup_ApplyStun @ 0x800F7000 (GAME.OVL) [confirmed]
 * Effect of entry 8 (TRK 178, message 86 PICKUP: STUN): Weapon_BuildSecondaryList with mask 0x2000000 (id 25
 * STUN WEAPON according to ships.md) and Ship_ScanHardpointsForWeapon.
 */

typedef struct { u8 pad[0x2C]; } WeaponSlot;
typedef struct { u8 pad[0x1A]; u8 shipType; } ShipDef;
typedef struct { u8 pad[0x50]; ShipDef *def; } ShipBody;
typedef struct { ShipBody *body; } Ship;
typedef struct { u8 pad[0x8C]; s16 weaponIndex; } Pickup;
typedef struct { u8 pad[0x44]; } ShipType;
extern s32 Weapon_BuildSecondaryList(ShipType *, WeaponSlot *, s32, Pickup *);
extern s32 Ship_ScanHardpointsNoOp(Ship *, ShipType *, s32);
extern WeaponSlot D_8011AC28[][15];
extern ShipType *D_8011C2FC;

void Pickup_ApplyStun(Ship *ship, Pickup *pickup, s32 player) {
    WeaponSlot *slot;
    ShipType *type;

    slot = &D_8011AC28[player][pickup->weaponIndex];
    type = &D_8011C2FC[ship->body->def->shipType];
    Weapon_BuildSecondaryList(type, slot, 0x02000000, pickup);
    Ship_ScanHardpointsNoOp(ship, type, 0x02000000);
}
