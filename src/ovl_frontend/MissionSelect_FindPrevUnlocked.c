#include "common.h"
/** MissionSelect_FindPrevUnlocked @ 0x8008C4BC (FRONTEND.OVL) [confirmed]
 * Negative distance to the previous unlocked mission in 0x8005BD68
 */

extern s32 D_800ABF4C;
extern s32 D_8005BD68[];

s32 MissionSelect_FindPrevUnlocked(void) {
    s32 offset;
    s32 index;
    s32 cur;
    s32 one;
    s32 *flags;

    offset = -1;
    if (D_800ABF4C < 0x1F) {
        goto search;
    }
found:
    return offset;
none:
    return 0;
search:
    cur = D_800ABF4C;
    flags = D_8005BD68;
    one = 1;
    for (;;) {
        index = cur + offset;
        if (index < 0) {
            goto none;
        }
        if (flags[0] & (one << index)) {
            goto found;
        }
        offset--;
    }
}
