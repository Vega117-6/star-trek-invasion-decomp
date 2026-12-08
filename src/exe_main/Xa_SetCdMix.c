#include "common.h"
/** Xa_SetCdMix @ 0x80041754 (SLUS_009.24) [confirmed]
 * CdMix with L/R volumes equal, clamped to 0x7F.
 */

s32 CdMix(s8 *);

void Xa_SetCdMix(s8 arg0) {
    s8 mix[4];
    s8 vol;

    vol = arg0;
    if ((u8) vol >= 0x80) {
        vol = 0x7F;
    }
    mix[0] = vol;
    mix[1] = 0;
    mix[2] = vol;
    mix[3] = 0;
    CdMix(mix);
}
