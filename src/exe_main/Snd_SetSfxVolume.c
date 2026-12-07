/** Snd_SetSfxVolume @ 0x8003E908 (SLUS_009.24) [confirmed]
 * RENAMED: stores the EFFECTS volume in 0x800697E8 (cap 0x7FFF), multiplied into each voice's volume by
 * Snd_StartVoice. The callers are AudioMenu_AdjustVolume and PauseMenu_OnSfxVolume, not a global master.
 */
#include "common.h"

extern s16 D_800697E8;
void Snd_SetSfxVolume(u32 v) {
    if ((v >> 15) & 1) {
        v = 0x7FFF;
    }
    D_800697E8 = v;
}
