#include "common.h"
/** Fx_InitWreckSeams @ 0x8008653C (GAME.OVL) [confirmed]
 * Verified: loop from 0x33C down to 0 with stride 0x5C = 10 entries of 0x5C bytes (total 0x39C) of pool
 * 0x8011B438, writes state (short +0) = 5 = free; called by Game_Main at init
 */

extern u8 D_8011B438[];
void Fx_InitWreckSeams(void) {
    s32 v = 5;
    s32 off;
    for (off = 0x33C; off >= 0; off -= 0x5C) {
        *(s16 *)(D_8011B438 + off) = v;
    }
}
