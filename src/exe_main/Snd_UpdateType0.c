/** Snd_UpdateType0 @ 0x8003F7EC (SLUS_009.24) [confirmed]
 * Read: callback +0x18 for type 0 sounds: flag 0x10 stops, flag 8 Snd_AllocVoice+Snd_StartVoice, flag 0x20
 * updates the volume.
 */
#include "common.h"

typedef struct Owner { u8 pad[0xE]; volatile u16 flags; u8 pad2[0xC];  u8 *slot; } Owner;
typedef struct Entry { u16 a; volatile u16 b; u32 c; } Entry;
extern void Snd_StopVoice(Owner *owner, s32 slot);
extern s32 Snd_AllocVoice(Owner *owner, s32 channel, s32 pitch);
extern void Snd_StartVoice(Owner *owner, u8 *slot, s32 flag);
extern void Snd_UpdateVoiceVolume(Owner *owner, u8 *slot, s32 flag);
extern Entry *D_80069990;

void Snd_UpdateType0(Owner *owner) {
    u8 *slot = owner->slot;

    if (owner->flags & 0x10) {
        Snd_StopVoice(owner, 0);
    } else if (owner->flags & 8) {
        if (Snd_AllocVoice(owner, 0, ((D_80069990[slot[0]].b >> 1) ^ 1) & 1) == 1) {
            Snd_StartVoice(owner, slot, 0);
        } else {
            owner->flags = 1;
        }
    }
    if (owner->flags & 0x20) {
        Snd_UpdateVoiceVolume(owner, slot, 0);
    }
}
