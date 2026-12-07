/** Script_Cmd_RandomizeStarColors @ 0x800A3A68 (GAME.OVL) [confirmed]
 * Cmd 80, 7 args: Stars_RandomizeColors(0x8003bff4) recolours the stars: weights a0 (random grey 30..200), a2
 * (colour a1), a4 (colour a3), a6 (colour a5), with 25% dispersion. 22 uses in 22 DSMs.
 */
#include "common.h"

extern s32 Stars_RandomizeColors(s32, s32, s32, s32, s32, s32, s32);

s32 Script_Cmd_RandomizeStarColors(void *ctx, s32 *args) {
    s32 a, b, c, d, e, f, g;

    a = *args;
    args++;
    b = *args;
    args++;
    c = *args;
    args++;
    d = *args;
    args++;
    e = *args;
    args++;
    f = *args;
    args++;
    g = *args;
    Stars_RandomizeColors(a, b, c, d, e, f, g);
    return 1;
}
