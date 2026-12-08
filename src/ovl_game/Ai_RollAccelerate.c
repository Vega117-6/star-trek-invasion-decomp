#include "common.h"
/** Ai_RollAccelerate @ 0x8007F970 (GAME.OVL) [confirmed]
 * ext+0x13A += param_4 limited to |param_3|, written to obj+0x12; accumulates ext+0x13C and when
 * |0x13C|>=|0x138| advances ext+0xD9. Called only by Ai_UpdateRollManeuver.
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
