#include "common.h"
/** Pickup_AddPhotonTorpedoAmmo @ 0x800F6F10 (GAME.OVL) [confirmed]
 * Effect of entry 6 (TRK 174, message 84 PICKUP: PHOTON TORPEDO): adds 10 to the ammo (slot+0x10, stride 0x2C
 * from 8011AC28) of each secondary with id 0xE = PHOTON TORPEDOES in the name table 8004F6F8.
 */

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

void Pickup_AddPhotonTorpedoAmmo(s32 arg0, Ship *ship, s32 index) {
    s32 unused[1];
    Weapon *slot;
    s32 i;

    slot = D_8011AC28[index].slots;
    for (i = 0; i < ship->weaponCount; i++, slot++) {
        if (slot->type == 0xE) {
            slot->ammo += 10;
        }
    }
}
