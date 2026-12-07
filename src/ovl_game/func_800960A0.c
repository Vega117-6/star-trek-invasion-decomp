/** Mission_GetCompositeIndex @ 0x800960A0 (GAME.OVL) [confirmed]
 * Computes (p - 0x8011C288)/0xC: the index of a composite, not of an object. Before: Script_GetObjectIndex.
 */
#include "common.h"

extern u32 D_8011C288;
u16 Mission_GetCompositeIndex(u32 p) {
    if (p == 0) {
        return 0xFFFF;
    }
    if (p == (u32)-1) {
        return 0xFFFF;
    }
    if (p == 0xFFFF) {
        return 0xFFFF;
    }
    return (p - D_8011C288) / 12;
}
