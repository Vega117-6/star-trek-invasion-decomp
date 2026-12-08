#include "common.h"
/** Gfx_ClearVram @ 0x80029FE8 (SLUS_009.24) [confirmed]
 * DrawSync and ClearImage: with param_1 clears both framebuffers to black ((0,0) and (0,0x100), 0x200x0x100);
 * with param_2 fills the right half of VRAM (x=0x200) with dark blue (0,0,0x80).
 */

s32 ClearImage(s16 *, s32, s32, s32);
s32 DrawSync(s32);

void Gfx_ClearVram(s32 arg0, s32 arg1) {
    s16 rect[4];

    DrawSync(0);
    if (arg0 != 0) {
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = 0x200;
        rect[3] = 0x100;
        ClearImage(rect, 0, 0, 0);
        DrawSync(0);
        rect[0] = 0;
        rect[1] = 0x100;
        rect[2] = 0x200;
        rect[3] = 0x100;
        ClearImage(rect, 0, 0, 0);
        DrawSync(0);
    }
    if (arg1 != 0) {
        rect[0] = 0x200;
        rect[1] = 0;
        rect[2] = 0x200;
        rect[3] = 0x100;
        ClearImage(rect, 0, 0, 0x80);
        DrawSync(0);
        rect[0] = 0x200;
        rect[1] = 0x100;
        rect[2] = 0x200;
        rect[3] = 0x100;
        ClearImage(rect, 0, 0, 0x80);
        DrawSync(0);
    }
}
