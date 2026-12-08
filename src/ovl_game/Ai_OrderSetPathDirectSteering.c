#include "common.h"
/** Ai_OrderSetPathDirectSteering @ 0x800ACE58 (GAME.OVL) [confirmed]
 * Order 61: sets or clears bit 0x20000 of obj+0x104 on the receiver and closes the order; reading of the bit
 * documented in docs/ai.md par.6 (direct steering in Ai_FollowPath).
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Ai_IsPlacedObjectAlive(void *obj);
void Ai_FinishOrder(void *ship);

void Ai_OrderSetPathDirectSteering(void *arg0) {
    void *obj;
    s32 flag;

    obj = FIELD(arg0, void *, 0x4);
    flag = FIELD(arg0, s32, 0x8);
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        if (flag != 0) {
            FIELD(FIELD(obj, void *, 0x1C), s32, 0x104) |= 0x20000;
        } else {
            FIELD(FIELD(obj, void *, 0x1C), s32, 0x104) &= 0xFFFDFFFF;
        }
        Ai_FinishOrder(FIELD(obj, void *, 0x1C));
    }
}
