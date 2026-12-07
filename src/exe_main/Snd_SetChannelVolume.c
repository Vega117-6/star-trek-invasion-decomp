/** Snd_SetChannelVolume @ 0x8003EA0C (SLUS_009.24) [confirmed]
 * Read: Pool_FromHandle, driver 0x8004FA68[type](sound, channel) and writes the channel volume (cap 0x80) to
 * channel+1, flag 0x20.
 */
#include "common.h"

typedef struct Channel {
    s32 pad0[3];
    s16 type;
    volatile u16 flags;
} Channel;

extern s32 (*D_8004FA68[])(Channel *, s32);
Channel *Pool_FromHandle();

void Snd_SetChannelVolume(s32 handle, s32 index, s32 volume) {
    Channel *ch;
    u8 *voice;
    u32 v;

    ch = Pool_FromHandle(handle);
    if (ch == 0) return;
    voice = (u8 *)D_8004FA68[ch->type](ch, index);
    if (voice == 0) return;
    if ((ch->flags & 8) == 0) {
        ch->flags |= 0x20;
    }
    v = volume;
    if ((u8)v > 0x80) {
        v = 0x80;
    }
    voice[1] = v;
}
