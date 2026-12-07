/** Ai_OrderStartPeriodicPulse @ 0x800AAA98 (GAME.OVL) [confirmed]
 * Order 31: ext+0xCC = 1 (active), +0xD0 = period arg1*30, +0xCE = random phase, +0xD2 = size arg2, +0xD4 =
 * colour arg3; Player_Update creates the effect at each expiry.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *, s32);
void Ai_FinishOrder(void *);
s32 Math_RandRange(s32, s32);

void Ai_OrderStartPeriodicPulse(s32 *arg0) {
    s32 *args;
    u8 *placed;
    u8 *ship;
    s32 index;
    s32 period;
    s32 phase;
    s32 extra;

    args = arg0;
    placed = (u8 *)args[1];
    index = args[2];
    phase = args[3];
    extra = args[4];
    period = index * 0x1E;
    if (Ai_IsPlacedObjectAlive(placed, index) != 0) {
        ship = *(u8 **)(placed + 0x1C);
        *(s16 *)(*(u8 **)ship + 0xCE) = Math_RandRange(0, period);
        *(s16 *)(*(u8 **)ship + 0xD0) = period;
        *(s16 *)(*(u8 **)ship + 0xCC) = 1;
        *(s16 *)(*(u8 **)ship + 0xD2) = phase;
        *(s32 *)(*(u8 **)ship + 0xD4) = extra;
        Ai_FinishOrder(ship);
    }
}
