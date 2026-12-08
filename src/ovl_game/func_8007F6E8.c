#include "common.h"
/** Ai_UpdateRollManeuver @ 0x8007F6E8 (GAME.OVL) [confirmed]
 * Called by Ai_MoveShip with flag 0x80: states ext+0xD9 0 accelerate, 1/3 decelerate, 2 accelerate halfway, 4
 * constant roll, 5 clears 0x80 and Ai_CheckRollTarget; writes obj+0x12 (roll) and accumulates ext+0x13C toward
 * ext+0x138.
 */

typedef struct RollBody {
    u8 pad00[0xD9];
    u8 rollState;   /* 0xD9 */
    u8 padDA[0x138 - 0xDA];
    s16 rollTotal;  /* 0x138 */
    s16 rollRate;   /* 0x13A */
    s16 rollDone;   /* 0x13C */
} RollBody;
typedef struct RollShip {
    RollBody *body;
    u8 pad04[0xE];
    s16 rollSpeed;  /* 0x12 */
    u8 pad14[0x100 - 0x14];
    s32 flags;      /* 0x100 */
} RollShip;
typedef struct RollManeuver {
    u8 pad00[0x1A];
    s16 accel;      /* 0x1A */
} RollManeuver;

void Ai_RollAccelerate(RollShip *ai, void *tgt, s32 amp, s16 step);
void Ai_RollDecelerate(RollShip *ai, void *tgt, s16 step);
void Ai_CheckRollTarget(RollShip *ai, void *tgt);

s32 Ai_UpdateRollManeuver(RollShip *ai, void *tgt, RollManeuver *m, s32 unused, s32 active)
{
    RollBody *body;
    s32 amp;
    s32 half;

    if (active != 0) {
        amp = (s16)(m->accel >> 4);
        half = amp >> 1;
        if (ai->body->rollTotal >= 0) {
            half = -half;
            amp = -amp;
        }
        switch (ai->body->rollState) {
        case 0:
            Ai_RollAccelerate(ai, tgt, amp, half);
            Ai_CheckRollTarget(ai, tgt);
            break;
        case 2:
            Ai_RollAccelerate(ai, tgt, amp >> 1, half >> 2);
            return 0;
        case 1:
        case 3:
            Ai_RollDecelerate(ai, tgt, half >> 2);
            return 0;
        case 4:
            half >>= 2;
            ai->body->rollRate += half;
            if (__builtin_abs(ai->body->rollRate) > __builtin_abs(amp)) {
                ai->body->rollRate = amp;
            }
            {
                RollBody *b = ai->body;
                s32 done = __builtin_abs(b->rollDone);
                if (done + __builtin_abs(b->rollRate) >= __builtin_abs(b->rollTotal)) {
                    b->rollRate = __builtin_abs(b->rollTotal) - done;
                    if (ai->body->rollTotal >= 0) {
                        ai->body->rollRate = -ai->body->rollRate;
                    }
                    ai->body->rollState++;
                }
            }
            ai->rollSpeed = ai->body->rollRate;
            ai->body->rollDone += ai->body->rollRate;
            break;
        case 5:
            ai->flags &= ~0x80;
            Ai_CheckRollTarget(ai, tgt);
            break;
        }
    }
    return 0;
}
