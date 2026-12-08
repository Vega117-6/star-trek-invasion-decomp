#include "common.h"
/** Borg_AnyRingPodAlive @ 0x80105408 (GAME.OVL) [confirmed]
 * Walks the 6 pointers at 8011FDA0 and returns 1 at the first non-null one; used by OnRingPodDestroyed and the
 * three Update phases.
 */

extern s32 D_8011FDA0[];
s32 Borg_AnyRingPodAlive(void) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (D_8011FDA0[i] != 0) {
            return 1;
        }
    }
    return 0;
}
