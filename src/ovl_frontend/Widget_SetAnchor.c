#include "common.h"
/** Widget_SetAnchor @ 0x80079140 (FRONTEND.OVL) [confirmed]
 * Read: writes the anchor modes into tween+0x1C/+0x20 and the x/y point (0 = left/top edge, 1 = right/bottom, 2
 * = center) from position and size; called by all panel inits.
 */

void Widget_SetAnchor(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    void *gfx;
    u16 x;
    u16 y;
    u16 w;
    u16 h;

    *(s16 *)((u8 *)arg1 + 0x1C) = arg2;
    *(s16 *)((u8 *)arg1 + 0x20) = arg3;
    gfx = *(void **)((u8 *)arg0 + 0xC);
    x = *(u16 *)((u8 *)arg0 + 4);
    y = *(u16 *)((u8 *)arg0 + 6);
    w = *(u16 *)((u8 *)gfx + 0x1C);
    h = *(u16 *)((u8 *)gfx + 0x1E);
    switch (arg2) {
    case 0:
        *(u16 *)((u8 *)arg1 + 0x1E) = x;
        break;
    case 1:
        *(u16 *)((u8 *)arg1 + 0x1E) = x + w;
        break;
    case 2:
        *(u16 *)((u8 *)arg1 + 0x1E) = x + (((s16)w) >> 1);
        break;
    }
    switch (arg3) {
    case 0:
        *(u16 *)((u8 *)arg1 + 0x22) = y;
        break;
    case 1:
        *(u16 *)((u8 *)arg1 + 0x22) = y + h;
        break;
    case 2:
        *(u16 *)((u8 *)arg1 + 0x22) = y + (((s16)h) >> 1);
        break;
    }
}
