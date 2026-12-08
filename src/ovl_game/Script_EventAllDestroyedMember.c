#include "common.h"
/** Script_EventAllDestroyedMember @ 0x80095A74 (GAME.OVL) [confirmed]
 * Callback +0x10 of event descriptor 1 (pointer to 0x80119A0C): if the per-member byte is 0xFF, does 0x8011C2D8
 * &= (object+0x20 & 1), so it stays 1 only if every member has the 'destroyed' bit.
 */

extern u8 D_8011C2D8;

s32 Script_EventAllDestroyedMember(s32 a0, u8 *a1, u8 *a2) {
    u8 flag;

    flag = D_8011C2D8;
    if (flag != 0 && *a2 == 0xFF) {
        s32 bit;

        bit = flag & 1;
        D_8011C2D8 = a1[0x20] & bit;
    }
    return 1;
}
