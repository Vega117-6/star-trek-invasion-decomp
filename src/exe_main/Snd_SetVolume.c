#include "common.h"
/** Snd_SetVolume @ 0x8003EAC4 (SLUS_009.24) [confirmed]
 * Read: writes the sound volume (<=0x2000) to +0x10 and flag 0x20. Only caller: AudioMenu_AdjustVolume.
 */

void *Pool_FromHandle(s32 handle);

void Snd_SetVolume(s32 handle, s32 volume) {
    u8 *obj = Pool_FromHandle(handle);
    volatile u16 *flags;

    if (obj != NULL) {
        flags = (volatile u16 *)(obj + 0xE);
        if (!(*flags & 8)) {
            *flags = *flags | 0x20;
        }
        if ((u16)volume < 0x2001) {
            *(s16 *)(obj + 0x10) = volume;
        }
    }
}
