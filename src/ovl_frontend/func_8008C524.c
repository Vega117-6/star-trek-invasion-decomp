#include "common.h"
/** Vram_ClearTexturePage @ 0x8008C524 (FRONTEND.OVL) [confirmed]
 * ClearImage of a 64x256 page (index 0-31) and DrawSync
 */

extern s32 ClearImage(s16 *rect, s32, s32, s32);
extern s32 DrawSync(s32);

void Vram_ClearTexturePage(s32 arg0) {
    s16 rect[4];
    s32 page;
    s32 y;

    page = arg0;
    y = 0;
    if (page >= 0x10) {
        y = 0x100;
        page -= 0x10;
    }
    rect[0] = page << 6;
    rect[2] = 0x40;
    rect[1] = y;
    rect[3] = 0x100;
    ClearImage(rect, 0, 0, 0);
    DrawSync(0);
}
