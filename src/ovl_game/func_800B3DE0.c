/** WeaponType_OnProjectileSpawn @ 0x800B3DE0 (GAME.OVL) [confirmed]
 * Resets age (+4) and increments active (+2) of the type's entry in 8011D650; callers Proj_Alloc, Beam_Alloc,
 * Weapon_SpawnProjectileEntity.
 */
#include "common.h"

typedef struct { u16 u; s16 pad[3]; } Entry;
extern Entry D_8011D652[];
extern Entry D_8011D654[];

void WeaponType_OnProjectileSpawn(s32 index) {
    D_8011D654[index].u = 0;
    D_8011D652[index].u = D_8011D652[index].u + 1;
}
