#include "common.h"
/** Obj_InitAttachments @ 0x8008B698 (GAME.OVL) [confirmed]
 * Clears the active flag (short +0) of the 45 entries of 0x2c bytes at 0x8011b800 (loop from 0x790 to 0 step
 * 0x2c); called by Game_Main at init.
 */

extern u8 D_8011B800[];
void Obj_InitAttachments(void) {
    s32 off;
    for (off = 0x790; off >= 0; off -= 0x2C) {
        *(s16 *)(D_8011B800 + off) = 0;
    }
}
