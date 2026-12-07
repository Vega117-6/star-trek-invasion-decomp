/** Campaign_IsMissionCompleted @ 0x8008DB6C (FRONTEND.OVL) [confirmed]
 * Mission <30: bit in 0x8005BD6C; Dual Play: bit index-30 in 0x8005BD70
 */
#include "common.h"

extern s32 D_8005BD6C;
extern s32 D_8005BD70;
s32 Campaign_IsMissionCompleted(s32 arg0) {
    s32 r;
    s32 mask;
    s32 bits;
    s32 bits2;
    if (arg0 < 0x1E) {
        bits = D_8005BD6C;
        mask = 1 << arg0;
        bits &= mask;
        if (bits) {
            r = 1;
            goto end;
        }
    }
    bits = arg0 < 0x1E;
    r = 0;
    if (!bits) {
        arg0 -= 0x1E;
        bits2 = D_8005BD70;
        bits = 1;
        bits <<= arg0;
        r = (bits2 & bits) != 0;
    }
end:
    return r;
}
