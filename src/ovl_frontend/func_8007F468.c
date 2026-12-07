/** DualTimeLimit_InitCursor @ 0x8007F468 (FRONTEND.OVL) [confirmed]
 * Read: searches table 0x80093C64 (60,90,120,0) for the value equal to option +0x20 (0x8005BD3C) and positions
 * the cursor; Versus_Init multiplies it by 30 (0x8011DAEC), i.e. seconds per round at 30 frames/s;
 * Versus_UpdateRoundTimer counts it down and ends the round at zero.
 */
#include "common.h"

extern s8 D_80093C64[];
extern s8 D_80093C65;
extern u16 D_80093C58[];
void DualTimeLimit_InitCursor(void *arg0, void *arg1) {
    s32 i;
    s32 raw;

    raw = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x20);
    for (i = 1; i <= D_80093C64[0]; i++) {
        if ((s8) raw == D_80093C64[i]) {
            break;
        }
    }
    if (D_80093C64[0] < i) {
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x20) = D_80093C65;
        i = 1;
    }
    *(u16 *)((u8 *)arg1 + 0x10) = D_80093C58[i];
}
