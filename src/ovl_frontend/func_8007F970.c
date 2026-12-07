/** DualRounds_InitCursor @ 0x8007F970 (FRONTEND.OVL) [guessed]
 * RENAMED from DualScoreLimit_InitCursor: option +0x24 (0x8005BD40; table 0x80093C78 = 1,3,5,0) is not a score
 * limit but the round count: Versus_EndRound (GAME 0x800C9D60) computes the rounds left = option - (A wins + B
 * wins + draws) and ends the match if they cannot change the lead. Name inferred from semantics, the on-screen
 * label was not read.
 */
#include "common.h"

typedef struct RollShip {
    u8 pad0[0xD9];
    u8 rollCount;   /* 0xD9 */
    u8 pad1[0x138 - 0xDA];
    s16 rollLimit;  /* 0x138 */
    s16 rollRate;   /* 0x13A */
    s16 rollAngle;  /* 0x13C */
} RollShip;

typedef struct RollCtl {
    RollShip *ship; /* 0x00 */
    u8 pad[0xE];
    s16 rate;       /* 0x12 */
} RollCtl;

void Ai_RollAccelerate(RollCtl *ctl, s32 arg1, s16 maxRate, s32 accel) {
    ctl->ship->rollRate += accel;
    if (__builtin_abs(maxRate) < __builtin_abs(ctl->ship->rollRate)) {
        ctl->ship->rollRate = maxRate;
    }
    ctl->rate = ctl->ship->rollRate;
    ctl->ship->rollAngle += ctl->ship->rollRate;
    if (__builtin_abs(ctl->ship->rollAngle) >= __builtin_abs(ctl->ship->rollLimit)) {
        ctl->ship->rollCount++;
    }
}
