#include "common.h"
/** Beam_SetTargetPoint @ 0x800ED1FC (GAME.OVL) [confirmed]
 * Copies the 4-word vector param_2 into +0x50..0x5C and sets flag +8 |= 4; callers Borg_UpdateLinkBeams,
 * Borg_UpdateSweepBeams, BorgTube_*, Carrier_UpdateBayBeam.
 */

typedef struct { s32 x, y, z, w; } Vec4;
typedef struct Beam {
    u8 pad0[8];
    s32 flags;
    u8 pad1[0x50 - 0xC];
    Vec4 target;
} Beam;

void Beam_SetTargetPoint(Beam *beam, Vec4 *point) {
    beam->flags |= 4;
    beam->target = *point;
}
