#include "common.h"
/** Frontend_ReadMenuInput @ 0x80076990 (FRONTEND.OVL) [confirmed]
 * Combines the buttons of the two pads (0x80056BC0/0x80056BC4) with the ctx mask 0x800AAA88; if no button for
 * 0x708 frames returns 0x2000200 (inactivity bit used by the main menu for the demo)
 */

void Frontend_UpdatePads(void *);
extern s32 D_80056BA4;
extern s32 D_80056BA8;
extern s32 D_80056BC0;
extern s32 D_80056BC4;
extern volatile u32 D_80069794[];
extern s32 D_800AAA18;
extern volatile u32 D_800AAA44;
extern s32 D_800AAA48;
extern s32 D_800AAA88;

s32 Frontend_ReadMenuInput(void) {
    s32 buttons;
    volatile u32 *vsync;
    u32 now;
    s32 mask;

    Frontend_UpdatePads(&D_800AAA18);
    if (D_800AAA48 != 0) {
        mask = D_800AAA88;
        buttons = (((D_80056BC4 & ~mask) | (D_80056BA8 & mask)) & 0xF9FF) << 16;
    } else {
        buttons = 0;
    }
    mask = D_800AAA88;
    buttons |= ((D_80056BC0 & ~mask) | (D_80056BA4 & mask)) & 0xF9FF;
    if (buttons != 0) {
        vsync = D_80069794;
        D_800AAA44 = *vsync + 0x708;
    } else {
        vsync = D_80069794;
        now = *vsync;
        if (D_800AAA44 < now) {
            buttons = 0x02000200;
        }
    }
    return buttons;
}
