/** Pad_SetVibration @ 0x800380E0 (SLUS_009.24) [confirmed]
 * Read: if the vibration option 0x8005BD56 is on, writes intensity (0x80056B94 + port*2 + motor) and duration
 * (0x80056B98+...) and sets 0x80056A7A. Many callers in GAME.
 */
#include "common.h"

s8 D_80056A7A;
s8 D_80056B94;
s8 D_80056B98;
extern s16 D_8005BD56;
void Pad_SetVibration(s32 arg0, s16 arg1, s8 arg2, s8 arg3) {
    s8 *p;
    s8 *q;
    if (D_8005BD56 == 0) return;
    p = (s8 *)&D_80056B94 + arg0 * 2;
    q = (s8 *)&D_80056B98 + arg0 * 2;
    p[arg1] = arg2;
    q[arg1] = arg3;
    D_80056A7A = 1;
}
