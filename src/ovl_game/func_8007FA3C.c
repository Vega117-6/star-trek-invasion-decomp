#include "common.h"
/** Ai_RollDecelerate @ 0x8007FA3C (GAME.OVL) [confirmed]
 * ext+0x13A -= param_3; while |13A|>|param_3| writes obj+0x12, at zero clears 0x13A/0x13C, recomputes ext+0x138
 * with Ai_GetRollMatchAngle and advances ext+0xD9.
 */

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

s16 Ai_GetRollMatchAngle(RollCtl *ctl, s32 arg1, s32 arg2);

void Ai_RollDecelerate(RollCtl *ctl, s32 arg1, s16 decel) {
    s16 rate;

    ctl->ship->rollRate -= decel;
    rate = ctl->ship->rollRate;
    if (__builtin_abs(decel) >= __builtin_abs(rate)) {
        ctl->ship->rollRate = 0;
        ctl->ship->rollAngle = 0;
        ctl->ship->rollLimit = Ai_GetRollMatchAngle(ctl, arg1, 0);
        ctl->ship->rollCount++;
        return;
    }
    ctl->rate = rate;
}
