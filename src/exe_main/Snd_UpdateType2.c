#include "common.h"
/** Snd_UpdateType2 @ 0x8003FBBC (SLUS_009.24) [confirmed]
 * Read: starts up to 4 layers when the delay reaches 0 (Snd_AllocVoice/Snd_StartVoice per layer),
 * Snd_StopAllVoices on flag 0x10, volume and pitch per layer.
 */

typedef struct SndSlot { u8 pad[0x14]; u8 cnt[4]; } SndSlot;
typedef struct Chan { s32 pad0; u8 *ent[4]; u8 cnt[4]; } Chan;
typedef struct Snd { u8 pad[0xE]; volatile u16 flags; u8 pad2[4]; s8 voice[8]; Chan *chan; } Snd;
typedef struct SndDef { u16 a; volatile u16 b; u32 c; } SndDef;
extern SndDef *D_80069990;
s32 Snd_AllocVoice(Snd *, s32, s32);
void Snd_StartVoice(Snd *, u8 *, s32);
void Snd_StopAllVoices(void);
void Snd_UpdateVoicePitch(Snd *, u8 *, s32);
void Snd_UpdateVoiceVolume(Snd *, u8 *, s32);

void Snd_UpdateType2(Snd *snd) {
    s32 i, r;
    Chan *chan = snd->chan;
    if (snd->flags & 0x10) {
        Snd_StopAllVoices();
    } else if (snd->flags & 0xE) {
        s32 ff;
        i = 0;
        ff = 0xFF;
        for (; i != 4; i++) {
            u8 c = chan->cnt[i];
            if (c != 0) {
                if (c != ff) {
                    chan->cnt[i] = c - 1;
                    break;
                }
            } else {
                chan->cnt[i] = ff;
                r = ((D_80069990[*chan->ent[i]].b >> 1) ^ 1) & 1;
                if (Snd_AllocVoice(snd, i, r) == 1) {
                    Snd_StartVoice(snd, chan->ent[i], i);
                }
            }
        }
        if (*(s32 *)chan->cnt == -1) {
            snd->flags &= 0xFFF9;
        }
    }
    if (snd->flags & 0x20) {
        s32 none, n;
        i = 0;
        none = -1;
        n = 4;
        for (; i != n; i++) {
            if (snd->voice[i] != none) {
                Snd_UpdateVoiceVolume(snd, chan->ent[i], i);
            }
        }
    }
    if (snd->flags & 0x3C0) {
        s32 bit, none, n;
        i = 0;
        bit = 0x40;
        none = -1;
        n = 4;
        for (; i != n; i++) {
            if (((s16)snd->flags & (bit << i)) && snd->voice[i] != none) {
                Snd_UpdateVoicePitch(snd, chan->ent[i], i);
            }
        }
    }
}
