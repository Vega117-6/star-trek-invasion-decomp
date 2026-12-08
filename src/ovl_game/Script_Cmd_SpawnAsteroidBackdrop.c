#include "common.h"
/** Script_Cmd_SpawnAsteroidBackdrop @ 0x800A2C68 (GAME.OVL) [confirmed]
 * Cmd 53, 4 args: Asteroid_SpawnField -> Asteroid_InitField(a0, 0, a1 background sprite, 0, 0, 0x12a, 0x104, a3
 * colour): in practice only a background sprite (a0=0 in both uses). 2 uses in 2 DSMs (MISS5/5B).
 */

void Asteroid_InitFieldRandomModels(s32 a, s32 b, s32 c, s32 d);

s32 Script_Cmd_SpawnAsteroidBackdrop(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = *args;
    args++;
    b = *args;
    args++;
    Asteroid_InitFieldRandomModels(a, b, args[0], args[1]);
    return 1;
}
