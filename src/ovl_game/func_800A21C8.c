/** Script_Cmd_CreateAsteroidField @ 0x800A21C8 (GAME.OVL) [confirmed]
 * Cmd 32, 6 args: Asteroid_InitField(a0..a4, 0x129, 0x104, a5); a0/a1 = counts of the two types
 * (Asteroid_SetFieldCounts), a2 = background sprite, a4 = object (direction) or none, a5 = colour (0x505050 in 8
 * of 18 uses). 18 uses in 12 DSMs.
 */
#include "common.h"

s32 Asteroid_InitField(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

s32 Script_Cmd_CreateAsteroidField(void *ctx, s32 *args) {
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 p5;

    p0 = *args++;
    p1 = *args++;
    p2 = *args++;
    p3 = *args++;
    p4 = *args;
    p5 = args[1];
    Asteroid_InitField(p0, p1, p2, p3, p4, 0x129, 0x104, p5);
    return 1;
}
