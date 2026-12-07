/** Snd_UpdateVoiceVolume @ 0x8003EC48 (SLUS_009.24) [confirmed]
 * Read: L/R volume = (volume*master 0x800697E8 >>14)*channel volume*L/R gain >>15, written to the
 * VOICE_00_LEFT_RIGHT registers. Called from Snd_UpdateType0/1/2.
 */
#include "common.h"

extern u16 D_800697E8;
typedef struct SpuVoiceReg { u16 left; u16 right; u8 pad[12]; } SpuVoiceReg;
void Snd_UpdateVoiceVolume(u8 *voice, u8 *src, s32 ch) {
    s32 level;
    u16 right;
    u16 left;
    s32 index;
    level = ((s32)(*(u16 *)(voice + 0x10) * D_800697E8) >> 14) * src[1];
    left = (u32)(level * voice[0x12]) >> 15;
    right = (u32)(level * voice[0x13]) >> 15;
    index = *(s8 *)(voice + ch + 0x14) * 0x10;
    *(u16 *)(0x1F801C00 + index) = left;
    *(u16 *)(0x1F801C02 + index) = right;
}
