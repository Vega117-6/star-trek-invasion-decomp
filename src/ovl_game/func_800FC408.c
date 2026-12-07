/** Vortex_InitPool @ 0x800FC408 (GAME.OVL) [confirmed]
 * Zeroes the owner field +8 of the 3 slots of 0x684 bytes at 0x8011E908 (offsets 0xD08,0x684,0 from 8011E910);
 * called from Fx_InitAll 800D6690.
 */
#include "common.h"

extern u8 D_8011E910[];
void Vortex_InitPool(void) {
    s32 off;
    for (off = 0xD08; off >= 0; off -= 0x684) {
        *(s32 *)(D_8011E910 + off) = 0;
    }
}
