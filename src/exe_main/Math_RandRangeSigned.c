#include "common.h"
/** Math_RandRangeSigned @ 0x8001940C (SLUS_009.24) [confirmed]
 * advances the generator at 0x8005695C (x=(-x>>3)^(x<<5), same as Math_RandRange 80019390; NOT the scratchpad);
 * with the low bit set swaps (a,b) into (-b,-a) before calling Math_RandRange; 100+ callers.
 */

s32 g_RandomSeed;
void Math_RandRange(s32 min, s32 max, s32 origin);
void Math_RandRangeSigned(s32 arg0, s32 arg1) {
    s32 seed = g_RandomSeed;
    s32 neg = -seed;
    s32 mixed = (neg >> 3) ^ (seed << 5);
    g_RandomSeed = mixed;
    if (mixed & 1) {
        s32 t = arg0;
        arg0 = -arg1;
        arg1 = -t;
        Math_RandRange(arg0, arg1, t);
    } else {
        Math_RandRange(arg0, arg1, arg0);
    }
}
