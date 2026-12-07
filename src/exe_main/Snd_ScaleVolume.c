/** Snd_ScaleVolume @ 0x8003EB30 (SLUS_009.24) [confirmed]
 * Read: volume +0x10 = volume * factor >> 7, flag 0x20. Called from Snd_SetVoice3D.
 */
#include "common.h"

void *Pool_FromHandle(s32);

void Snd_ScaleVolume(s32 arg0, s32 arg1) {
    u8 *voice = Pool_FromHandle(arg0);

    if (voice != NULL) {
        if (!(*(volatile u16 *)(voice + 0xE) & 0x8)) {
            *(u16 *)(voice + 0xE) = *(u16 *)(voice + 0xE) | 0x20;
        }
        *(u16 *)(voice + 0x10) = (u16) ((s32) (*(u16 *)(voice + 0x10) * (u16) arg1) >> 7);
    }
}
