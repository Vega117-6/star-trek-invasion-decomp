#include "common.h"
/** Snd_ResetWeaponSoundCycle @ 0x800CCC40 (GAME.OVL) [confirmed]
 * Read: writes 0 to the index 0x8011DD34; called by Weapon_InitRaceTemplates.
 */

extern s32 D_8011DD34;

void Snd_ResetWeaponSoundCycle(void) {
    D_8011DD34 = 0;
}
