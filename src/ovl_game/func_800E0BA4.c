/** Tractor_RestartSounds @ 0x800E0BA4 (GAME.OVL) [confirmed]
 * Called from Snd_RestartAllLoops: for the 2 slots 8011e1d0 (stride 200) with an active handle +0x14 (8011e1e4)
 * restarts Snd_PlayAtPosition(ship+0x14,0x39).
 */
#include "common.h"

s32 Snd_PlayAtPosition(u8 *pos, s32 volume);
extern u8 D_8011E1D4;
extern s32 D_8011E1E4[];

void Tractor_RestartSounds(void) {
    s32 i = 0;
    s32 *slot = D_8011E1E4;
    s32 off = 0;

    do {
        if (*slot != 0) {
            *slot = Snd_PlayAtPosition(*(u8 **)((u8 *)&D_8011E1D4 + off) + 0x14, 0x39);
        }
        slot = (s32 *)((u8 *)slot + 0xC8);
        i++;
        off += 0xC8;
    } while (i < 2);
}
