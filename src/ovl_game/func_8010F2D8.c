#include "common.h"
/** Fx_InitFlares @ 0x8010F2D8 (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: zeroes life (short +2) of the 10 elements of 0x40 bytes of the static array 0x801206F8
 * (10*0x40 = 0x280, no allocation) and the ring index 0x80121164.
 */

extern u8 D_801206FA[];
extern s32 D_80121164;
void Fx_InitFlares(void) {
    s32 off;
    for (off = 0x240; off >= 0; off -= 0x40) {
        *(s16 *)(D_801206FA + off) = 0;
    }
    D_80121164 = 0;
}
