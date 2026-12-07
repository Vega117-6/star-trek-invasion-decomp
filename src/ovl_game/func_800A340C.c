/** Script_Cmd_CreatePropulsionField @ 0x800A340C (GAME.OVL) [confirmed]
 * Cmd 65, 1 arg: Hazard_CreatePropulsionField(position of object a0, 0x1964, 0x2d). Used only in the versus DSMs
 * (DEATH1/3/4) on MOTION_* objects. 6 uses in 3 DSMs.
 */
#include "common.h"

extern void Hazard_CreatePropulsionField(s32 *, s32, s32);

s32 Script_Cmd_CreatePropulsionField(s32 arg0, void **arg1) {
    s32 params[3];
    u8 *temp_a1;
    u8 *temp_v0;

    temp_a1 = *arg1;
    temp_v0 = *(u8 **)(temp_a1 + 0x1C);
    if (temp_v0 != NULL) {
        params[0] = *(s32 *)(temp_v0 + 0x14);
        params[1] = *(s32 *)(*(u8 **)(temp_a1 + 0x1C) + 0x18);
        params[2] = *(s32 *)(*(u8 **)(temp_a1 + 0x1C) + 0x1C);
    } else {
        params[0] = *(s32 *)(temp_a1 + 0x8);
        params[1] = *(s32 *)(temp_a1 + 0xC);
        params[2] = *(s32 *)(temp_a1 + 0x10);
    }
    Hazard_CreatePropulsionField(params, 0x1964, 0x2D);
    return 1;
}
