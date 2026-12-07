/** Boss_GetEmitterPositions @ 0x800FFBE8 (GAME.OVL) [confirmed]
 * Takes the first hardpoint of type 9 with Ship_GetNthHardpointOfType and the next 5 (index+1..+5) with
 * Ship_GetHardpointPosEx, converted to world with Ship_LocalToWorldScaled into 6 vectors with stride 0x10.
 */
#include "common.h"

s32 Ship_GetNthHardpointOfType(void *ship, s32 arg1, s32 type, s32 arg3, s32 arg4, s32 arg5);
void Ship_LocalToWorldScaled(void *ship, s32 arg1, s32 arg2, s32 arg3);
void Ship_GetHardpointLocalPosUnscaled(void *ship, s32 index, s32 pos, s32 arg3);

void Boss_GetEmitterPositions(void *arg0, s32 arg1, s32 arg2) {
    void *ship;
    s32 hardpoint;

    ship = arg0;
    hardpoint = Ship_GetNthHardpointOfType(arg0, arg1, 9, arg2, 0, 0);
    Ship_LocalToWorldScaled(ship, arg2, arg2, 0);
    Ship_GetHardpointLocalPosUnscaled(ship, (hardpoint + 1) & 0xFFFF, arg2 + 0x10, 0);
    Ship_LocalToWorldScaled(ship, arg2 + 0x10, arg2 + 0x10, 0);
    Ship_GetHardpointLocalPosUnscaled(ship, (hardpoint + 2) & 0xFFFF, arg2 + 0x20, 0);
    Ship_LocalToWorldScaled(ship, arg2 + 0x20, arg2 + 0x20, 0);
    Ship_GetHardpointLocalPosUnscaled(ship, (hardpoint + 3) & 0xFFFF, arg2 + 0x30, 0);
    Ship_LocalToWorldScaled(ship, arg2 + 0x30, arg2 + 0x30, 0);
    Ship_GetHardpointLocalPosUnscaled(ship, (hardpoint + 4) & 0xFFFF, arg2 + 0x40, 0);
    Ship_LocalToWorldScaled(ship, arg2 + 0x40, arg2 + 0x40, 0);
    Ship_GetHardpointLocalPosUnscaled(ship, (hardpoint + 5) & 0xFFFF, arg2 + 0x50, 0);
    Ship_LocalToWorldScaled(ship, arg2 + 0x50, arg2 + 0x50, 0);
}
