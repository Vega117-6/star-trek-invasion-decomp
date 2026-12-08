#include "common.h"
/** Vram_SplitRect @ 0x8003CB3C (SLUS_009.24) [confirmed]
 * From the remaining free rectangle removes the allocated part: if identical, frees it (Pool_Free); otherwise
 * cuts a second one with Pool_Alloc(2) and reinserts both with Vram_InsertFree.
 */

typedef struct VramRect {
    s16 id;         /* 0x00 */
    s16 pad02;
    s16 link;       /* 0x04 */
    s16 page;       /* 0x06 */
    s16 x;          /* 0x08 */
    s16 y;          /* 0x0A */
    s16 w;          /* 0x0C */
    s16 h;          /* 0x0E */
} VramRect;

extern void Pool_Free(VramRect *p);
extern VramRect *Pool_Alloc(s32 kind);
extern void Vram_InsertFree(VramRect *p);

void Vram_SplitRect(VramRect *rect, s32 w, s32 h) {
    VramRect *other;

    if (rect->w == w) {
        if (rect->h == h) {
            Pool_Free(rect);
            return;
        }
        rect->h -= h;
        rect->y += h;
        Vram_InsertFree(rect);
    } else if (rect->h == h) {
        rect->w -= w;
        rect->x += w;
        Vram_InsertFree(rect);
    } else {
        other = Pool_Alloc(2);
        other->link = rect->id;
        other->w = rect->w - w;
        other->h = rect->h;
        other->x = rect->x + w;
        other->y = rect->y;
        other->page = rect->page;
        Vram_InsertFree(other);
        rect->link = other->id;
        rect->h -= h;
        rect->y += h;
        Vram_InsertFree(rect);
    }
}
