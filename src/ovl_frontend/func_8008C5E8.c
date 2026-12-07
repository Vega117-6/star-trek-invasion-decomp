/** Vram_RestoreTexturePage @ 0x8008C5E8 (FRONTEND.OVL) [confirmed]
 * LoadImage of a 64x256 page from a buffer and DrawSync
 */
#include "common.h"

typedef struct { s16 x, y, w, h; } VramRect;

extern s32 DrawSync(s32);
extern s32 LoadImage(VramRect *, u32 *);

void Vram_RestoreTexturePage(s32 page, u32 *data) {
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
    LoadImage(&rect, data);
    DrawSync(0);
}
