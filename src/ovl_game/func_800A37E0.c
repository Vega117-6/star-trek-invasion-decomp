/** Script_Cmd_CreateDebrisField @ 0x800A37E0 (GAME.OVL) [confirmed]
 * Cmd 73, 4 args: Fx_CreateSpaceDebrisField(a0 count 25..40, a1 colour, a2 object or none, a3 radius 400..6000).
 * 6 uses in 6 DSMs.
 */
#include "common.h"

/* identical to Script_Cmd_SpawnAsteroidBackdrop (matched), with its names changed by decomp.wtf */
void Fx_CreateSpaceDebrisField(s32 a, s32 b, s32 c, s32 d);

s32 Script_Cmd_CreateDebrisField(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = *args;
    args++;
    b = *args;
    args++;
    Fx_CreateSpaceDebrisField(a, b, args[0], args[1]);
    return 1;
}
