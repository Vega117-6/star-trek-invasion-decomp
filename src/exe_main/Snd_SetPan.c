/** Snd_SetPan @ 0x8003EBA0 (SLUS_009.24) [confirmed]
 * Read: Snd_ApplyPan(sound, pan) and flag 0x20. Called from Snd_SetVoice3D and Snd_UpdateWarbleLoop.
 */
#include "common.h"

void *Pool_FromHandle(s32 handle);
void Snd_ApplyPan(void *obj, s32 pan);

void Snd_SetPan(s32 handle, s32 pan) {
    u8 *obj = Pool_FromHandle(handle);
    volatile u16 *flags;

    if (obj != NULL) {
        flags = (volatile u16 *)(obj + 0xE);
        if (!(*flags & 8)) {
            *flags = *flags | 0x20;
        }
        Snd_ApplyPan(obj, pan);
    }
}
