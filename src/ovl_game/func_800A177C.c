/** Script_Cmd_LoadNebula @ 0x800A177C (GAME.OVL) [confirmed]
 * Command 17 (3 args): Nebula_LoadFrames(name, arg1 = number of frames \NEBULA\<name><0..n-1>.TGA, arg2 =
 * animation step in frames, 0 = fixed); then 80058dd4=1. 40 uses/40 files: one per mission (arg1 1 x32, 2 x6, 3
 * x2).
 */
#include "common.h"

void Nebula_LoadFrames(s32 a, s32 b, s32 c);

extern s16 D_80058DD4;

s32 Script_Cmd_LoadNebula(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = *args;
    args++;
    b = *args;
    args++;
    Nebula_LoadFrames(a, b, args[0]);
    D_80058DD4 = 1;
    return 1;
}
