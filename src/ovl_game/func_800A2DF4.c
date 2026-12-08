#include "common.h"
/** Script_Cmd_StartPickupSpawner @ 0x800A2DF4 (GAME.OVL) [confirmed]
 * Cmd 56, 3 args: Pickup_StartSpawner(a0 initial count, a1 -> 0x8011e7f4, a2*3000 radius -> 0x8011e7e8), then
 * Pickup_SpawnRandom until a0 have arrived. 4 uses in 4 DSMs (DEATH1-4: 3, 4, 60).
 */

void Pickup_StartSpawner(s32, s32, s32);
s32 Script_Cmd_StartPickupSpawner(void *self, s32 *args) {
    s32 a;
    a = *args;
    args++;
    Pickup_StartSpawner(a, args[0], args[1] * 3000);
    return 1;
}
