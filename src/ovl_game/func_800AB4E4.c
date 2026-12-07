/** Ai_OrderApplyDamage @ 0x800AB4E4 (GAME.OVL) [confirmed]
 * Order 38: subtracts arg1 from obj+0x38 (shields) and the remainder from obj+0x3C (hull); if hull < 1:
 * Mission_OnShipDestroyed + destruction callback obj+0x50, otherwise Ai_FinishOrder.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *);
void Ai_FinishOrder(void *);
void Mission_OnShipDestroyed(s32, s32, s32);

void Ai_OrderApplyDamage(s32 *arg0) {
    s32 damage;
    u8 *ship;
    s32 shield;

    ship = (u8 *)arg0[1];
    damage = arg0[2];
    if (Ai_IsPlacedObjectAlive(ship) != 0) {
        ship = *(u8 **)(ship + 0x1C);
        shield = *(s32 *)(ship + 0x38);
        if (shield > 0) {
            shield -= damage;
            *(s32 *)(ship + 0x38) = shield;
            if (shield <= 0) {
                damage = __builtin_abs(shield);
                *(s32 *)(ship + 0x38) = 0;
            } else {
                damage = 0;
            }
        }
        if (damage != 0) {
            *(s32 *)(ship + 0x3C) -= damage;
        }
        if (*(s32 *)(ship + 0x3C) <= 0) {
            Mission_OnShipDestroyed(*(s32 *)(*(u8 **)ship + 0x50), *(s32 *)(*(u8 **)ship + 0x50), 0);
            ((void (*)(void *))*(void **)(ship + 0x50))(ship);
            return;
        }
        Ai_FinishOrder(ship);
    }
}
