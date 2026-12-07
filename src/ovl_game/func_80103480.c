/** BorgTube_RandomizeElementPos @ 0x80103480 (GAME.OVL) [confirmed]
 * If the node vector +0x10..0x14 is null writes base + random (xorshift 8005695c) modulo the amplitude into
 * element +0x24/+0x28/+0x2c (500 and 250 in CreateElements, only for the spheres)
 */
#include "common.h"

extern s32 g_RandomSeed;

void BorgTube_RandomizeElementPos(void *out, s16 base0, s16 base1, s16 base2, s16 range, void *flags) {
    s32 seed;
    s32 r0;
    s32 r1;
    s32 r2;
    s16 divisor = range;

    if ((*(u16 *)((u8 *)flags + 0x10) | *(u16 *)((u8 *)flags + 0x12) | *(u16 *)((u8 *)flags + 0x14)) == 0) {
        if (divisor == 0) {
            divisor = 1;
        }
        seed = g_RandomSeed;
        r0 = ((-seed) >> 3) ^ (seed << 5);
        r1 = ((-r0) >> 3) ^ (r0 << 5);
        r2 = ((-r1) >> 3) ^ (r1 << 5);
        *(volatile s32 *)&g_RandomSeed = r0;
        *(volatile s32 *)&g_RandomSeed = r1;
        *(volatile s32 *)&g_RandomSeed = r2;
        *(s32 *)((u8 *)out + 0x24) = base0 + ((r0 & 0x7FFFFFFF) % divisor);
        *(s32 *)((u8 *)out + 0x28) = base1 + ((r1 & 0x7FFFFFFF) % divisor);
        *(s32 *)((u8 *)out + 0x2C) = base2 + ((r2 & 0x7FFFFFFF) % divisor);
    }
}
