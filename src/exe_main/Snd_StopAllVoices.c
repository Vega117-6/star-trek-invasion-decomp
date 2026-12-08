#include "common.h"
/** Snd_StopAllVoices @ 0x8003E6E8 (SLUS_009.24) [confirmed]
 * Read: loops over the sound's voices (field +0x14) and returns all of them to the free list with key off.
 * Called from Snd_UpdateType2.
 */

extern void Snd_VoiceFreePrepend(void *voice);
extern void Snd_VoiceFreeUnlink(void *voice);
extern u8 D_80069800[];

void Snd_StopAllVoices(s8 *owner) {
    u32 mask;
    s32 i;
    s32 voice;
    u8 *entry;

    mask = 0;
    if (*(s32 *)(owner + 0x14) != -1) {
        i = 0;
        do {
            voice = owner[i + 0x14];
            if (voice != -1) {
                entry = D_80069800 + voice * 0x10;
                *(s32 *)(entry + 4) = 0;
                if (*(s16 *)(entry + 2) != 0) {
                    Snd_VoiceFreeUnlink(entry);
                } else {
                    *(s16 *)(entry + 2) = 1;
                }
                Snd_VoiceFreePrepend(entry);
                mask |= 1 << voice;
                owner[i + 0x14] = -1;
            }
            i++;
        } while (*(s32 *)(owner + 0x14) != -1);
    }
    *(s16 *)(owner + 0xE) = 1;
    *(u16 *)0x1F801D8C = mask;
    *(s16 *)0x1F801D8E = mask >> 16;
}
