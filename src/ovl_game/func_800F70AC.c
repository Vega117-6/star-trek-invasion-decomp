#include "common.h"
/** Pickup_ApplyDecoy @ 0x800F70AC (GAME.OVL) [confirmed]
 * Effect of entry 9 (TRK 170, message 87 PICKUP: DECOY): Weapon_BuildSecondaryList with mask 0x4000000 (id 26
 * DECOY CRAFT, the one of Weapon_DeployDecoy) and Ship_ScanHardpointsForWeapon.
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

void Pickup_ApplyDecoy(Ship *ship, Pickup *pickup, s32 player) {
    WeaponSlot *slot;
    ShipType *type;

    slot = &D_8011AC28[player][pickup->weaponIndex];
    type = &D_8011C2FC[ship->body->def->shipType];
    Weapon_BuildSecondaryList(type, slot, 0x04000000, pickup);
    Ship_ScanHardpointsNoOp(ship, type, 0x04000000);
}
