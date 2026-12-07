/** Snd_SetPitch @ 0x8003E960 (SLUS_009.24) [confirmed]
 * Read: Pool_FromHandle, driver 0x8004FA68[type], Snd_CalcPitch(note) and marks the channel modified
 * (0x40<<channel). Called from engines and weapons.
 */
#include "common.h"

typedef struct Channel {
    s32 pad0[3];
    s16 type;
    volatile u16 flags;
} Channel;

extern s32 (*D_8004FA68[])(Channel *, s32);
Channel *Pool_FromHandle();
void Snd_CalcPitch();

void Snd_SetPitch(s32 handle, s32 index, s32 pitch) {
    Channel *ch;
    s32 voice;

    ch = Pool_FromHandle(handle);
    if (ch == 0) return;
    voice = D_8004FA68[ch->type](ch, index);
    if (voice == 0) return;
    if ((ch->flags & 8) == 0) {
        ch->flags |= 0x40 << index;
    }
    Snd_CalcPitch(voice, (s16)pitch);
}
