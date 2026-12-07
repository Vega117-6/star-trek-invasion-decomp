/** Boss_CreateBeam @ 0x801020AC (GAME.OVL) [confirmed]
 * Wrapper of Beam_FireAtTarget (800EC9A4) which then sets beam+0xA0=15, +0xA4=0x2D, +0xD4=0x4000, colors
 * +0xC8/+0xD0=0 and clears bit 0x200 of +8; called 4 times in states 4/5 of Boss_Update.
 */
#include "common.h"

extern u8 *Beam_FireAtTarget(s32, s32, s32, s32, s32, s32, s32, s32);

void Boss_CreateBeam(s32 a0, s32 a1, s32 a2, s32 a3) {
    u8 *beam;

    beam = Beam_FireAtTarget(a0, a1, a2, a3, 0xF0, 0, 0, 7);
    *(s32 *)(beam + 0xA0) = 0xF;
    *(s32 *)(beam + 0xD4) = 0x4000;
    *(s32 *)(beam + 0xA4) = 0x2D;
    *(s32 *)(beam + 0xC8) = 0;
    *(s32 *)(beam + 0xD0) = 0;
    *(s32 *)(beam + 8) &= ~0x200;
}
