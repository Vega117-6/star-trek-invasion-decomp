/** Ai_OrderAttackMode @ 0x800AAB4C (GAME.OVL) [confirmed]
 * Order 32: Ai_StartAttack(ship, target arg1, % speed arg3, mode arg2, state 0). Mode 0 = random choice, 1..3
 * target point, 4/5 passes (see Ai_StartAttack). Does not close the order: Ai_EndAttack closes it.
 */
#include "common.h"

typedef struct { s32 x0; s32 ship; s32 target; s32 xC; s32 x10; } Order;
void Ai_StartAttack(s32, s32, s32, s32, s32);
void Ai_OrderAttackMode(Order *o) {
    s32 z = 0;
    s32 ship = o->ship;
    s32 t = o->target;
    Ai_StartAttack(ship, t, o->x10, o->xC, z);
}
