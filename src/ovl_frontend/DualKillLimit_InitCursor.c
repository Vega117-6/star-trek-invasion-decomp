#include "common.h"
/** DualKillLimit_InitCursor @ 0x80080768 (FRONTEND.OVL) [confirmed]
 * Looks up the tag limit per round (option 0x8005BD48) in table 0x80093C8C (1, 3, 5, 10, 0).
 * Versus_UpdateDestroyedPlayer applies the limit after the death sequence. Versus_DrawScore shows the limit or,
 * if it is 0, the opponent's score.
 */

extern s8 D_80093C8C[];
extern s8 D_80093C8D;
extern u16 D_80093C80[];
void DualKillLimit_InitCursor(void *arg0, void *arg1) {
    s32 i;
    s32 raw;

    raw = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x2C);
    for (i = 1; i <= D_80093C8C[0]; i++) {
        if ((s8) raw == D_80093C8C[i]) {
            break;
        }
    }
    if (D_80093C8C[0] < i) {
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x2C) = D_80093C8D;
        i = 1;
    }
    *(u16 *)((u8 *)arg1 + 0x10) = D_80093C80[i];
}
