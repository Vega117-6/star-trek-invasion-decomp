#include "common.h"
/** Snd_UpdateType1 @ 0x8003F95C (SLUS_009.24) [confirmed]
 * Read: like type 0, but the sample comes from node +0x1C+4 and handles pitch (Snd_UpdateVoicePitch).
 */

typedef struct Owner { u8 pad[0xE]; volatile u16 flags; u8 pad2[0xC]; u8 *base; } Owner;
typedef struct Entry { u16 a; volatile u16 b; u32 c; } Entry;
extern void Snd_StopVoice(Owner *owner, s32 slot);
extern s32 Snd_AllocVoice(Owner *owner, s32 channel, s32 pitch);
extern void Snd_StartVoice(Owner *owner, u8 *slot, s32 flag);
extern void Snd_UpdateVoiceVolume(Owner *owner, u8 *slot, s32 flag);
extern void Snd_UpdateVoicePitch(Owner *owner, u8 *slot, s32 flag);
extern Entry *D_80069990;

void Snd_UpdateType1(Owner *owner) {
    u8 *base = owner->base;
    u8 *slot = base + 4;

    if (owner->flags & 0x10) {
        Snd_StopVoice(owner, 0);
    } else if (owner->flags & 8) {
        if (Snd_AllocVoice(owner, 0, ((D_80069990[base[4]].b >> 1) ^ 1) & 1) == 1) {
            Snd_StartVoice(owner, slot, 0);
        } else {
            owner->flags = 1;
        }
    }
    if (owner->flags & 0x20) {
        Snd_UpdateVoiceVolume(owner, slot, 0);
    }
    if (owner->flags & 0x40) {
        Snd_UpdateVoicePitch(owner, slot, 0);
    }
}
