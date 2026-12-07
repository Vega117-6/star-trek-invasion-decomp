/** Script_Cmd_SpawnVortex @ 0x800A3598 (GAME.OVL) [confirmed]
 * Cmd 68, 6 args: Mission_SpawnVortexObject(a0 object, a1..a4 24-bit RGB colours, a5). 5 uses in 5 DSMs
 * (planets/moons: PLANET SCAPE, MOON LANDSCAPE).
 */
#include "common.h"

void Mission_SpawnVortexObject(s32, s32, s32, s32, s32, s32);
s32 Script_Cmd_SpawnVortex(void *self, s32 *args) {
    s32 a, b, c, d, e, f;
    a = *args;
    args++;
    b = *args;
    args++;
    c = *args;
    args++;
    d = *args;
    args++;
    e = *args;
    f = args[1];
    Mission_SpawnVortexObject(a, b, c, d, e, f);
    return 1;
}
