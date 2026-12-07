/** Ai_OrderSetCloak @ 0x800A6AF4 (GAME.OVL) [confirmed]
 * Order 1 (script 0): slot+8 = 0 Ship_StartAppear (if hidden, +0xFC&0x10) + event 0x11; = 1 Ship_StartVanish +
 * event 0x10 (Mission_PostShipEvent); then Ai_FinishOrder.
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *);
s32 Ai_FinishOrder(void *);
s32 Mission_PostShipEvent(void *, s32, void *, s32, s32);
s32 Ship_StartAppear(void *);
s32 Ship_StartVanish(void *);

void Ai_OrderSetCloak(s32 *arg0) {
    u8 *ship;
    s32 mode;
    u8 *obj;

    ship = (u8 *)arg0[1];
    mode = arg0[2];
    if (Ai_IsPlacedObjectAlive(ship) != 0) {
        if (mode != 0) {
            if (mode == 1) {
                Ship_StartVanish(*(u8 **)(ship + 0x1C));
                Mission_PostShipEvent(ship, 0x10, ship, 1, mode);
            }
        } else {
            obj = *(u8 **)(ship + 0x1C);
            if (*(s32 *)(obj + 0xFC) & 0x10) {
                Ship_StartAppear(obj);
                Mission_PostShipEvent(ship, 0x11, ship, 1, 1);
            }
        }
        Ai_FinishOrder(*(u8 **)(ship + 0x1C));
    }
}
