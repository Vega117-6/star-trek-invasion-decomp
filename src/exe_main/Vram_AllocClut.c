#include "common.h"
/** Vram_AllocClut @ 0x8002A63C (SLUS_009.24) [confirmed]
 * Returns in param_1 a 16x1 RECT at the current position of the record at 0x800569E4 and increments y; at the
 * limit (y>=limit, or limit+0x100 if x>0xFF) moves to the next column (x+16, initial y). Only caller:
 * Tim_Upload.
 */

typedef struct ClutCursor {
    s16 x;
    s16 y;
    s16 unk4;
    s16 base;
    s16 limit;
} ClutCursor;

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

ClutCursor *D_800569E4;

void Vram_AllocClut(Rect *rect) {
    s32 limit;
    s32 base;
    s16 next;
    s16 y;

    limit = D_800569E4->limit;
    rect->x = D_800569E4->x;
    y = D_800569E4->y;
    rect->w = 0x10;
    rect->h = 1;
    rect->y = y;
    next = D_800569E4->y + 1;
    base = D_800569E4->base;
    D_800569E4->y = next;
    if ((base < 0xFF && next >= limit) || (base >= 0x100 && next >= limit + 0x100)) {
        D_800569E4->x += 0x10;
        D_800569E4->y = D_800569E4->base;
    }
}
