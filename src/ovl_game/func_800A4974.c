#include "common.h"
/** Script_Cmd_StartPeriodicWreckage @ 0x800A4974 (GAME.OVL) [confirmed]
 * 6 args: Fx_StartPeriodicWreckage(group, period*30, extra, pieces per burst, life*30, speed);
 * Fx_UpdatePeriodicWreckage 0x80092eac picks a random member and calls Fx_SpawnWreckageChunk; repeats after
 * period+extra*rand(1..4)*30. 2 uses (DEATH2, DEATH4).
 */

s32 Fx_StartPeriodicWreckage(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

s32 Script_Cmd_StartPeriodicWreckage(void *ctx, s32 *args) {
    s32 p0;
    s32 p1;
    s32 p2;
    s32 p3;
    s32 p4;
    s32 p5;

    p0 = *args++;
    p1 = *args++;
    p2 = *args++;
    p3 = *args++;
    p4 = *args;
    p5 = args[1];
    Fx_StartPeriodicWreckage(p0, p1 * 0x1E, p2, p3, p4 * 0x1E, p5);
    return 1;
}
