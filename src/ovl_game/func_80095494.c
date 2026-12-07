/** Weapon_MaskToIndex @ 0x80095494 (GAME.OVL) [confirmed]
 * Returns the index of the lowest set bit of param_1 (max 31), used by Weapon_OnPickup to index the weapon
 * names.
 */
#include "common.h"

s32 Weapon_MaskToIndex(s32 mask) {
    s32 idx = 0;
    s32 i = 0;
    while (!(mask & 1)) {
        idx++;
        mask >>= 1;
        if (++i >= 31) break;
    }
    return idx;
}
