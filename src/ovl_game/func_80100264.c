#include "common.h"
/** Boss_PickRandomAliveParts @ 0x80100264 (GAME.OVL) [confirmed]
 * Picks at random (xorshift, modulo n, max 0x31 attempts) parts still alive via Boss_IsPartAlive and returns the
 * bit mask (bit i = part i); single caller, Boss_SelectActiveParts.
 */

/* Randomly picks count live parts and returns the mask of the chosen bits */
s32 Boss_IsPartAlive(s32, s32);
extern s32 g_RandomSeed;

s32 Boss_PickRandomAliveParts(s32 bossState, s32 count) {
    s32 unused[1];
    s32 maxTries;
    s32 remaining;
    s32 tries;
    s32 mask;
    s32 modulus;
    s32 seed;
    s32 index;

    remaining = count;
    tries = 0;
    mask = 0;
    modulus = remaining;
    maxTries = 0x30;
    if (count != 0) {
        do {
            seed = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
            index = (s32) (seed & 0x7FFFFFFF) % modulus;
            g_RandomSeed = seed;
            if (!((mask >> index) & 1)) {
                if (Boss_IsPartAlive(bossState, index) != 0) {
                    mask |= 1 << index;
                    remaining -= 1;
                }
            }
        } while (tries++ < maxTries && remaining != 0);
    }
    return mask;
}
