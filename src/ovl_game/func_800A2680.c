/** Script_Cmd_StartEmitter @ 0x800A2680 (GAME.OVL) [confirmed]
 * Cmd 42, 8 args: forwards to Fx_StartObjectEmitter(a0..a7); a0 = object, a2 always 65535, a3 = 6, a7 = 0. 3
 * uses in 1 DSM (MISS13C).
 */
#include "common.h"

s32 Fx_StartObjectEmitter(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

s32 Script_Cmd_StartEmitter(void *ctx, s32 *args) {
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 p5;
    s32 p6;
    s32 p7;

    p0 = *args++;
    p1 = *args++;
    p2 = *args++;
    p3 = *args++;
    p4 = *args++;
    p5 = *args++;
    p6 = *args++;
    p7 = *args;
    Fx_StartObjectEmitter(p0, p1, p2, p3, p4, p5, p6, p7);
    return 1;
}
