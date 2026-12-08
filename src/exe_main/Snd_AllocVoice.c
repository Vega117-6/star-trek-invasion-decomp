#include "common.h"
/** Snd_AllocVoice @ 0x8003E3EC (SLUS_009.24) [confirmed]
 * Read: takes the first voice of the free list 0x800697F8, removes it from its previous owner and assigns it to
 * the sound. Called from Snd_UpdateType0/1/2.
 */

extern void *D_800697F8[];
extern s32 D_800697FC;

s32 Snd_AllocVoice(u8 *owner, s32 channel, s32 pitch) {
    u8 *voice;
    u8 *other;
    u8 bank;

    voice = D_800697F8[0];
    if (voice == NULL) {
        return 0;
    }
    D_800697F8[0] = *(void **)(voice + 0xC);
    if (D_800697F8[0] == NULL) {
        D_800697FC = 0;
    } else {
        *(s32 *)((u8 *)D_800697F8[0] + 8) = 0;
    }
    other = *(u8 **)(voice + 4);
    if (other != NULL) {
        bank = voice[0];
        *(u16 *)(0x1F801D8C + ((s8)bank >> 4) * 2) = 1 << (bank & 0xF);
        if (owner != other) {
            *(s8 *)(other + (s8)voice[1] + 0x14) = -1;
            if (*(s32 *)(other + 0x14) == -1) {
                *(s16 *)(other + 0xE) = 1;
            }
        }
    }
    *(u8 **)(voice + 4) = owner;
    *(s16 *)(voice + 2) = pitch;
    voice[1] = channel;
    *(u8 *)(owner + channel + 0x14) = voice[0];
    return 1;
}
