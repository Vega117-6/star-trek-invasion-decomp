#include "common.h"
/** Snd_NextWeaponSound @ 0x800CCC50 (GAME.OVL) [confirmed]
 * Read: returns the current element of the short table 0x801170D4 and advances; restarts from the -1 terminator;
 * called by Weapon_InitRaceTemplates.
 */

extern s16 D_801170D4[];
extern s32 D_8011DD34;

s16 Snd_NextWeaponSound(void) {
    s32 index;

    if (D_801170D4[D_8011DD34] == -1) {
        D_8011DD34 = 0;
    }
    index = D_8011DD34;
    D_8011DD34 = index + 1;
    return D_801170D4[index];
}
