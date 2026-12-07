/** Gfx_ScaleColor @ 0x8003B074 (SLUS_009.24) [confirmed]
 * GTE: far colour 0, IR0 = p^0xFFF, DPCS, returns RGB2: multiplies the colour by about p/4096 (p 0..0xFFF). 22
 * callers in the game.
 */
#include "common.h"

s32 Gfx_ScaleColor(s32 rgb, s32 scale) {
    s32 out;

    scale ^= 0xFFF;
    gte_SetFarColorZ(0, 0, 0);
    gte_ldrgb_r(rgb);
    gte_lddp(scale);
    gte_dpcs();
    gte_mvrgb2(out);
    return out;
}
