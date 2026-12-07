/** Script_Cmd_Random @ 0x800A2B98 (GAME.OVL) [confirmed]
 * Native command 51 (1 arg): advances the generator 0x8005695c (x = -x>>3 ^ x<<5) and returns (x & 0x7fffffff) %
 * arg + 1.
 */
#include "common.h"

extern s32 g_RandomSeed;

s32 Script_Cmd_Random(void *ctx, u32 *args) {
    s32 v;

    v = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = v;
    return ((u32) (v & 0x7FFFFFFF) % (u32) *args) + 1;
}
