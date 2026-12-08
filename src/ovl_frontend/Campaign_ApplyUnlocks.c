#include "common.h"
/** Campaign_ApplyUnlocks @ 0x8007A258 (FRONTEND.OVL) [confirmed]
 * Read: 0x8005BD68 |= 0x200 if 0x8005BD60 != 0, |= 0x400 if 0x8005BD62 != 0, and from the mission bits
 * 0x8005BD7C: index 1 -> |=4, index 6 -> |=0x80; called from Frontend_RunScreens. The meaning of the unlock bits
 * is still in fe.md.
 */

extern s32 D_8005BCF8;
extern s16 D_8005BD60;
extern s16 D_8005BD62;
extern s32 D_8005BD68;
extern s32 D_8005BD7C;

void Campaign_ApplyUnlocks(void) {
    s32 temp_a0;
    s32 var_v0;
    s32 raw;
    s32 mask;
    s32 one;

    if (D_8005BD60 != 0) {
        D_8005BD68 |= 0x200;
    }
    if (D_8005BD62 != 0) {
        D_8005BD68 |= 0x400;
    }
    raw = D_8005BCF8;
    mask = D_8005BD7C;
    one = 1;
    temp_a0 = raw - 0xD9;
    if (mask & (one << temp_a0)) {
        if (temp_a0 == one) {
            goto case_1;
        }
        if (temp_a0 == 6) {
            goto case_6;
        }
        return;
case_1:
        var_v0 = D_8005BD68 | 4;
        goto store;
case_6:
        var_v0 = D_8005BD68 | 0x80;
store:
        D_8005BD68 = var_v0;
    }
}
