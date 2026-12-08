#include "common.h"
/** Fx_AddHardpointGlow @ 0x80113640 (GAME.OVL) [confirmed]
 * Param (pos*, dir*, color, size). Called by Fx_EmitHardpointGlows. With probability 1/4 (xorshift & 3 == 0)
 * launches a spark jet Fx_SpawnSparkJet(pos, dir, 0x10, 0x80, 0xA22+(rand&0xF), 0xF, 0x400); then dir >>= 2 and
 * queues 3 sprites with Fx_AddSprite (list 0x80056B80): (size, color), (size/2 + rand&0xFF, (color & 0xFFFFFE) |
 * 0x8800), (size/8 + rand&0x7F, (color & 0xFFFFFC) | 0xFF00), shifting pos by -dir between each. Does not emit
 * primitives directly: primitives come from the Fx_AddSprite sprite system.
 */

s32 Fx_QueueGlowDisc(s32, s32, s32, s32);
s32 Fx_SpawnSparkJet(s32, void *, s32, s32, s32, s32, s32);
void Vec3_SubInPlace(s32, void *);
extern s32 g_RandomSeed;

#define NEXT_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Fx_AddHardpointGlow(s32 obj, s32 *vec, s32 color, s32 size) {
    if ((NEXT_RAND() & 3) == 0) {
        Fx_SpawnSparkJet(obj, vec, 0x10, 0x80, (NEXT_RAND() & 0xF) + 0xA22, 0xF, 0x400);
    }
    vec[0] >>= 2;
    vec[1] >>= 2;
    vec[2] >>= 2;
    Fx_QueueGlowDisc(obj, size, color, 0);
    Vec3_SubInPlace(obj, vec);
    Fx_QueueGlowDisc(obj, (size >> 1) + (NEXT_RAND() & 0xFF), (color & 0xFFFFFE) | 0x8800, 0);
    Vec3_SubInPlace(obj, vec);
    Fx_QueueGlowDisc(obj, (size >> 3) + (NEXT_RAND() & 0x7F), (color & 0xFFFFFC) | 0xFF00, 0);
}
