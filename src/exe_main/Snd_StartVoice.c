/** Snd_StartVoice @ 0x8003E4C4 (SLUS_009.24) [confirmed]
 * Read: computes left/right volumes from the master 0x800697E8, writes the SPU voice registers
 * (VOICE_00_LEFT_RIGHT + index*16), ADSR and ADPCM address. Called from Snd_UpdateType0/1/2.
 */
#include "common.h"

typedef struct { s16 a; s16 busy; u8 pad[12]; } Voice;
typedef struct {
    u16 masterVol;
    u16 pad2;
    u16 keyOn[10];
    Voice voices[24];
} SndState;
extern SndState D_800697E8[];
extern u8 *D_80069990;

void Snd_VoiceFreeAppend(void *node);

void Snd_StartVoice(u8 *voice, u8 *src, s32 ch)
{
    s32 level;
    u16 right;
    u16 left;
    s32 index;
    s32 idx;
    u16 addr;
    SndState *st;
    u16 *keys;
    Voice *vp;
    Voice *vs;

    level = ((s32)(*(u16 *)(voice + 0x10) * D_800697E8[0].masterVol) >> 14) * src[1];
    left = (u32)(level * voice[0x12]) >> 15;
    right = (u32)(level * voice[0x13]) >> 15;
    idx = *(s8 *)(voice + ch + 0x14);
    st = D_800697E8;
    addr = *(u16 *)(D_80069990 + src[0] * 8 + 4);
    index = idx * 0x10;
    *(u16 *)(0x1F801C00 + index) = left;
    *(u16 *)(0x1F801C02 + index) = right;
    *(u16 *)(0x1F801C04 + index) = *(u16 *)(src + 4);
    *(u16 *)(0x1F801C0A + index) = 0;
    *(u16 *)(0x1F801C06 + index) = addr << 3;
    *(u16 *)(0x1F801C08 + index) = 0x80FF;
    *(u16 *)(0x1F801C0E + index) = *(u16 *)(src + 6);
    keys = st->keyOn;
    keys[idx >> 4] |= 1 << (idx & 0xF);
    vs = st->voices;
    vp = &vs[idx];
    if (vp->busy != 0) {
        Snd_VoiceFreeAppend(vp);
    }
}
