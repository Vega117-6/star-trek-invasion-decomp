#include "common.h"
/** Mission_IsCompleted @ 0x8009D480 (GAME.OVL) [confirmed]
 * Completion bit: id-0xd9 < 0x1e in 8005bd6c (campaign), otherwise id-0xf7 in 8005bd70 (Dual Play); 0 if id=0.
 * Writer verified in OVL_FE_80079c24 (lines 56/59) with the same encoding; also read by 800a04a4 (campaign).
 */

extern u32 D_8005BD6C;
extern u32 D_8005BD70;

s32 Mission_IsCompleted(s32 missionId) {
    if (missionId != 0) {
        missionId -= 0xD9;
        if (missionId < 0x1E) {
            if ((D_8005BD6C & (1 << missionId)) == 0) {
                goto none;
            }
            return 1;
        }
        if (D_8005BD70 & (1 << (missionId - 0x1E))) {
            return 1;
        }
    }
    return 0;
none:
    return 0;
}
