#include "common.h"
/** Script_Cmd_CreateRift @ 0x800A3818 (GAME.OVL) [confirmed]
 * Cmd 74, 8 args: Fx_CreateRift(a0 object, a1..a3 offset, a4 -> frames if >0 (a4*30), a5..a7); a4 is the
 * deadline: Fx_DrawRift (0x800f9930 l.152) calls Mission_Fail(4) when the mission time 0x800569bc reaches it;
 * -666 = without model 0x93. 2 uses.
 */

extern void Fx_CreateRift(s32, s32, s32, s32, s32, s32, s32, s32);

s32 Script_Cmd_CreateRift(void *ctx, s32 *args) {
    s32 a0;
    s32 t2;
    s32 a2;
    s32 a3;
    s32 v1;
    s32 t1;
    s32 t0;
    s32 a1;

    a0 = *args;
    args++;
    t2 = *args;
    args++;
    a2 = *args;
    args++;
    a3 = *args;
    args++;
    v1 = *args;
    args++;
    t1 = *args;
    args++;
    t0 = *args;
    args++;
    a1 = *args;

    if (v1 > 0) {
        v1 *= 30;
    }
    Fx_CreateRift(a0, t2, a2, a3, v1, t1, t0, a1);
    return 1;
}
