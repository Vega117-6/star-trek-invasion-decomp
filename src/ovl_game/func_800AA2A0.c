/** Obj_SetAnimTrackA @ 0x800AA2A0 (GAME.OVL) [confirmed]
 * If param_2 < 8005c9f0[model*100] (short), applies Obj_SetAnimTrackMode to entry param_2 (step 8) of the list
 * *(obj+0x148)+4; sole caller Ai_OrderSetAnimTrack 800aa0f0.
 */
#include "common.h"

void Obj_SetAnimTrackMode(u8 *, s32, s32);
extern u8 D_8005C9F0[];

void Obj_SetAnimTrackA(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 count;

    count = *(s16 *)(D_8005C9F0 + *(s16 *)(arg0 + 0x160) * 100);
    if (count != 0 && arg1 < count) {
        Obj_SetAnimTrackMode(*(u8 **)(*(u8 **)(arg0 + 0x148) + 4) + arg1 * 8, arg2, arg3);
    }
}
