/** Campaign_IsMissionUnlocked @ 0x8008D5BC (FRONTEND.OVL) [confirmed]
 * Mission <30: bit in 0x8005BD68; Dual Play: index-30 < completed missions/6
 */
#include "common.h"

extern s32 D_8005BD68;

s32 Campaign_CountCompleted(void);

s32 Campaign_IsMissionUnlocked(s32 missionId) {
    s32 result = 0;
    s32 bit;
    s32 masked;

    if (missionId < 0x1E) {
        bit = 1;
        bit <<= missionId;
        masked = D_8005BD68 & bit;
        result = masked != 0;
    } else {
        missionId -= 0x1E;
        if (missionId < Campaign_CountCompleted() / 6) {
            result = 1;
        }
    }
    return result;
}
