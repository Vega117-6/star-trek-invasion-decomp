#include "common.h"
/** DualRounds_InitCursor @ 0x8007F970 (FRONTEND.OVL) [guessed]
 * RENAMED from DualScoreLimit_InitCursor: option +0x24 (0x8005BD40; table 0x80093C78 = 1,3,5,0) is not a score
 * limit but the round count: Versus_EndRound (GAME 0x800C9D60) computes the rounds left = option - (A wins + B
 * wins + draws) and ends the match if they cannot change the lead. Name inferred from semantics, the on-screen
 * label was not read.
 */

extern s8 D_80093C78[];
extern s8 D_80093C79;
extern u16 D_80093C6C[];
void DualRounds_InitCursor(void *arg0, void *arg1) {
    s32 i;
    s32 raw;

    raw = *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x24);
    for (i = 1; i <= D_80093C78[0]; i++) {
        if ((s8) raw == D_80093C78[i]) {
            break;
        }
    }
    if (D_80093C78[0] < i) {
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x24) = D_80093C79;
        i = 1;
    }
    *(u16 *)((u8 *)arg1 + 0x10) = D_80093C6C[i];
}
