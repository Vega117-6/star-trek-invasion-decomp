#include "common.h"
/** Script_CountHandlerEntries @ 0x80095778 (GAME.OVL) [confirmed]
 * Counts entries at step 8 until the first null field. Called by Script_InitHandlerTables 8009f194 (and by the
 * copy at 800a03b4): 801162ac -> 8011c24c (native command count), 801166bc -> 8011c2c8 (AI order count). Same as
 * Mission_CountPairList but without the null check.
 */

u16 Script_CountHandlerEntries(s32 *p) {
    s32 n;
    n = 0;
    while (*p != 0) {
        p += 2;
        n++;
    }
    return n;
}
