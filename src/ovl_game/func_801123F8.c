#include "common.h"
/** Carrier_CheckBaysDestroyed @ 0x801123F8 (GAME.OVL) [confirmed]
 * Called by Carrier_Update: if Ship_HasHardpointAmmo(ship,9,i) is false for i=0..3 writes 1 into byte +0x22 of
 * the controller.
 */

s32 Ship_HasHardpointAmmo(void *ship, s32 type, s32 index);

void Carrier_CheckBaysDestroyed(void *ship, u8 *state) {
    if (Ship_HasHardpointAmmo(ship, 9, 0) == 0
        && Ship_HasHardpointAmmo(ship, 9, 1) == 0
        && Ship_HasHardpointAmmo(ship, 9, 2) == 0
        && Ship_HasHardpointAmmo(ship, 9, 3) == 0) {
        state[0x22] = 1;
    }
}
