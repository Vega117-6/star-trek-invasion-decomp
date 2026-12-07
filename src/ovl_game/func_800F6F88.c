/** Pickup_AddQuantumTorpedoAmmo @ 0x800F6F88 (GAME.OVL) [confirmed]
 * Effect of entry 7 (TRK 175, message 85 PICKUP: QUANTUM TORPEDO): adds 10 to the ammo of each secondary with id
 * 0xF = QUANTUM TORPEDOES in the name table 8004F6F8.
 */
#include "common.h"

typedef struct Weapon {
    u8 pad0[8];
    s32 type;
    u8 pad1[4];
    s16 ammo;
    u8 pad2[0x2C - 0x12];
} Weapon;

typedef struct ShipWeapons {
    Weapon slots[15];
} ShipWeapons;

typedef struct Ship {
    u8 pad0[0x8C];
    s16 weaponCount;
} Ship;

extern ShipWeapons D_8011AC28[];

void Pickup_AddQuantumTorpedoAmmo(s32 arg0, Ship *ship, s32 index) {
    s32 unused[1];
    Weapon *slot;
    s32 i;

    slot = D_8011AC28[index].slots;
    for (i = 0; i < ship->weaponCount; i++, slot++) {
        if (slot->type == 0xF) {
            slot->ammo += 10;
        }
    }
}
