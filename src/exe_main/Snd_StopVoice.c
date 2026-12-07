/** Snd_StopVoice @ 0x8003E614 (SLUS_009.24) [confirmed]
 * Read: writes SPU_VOICE_KEY_OFF for the voice bit and returns the voice to the free list
 * (Snd_VoiceFreePrepend/Unlink).
 */
#include "common.h"

extern void Snd_VoiceFreePrepend(void *voice);
extern void Snd_VoiceFreeUnlink(void *voice);
extern u8 D_80069800[];

void Snd_StopVoice(s8 *owner, s32 slot) {
    s32 voice;
    u8 *entry;

    voice = (s8)(owner + slot)[0x14];
    if (voice != -1) {
        *(u16 *)(0x1F801D8C + ((voice >> 4) * 2)) = 1 << (voice & 0xF);
        entry = D_80069800 + voice * 0x10;
        *(s32 *)(entry + 4) = 0;
        if (*(s16 *)(entry + 2) != 0) {
            Snd_VoiceFreeUnlink(entry);
        } else {
            *(s16 *)(entry + 2) = 1;
        }
        Snd_VoiceFreePrepend(entry);
        (owner + slot)[0x14] = -1;
    }
    if (*(s32 *)(owner + 0x14) == -1) {
        *(s16 *)(owner + 0xE) = 1;
    }
}
