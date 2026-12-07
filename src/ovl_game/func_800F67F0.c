/** Pickup_Reset @ 0x800F67F0 (GAME.OVL) [confirmed]
 * From Game_Main at init: e7ec (active) and e7ee (max) to 0, timer e7f4 and reload e7f6 to 900, e7f0 = sum of
 * weights (+2) of the 12 entries of 0x14 in table 80119568.
 */
#include "common.h"

extern s16 D_8011956A;
extern s16 D_8011E7EC[];
extern s16 D_8011E7EE;
extern s16 D_8011E7F0;
extern s16 D_8011E7F4;
extern s16 D_8011E7F6;

void Pickup_Reset(void) {
    s16 *base;
    s16 *acc;
    s32 i;
    s32 off;

    i = 0;
    base = D_8011E7EC;
    acc = base + 2;
    off = 0;
    base[0] = 0;
    D_8011E7EE = 0;
    D_8011E7F4 = 0x384;
    D_8011E7F6 = 0x384;
    D_8011E7F0 = 0;
    do {
        *acc += *(s16 *)((u8 *)&D_8011956A + off);
        i++;
        off += 0x14;
    } while (i < 12);
}
