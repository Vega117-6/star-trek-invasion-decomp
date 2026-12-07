/** Math_RandRange @ 0x80019390 (SLUS_009.24) [confirmed]
 * xorshift generator on the seed in scratchpad 0x1F80000C ((-s>>3)^(s<<5)); returns rand % (max-min+1) + min
 * after sorting the two bounds.
 */
#include "common.h"

s32 g_RandomSeed;

s32 Math_RandRange(s32 arg0, s32 arg1) {
    s32 lo = arg0;
    s32 hi = arg1;
    s32 seed;

    if (hi < lo) {
        lo ^= hi;
        hi ^= lo;
        lo ^= hi;
    }
    seed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = seed;
    return ((seed & 0x7FFFFFFF) % (hi - lo + 1)) + lo;
}
