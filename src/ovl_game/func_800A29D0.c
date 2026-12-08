#include "common.h"
/** Script_Cmd_CreateWormhole @ 0x800A29D0 (GAME.OVL) [confirmed]
 * Cmd 48, 7 args: Fx_CreateWormhole(a0 object, a1, a2!=0, a3, a4, 0, a5, a6); a5 = 700/750, a6 = 1 or 10. 4 uses
 * in 3 DSMs (MISS11, 2A, 5A).
 */

s32 Fx_CreateWormhole(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

s32 Script_Cmd_CreateWormhole(void *ctx, s32 *args) {
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 p5;
    s32 p6;

    p0 = *args++;
    p1 = *args++;
    p2 = *args++;
    p3 = *args++;
    p4 = *args++;
    p5 = *args++;
    p6 = *args;
    if (p2 != 0) {
        p2 = 1;
    }
    Fx_CreateWormhole(p0, p1, p2, p3, p4, 0, p5, p6);
    return 1;
}
