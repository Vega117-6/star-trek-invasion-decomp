/** Mission_GetObjectIndex @ 0x80096320 (GAME.OVL) [confirmed]
 * (p-8011c2dc)/0x24 & 0xFFFF for an object pointer; 0xFFFF if p is 0, -1 or 0xFFFF. Called by
 * Script_ApplyToTarget 8009fb20. The twin Script_GetObjectIndex 800960a0 uses 8011c288 step 0xc: it is the
 * COMPOSITE index, misleading name.
 */
#include "common.h"

extern u32 D_8011C2DC;
u16 Mission_GetObjectIndex(u32 p) {
    if (p == 0) {
        return 0xFFFF;
    }
    if (p == (u32)-1) {
        return 0xFFFF;
    }
    if (p == 0xFFFF) {
        return 0xFFFF;
    }
    return (p - D_8011C2DC) / 36;
}
