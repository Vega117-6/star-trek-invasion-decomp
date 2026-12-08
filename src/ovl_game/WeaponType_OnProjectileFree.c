#include "common.h"
/** WeaponType_OnProjectileFree @ 0x800B3E14 (GAME.OVL) [confirmed]
 * Decrements active (+2) of the type's entry in 8011D650 with minimum 0; callers Proj_Kill, Beam_Kill,
 * Weapon_UpdateProjectileEntity.
 */

typedef struct { u16 u; s16 pad[3]; } Entry;
typedef struct { s16 s; s16 pad[3]; } EntryS;
extern Entry D_8011D652[];

void WeaponType_OnProjectileFree(s32 index) {
    D_8011D652[index].u = D_8011D652[index].u - 1;
    if (((EntryS *)D_8011D652)[index].s < 0) {
        D_8011D652[index].u = 0;
    }
}
