#include "common.h"
/** WeaponCharge_Stop @ 0x800D99E0 (GAME.OVL) [confirmed]
 * Read: zeroes the ship pointer of all entries with ship param_1 (loops over WeaponCharge_FindByShip); called
 * from Weapon_StopFiring, from the Weapon_FireCharged*, Player_UpdateWeapons and Weapon_DeployTorpedo.
 */

void *WeaponCharge_FindByShip(void *ship);

void WeaponCharge_Stop(void *ship) {
    s32 *charge = WeaponCharge_FindByShip(ship);
    while (charge != 0) {
        *charge = 0;
        charge = WeaponCharge_FindByShip(ship);
    }
}
