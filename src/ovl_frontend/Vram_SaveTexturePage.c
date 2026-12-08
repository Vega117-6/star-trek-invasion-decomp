#include "common.h"
/** Vram_SaveTexturePage @ 0x8008C58C (FRONTEND.OVL) [confirmed]
 * StoreImage of a 64x256 page into a buffer and DrawSync
 */

typedef struct { s16 x, y, w, h; } VramRect;

extern s32 DrawSync(s32);
extern s32 StoreImage(VramRect *, u32 *);

void Vram_SaveTexturePage(s32 page, u32 *data) {
    VramRect rect;
    s32 x;
    s16 y;

    x = page;
    y = 0;
    if (x >= 0x10) {
        y = 0x100;
        x -= 0x10;
    }
    rect.x = x << 6;
    rect.w = 0x40;
    rect.y = y;
    rect.h = 0x100;
    StoreImage(&rect, data);
    DrawSync(0);
}
