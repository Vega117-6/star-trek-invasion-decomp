#include "common.h"
/** Snd_StartType2 @ 0x8003FA78 (SLUS_009.24) [confirmed]
 * Entry 2 of table 0x8004FA50: data node with up to 4 samples (offsets +8/+0xA/+0xC/+0xE of the bank entry) and
 * delays +0x14..+0x17, flag 2 or 4, callback +0x18 = 0x8003FBBC.
 */

struct SndBank {
    u8 pad00[0x14];
    u8 *base;
};

struct SndSpec {
    u8 pad00[8];
    s16 offA;
    s16 offB;
    s16 offC;
    s16 offD;
    u8 flagA;
    u8 volA;
    u8 volB;
    u8 volC;
};

struct SndVoice {
    s32 pad00;
    u8 *startPtr;
    u8 *endPtr;
    u8 *ptr0C;
    u8 *ptr10;
    u8 flag14;
    u8 vol15;
    u8 vol16;
    u8 vol17;
};

struct SndTrack {
    u8 pad00[0x0E];
    u16 flags;
    u8 pad10[0x14 - 0x10];
    s32 index14;
    void (*updateFn)(void);
    struct SndVoice *voice;
};

extern void *Pool_Alloc(s32 size);
extern void Snd_UpdateType2(void);

s32 Snd_StartType2(struct SndBank *bank, struct SndSpec *spec, struct SndTrack *track) {
    struct SndVoice *voice;
    u8 *flagPtr;
    voice = Pool_Alloc(5);
    if (voice == NULL) {
        return 0;
    }
    flagPtr = &spec->flagA;
    track->index14 = -1;
    voice->startPtr = bank->base + spec->offA * 8;
    voice->endPtr = bank->base + spec->offB * 8;
    voice->flag14 = 0;
    voice->vol15 = spec->volA;
    if (spec->offC == -1) {
        voice->vol17 = 0xFF;
        voice->vol16 = 0xFF;
    } else {
        voice->ptr0C = bank->base + spec->offC * 8;
        voice->vol16 = spec->volB;
        if (spec->offD == -1) {
            voice->vol17 = 0xFF;
        } else {
            voice->ptr10 = bank->base + spec->offD * 8;
            voice->vol17 = spec->volC;
        }
    }
    if (*flagPtr == 0) {
        track->flags |= 4;
    } else {
        track->flags |= 2;
    }
    track->voice = voice;
    track->updateFn = Snd_UpdateType2;
    return 1;
}
