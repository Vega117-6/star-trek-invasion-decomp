#include "common.h"
/** Campaign_GetCompletionPercent @ 0x800869E8 (FRONTEND.OVL) [confirmed]
 * Counts the bits of the 30 missions in 0x8005BD6C and returns count*100/30
 */

extern s32 D_8005BD6C;

s32 Campaign_GetCompletionPercent(void) {
    u32 total = 0;
    s8 i = 0;
    s32 one = 1;
    s32 bits = D_8005BD6C;

    do {
        if (bits & (one << i)) {
            total += 100;
        }
        i++;
    } while (i < 30);
    total /= 30;
    return total;
}
