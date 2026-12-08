#include "common.h"
/** Gfx_SetFrameInterval @ 0x8003D8AC (SLUS_009.24) [confirmed]
 * Waits until bit 0 of 0x80069790 (frame queued) is free and writes the vsyncs per frame into 0x800697A0
 * (mod_interpolation confirms Gfx_SetFrameInterval(2) = 30 fps).
 */

extern volatile s32 D_80069790[];
extern s32 D_800697A0;
void Gfx_SetFrameInterval(s32 arg0) {
    while (D_80069790[0] & 1) {}
    D_800697A0 = arg0;
}
