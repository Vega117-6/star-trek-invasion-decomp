#include "common.h"
/** WeaponType_InitCounters @ 0x800B3C38 (GAME.OVL) [confirmed]
 * Game_Main init: 31 entries of 8 bytes at 8011D650 with +0 enabled=1, +2 active=0, +4 age=0 (0xF8/8=31).
 */

extern s16 D_8011D650;
extern s16 D_8011D652;
extern s16 D_8011D654;

void WeaponType_InitCounters(void) {
    s32 one;
    s32 i;

    one = 1;
    for (i = 0; i < 0xF8; i += 8) {
        *(s16 *)((u8 *)&D_8011D650 + i) = one;
        *(s16 *)((u8 *)&D_8011D654 + i) = 0;
        *(s16 *)((u8 *)&D_8011D652 + i) = 0;
    }
}
