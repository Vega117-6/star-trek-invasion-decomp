/** AudioMenu_AdjustVolume @ 0x8007AB24 (FRONTEND.OVL) [confirmed]
 * Partly read: moves the bar (+0x1C) and applies the volume with Snd_SetMasterVolume (effects),
 * Snd_SetCdVolume/Xa_SetVolume (music/voice) and Snd_SetVolume for the preview.
 */
#include "common.h"

typedef struct Sub { u8 pad0[4]; s32 f4; u8 pad8[8]; s32 f10; u8 pad14[4]; s32 f18; u16 cur; s16 max; } Sub;
typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad6[0xA]; Sub *sub; } Ent;
typedef struct Slot { u8 pad0[0xC]; Ent *e0c; u8 pad10[0xC]; Ent *e1c; u8 pad20[0xC]; Ent *e2c; } Slot;
typedef struct Parent { u8 pad0[4]; u8 *items; } Parent;
typedef struct Audio { u8 pad0[4]; s32 sfx; s32 xa1; s32 xa2; u16 vol; u16 mus; u16 amb; } Audio;
typedef struct Menu { u8 pad0[4]; Audio *audio; u8 pad8[8]; s16 sel; u8 step; } Menu;
extern void Snd_SetSfxVolume(u16);
extern void Snd_SetVolume(s32, s32);
extern void Snd_SetCdVolume(u16);
extern void Xa_SetVolume(s32, u16);

void AudioMenu_AdjustVolume(Parent *parent, Menu *menu, s32 delta) {
    Sub *s;
    Audio *a;
    s32 v;

    s = ((Slot *)(parent->items + menu->sel * 16))->e2c->sub;
    a = menu->audio;
    s->cur = s->cur + delta;
    v = (s16)s->cur;
    if (v < 0) {
        s->cur = 0;
    } else if (v >= s->max) {
        s->cur = s->max;
    }
    switch (menu->sel) {
    case 0x59:
        a->vol = ((s->max - (s16)s->cur) * 0x3FFF) / s->max;
        Snd_SetSfxVolume(a->vol);
        Snd_SetVolume(a->sfx, 0xFFFF);
        break;
    case 0x5C:
        a->mus = ((s->max - (s16)s->cur) * 0x7FFF) / s->max;
        Snd_SetCdVolume(a->mus);
        Xa_SetVolume(a->xa1, a->mus);
        break;
    case 0x5F:
        a->amb = ((s->max - (s16)s->cur) * 0x7FFF) / s->max;
        Snd_SetCdVolume(a->amb);
        Xa_SetVolume(a->xa2, a->amb);
        break;
    }
}
