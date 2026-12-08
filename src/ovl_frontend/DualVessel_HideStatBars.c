#include "common.h"
/** DualVessel_HideStatBars @ 0x80082B84 (FRONTEND.OVL) [confirmed]
 * Read: moves the 4 bars off screen (widgets of table 0x80093CD8, 4 per player) and adds 4 to counter +0x12.
 */

extern u8 Fx_DrawAttachedGlowPair[];

void DualVessel_HideStatBars(void *arg0, void *arg1, s32 arg2) {
    s32 count;
    s32 limit;
    s32 *cursor;
    s16 height;
    void *bar;
    s32 *inner;
    u8 *table;

    count = 0;
    limit = 4;
    table = Fx_DrawAttachedGlowPair + 0x11C;
    cursor = (s32 *)(table + arg2 * 16);
    do {
        bar = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + (*cursor * 16) + 0xC);
        inner = *(s32 **)((u8 *)bar + 0x10);
        height = *(s16 *)((u8 *)inner + 0x1C);
        cursor++;
        count++;
        inner[1] = (-height) << 16;
    } while (count != limit);
    *((u8 *)arg1 + 0x12) = *((u8 *)arg1 + 0x12) + 4;
}
