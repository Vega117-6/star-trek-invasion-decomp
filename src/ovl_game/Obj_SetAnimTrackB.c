#include "common.h"
/** Obj_SetAnimTrackB @ 0x800AA1B4 (GAME.OVL) [confirmed]
 * If param_2 < 8005c9f2[model*100] (short), applies Obj_SetAnimTrackMode to entry param_2 (step 8) of the list
 * *(obj+0x150)+4; sole caller Ai_OrderSetAnimTrackB 800aa228.
 */

typedef struct { s32 a, b; } Track;
typedef struct { u8 pad[4]; Track *tracks; } Anim;
void Obj_SetAnimTrackMode(Track *, s32, s32);
extern u8 D_8005C9F2[];
void Obj_SetAnimTrackB(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 count = *(s16 *)(D_8005C9F2 + *(s16 *)(arg0 + 0x160) * 100);
    if (count != 0 && arg1 < count) {
        Obj_SetAnimTrackMode(&(*(Anim **)(arg0 + 0x150))->tracks[arg1], arg2, arg3);
    }
}
