#include "common.h"
/** Pad_SetVibrationForced @ 0x8003812C (SLUS_009.24) [confirmed]
 * Identical to Pad_SetVibration (writes 0x80056B94/0x80056B98[port*2+motor] and 0x80056A7A=1) but without the
 * check on option 0x8005BD56; called from the frontend vibration menu (FE 0x8007B298) as a test.
 */

s8 D_80056A7A;
s8 D_80056B94[2][2];
s8 D_80056B98[2][2];
void Pad_SetVibrationForced(s32 arg0, s16 arg1, s8 arg2, s8 arg3) {
    D_80056B94[arg0][arg1] = arg2;
    D_80056B98[arg0][arg1] = arg3;
    D_80056A7A = 1;
}
