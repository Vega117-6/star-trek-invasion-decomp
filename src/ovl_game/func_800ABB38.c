/** Ai_OrderSetShieldsOnline @ 0x800ABB38 (GAME.OVL) [confirmed]
 * Renamed (formerly SetShieldDrain, a vague name): arg1 != 0 sets obj+0xF6 = 0, arg1 == 0 sets 0xFFFF;
 * Ship_ApplyDamage 800BAB88 (line 289) subtracts from shields obj+0x38 only if obj+0xF6 == 0, otherwise damage
 * goes directly to the hull; Fx_StartShipEnergyFlash does not overwrite negative values. Exception for the
 * special ship 8011E544 (variable 8011E540).
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *);
void Ai_FinishOrder(void *);
extern s32 D_8011E540;
extern u8 *D_8011E544;
extern u8 *D_8011E54C;

void Ai_OrderSetShieldsOnline(s32 *arg0) {
    u8 *placed;
    u8 *ship;
    s32 i;
    u8 *entry;

    placed = (u8 *)arg0[1];
    if (Ai_IsPlacedObjectAlive(placed) != 0) {
        ship = *(u8 **)(placed + 0x1C);
        if (ship == D_8011E544) {
            D_8011E540 = arg0[2];
            if (arg0[2] == 0) {
                entry = D_8011E54C;
                for (i = 0; i < 0x14; i++) {
                    if (*(u8 **)(entry + 0x2C) == ship) {
                        *(s16 *)entry = 0;
                    }
                    entry += 0x64;
                }
            }
        } else {
            if (arg0[2] != 0) {
                *(s16 *)(ship + 0xF6) = 0;
            } else {
                *(s16 *)(ship + 0xF6) = -1;
            }
        }
        Ai_FinishOrder(ship);
    }
}
