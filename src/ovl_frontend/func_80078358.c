#include "common.h"
/** Widget_AllocGfx @ 0x80078358 (FRONTEND.OVL) [confirmed]
 * Takes a node from pool 6 (0x8003C2F0) and 0xC0 bytes for three primitive buffers (+8/+0xC/+0x10), OT depth +6
 * = 18000
 */

extern void *Pool_Alloc(s32);
extern s32 Mem_Alloc(s32);

u8 *Widget_AllocGfx(void) {
    u8 *widget;
    s32 base;
    s32 half;

    widget = Pool_Alloc(6);
    base = Mem_Alloc(0xC0);
    half = base + 0x40;
    *(s32 *)(widget + 8) = base;
    *(s32 *)(widget + 0xC) = half;
    *(s32 *)(widget + 0x10) = base + 0x80;
    *(s16 *)(widget + 6) = 0x4650;
    *(s16 *)(widget + 4) = 0;
    *(s32 *)(widget + 0x18) = 0;
    *(s32 *)(widget + 0x14) = 0;
    return widget;
}
