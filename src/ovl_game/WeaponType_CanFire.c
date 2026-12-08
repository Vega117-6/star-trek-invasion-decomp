#include "common.h"
/** WeaponType_CanFire @ 0x800B3E64 (GAME.OVL) [confirmed]
 * Returns field +0 (enabled) of the type's entry in 8011D650; 7 callers Weapon_Fire* /Deploy*Mine.
 */

typedef struct { s16 canFire; s16 pad[3]; } WeaponSlot;
extern WeaponSlot D_8011D650[];
s16 WeaponType_CanFire(s32 i) {
    return D_8011D650[i].canFire;
}
