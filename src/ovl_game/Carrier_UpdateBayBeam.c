#include "common.h"
/** Carrier_UpdateBayBeam @ 0x80112358 (GAME.OVL) [confirmed]
 * If beam handle *param_2 is active: hardpoint destroyed -> Beam_Kill and handle = 0; otherwise returns 1 and
 * after 0x1D frames of the controller timer +0x74 calls Beam_SetTargetPoint; called 4 times by Carrier_Update
 * (state 10) on handles +0x78..+0x84.
 */

s32 Ship_HasHardpointAmmo(void *, s32, s32);
void Beam_SetTargetPoint(s32, s32);
void Beam_Kill(s32);

s32 Carrier_UpdateBayBeam(void *arg0, s32 *arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 result = 0;
    if (*arg1 != 0) {
        if (Ship_HasHardpointAmmo(arg0, 9, arg3) != 0) {
            if (*(u16 *)((u8 *)arg4 + 0x20) >= 0x1E) {
                Beam_SetTargetPoint(*arg1, arg2);
            }
            result = 1;
        } else {
            Beam_Kill(*arg1);
            *arg1 = 0;
        }
    }
    return result;
}
