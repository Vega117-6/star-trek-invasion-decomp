/** AudioMenu_Close @ 0x8007A6FC (FRONTEND.OVL) [confirmed]
 * Partly read: exit animations of the entries, Snd_Stop and Cd_Cancel to stop the previews, Snd_SetMasterVolume
 * (sound effects volume) and Xa_Play of the menu music; called from Screen_Audio_Handler.
 */
#include "common.h"

typedef struct Sub { u8 pad0[4]; s32 f4; u8 pad8[8]; s32 f10; u8 pad14[4]; s32 f18; s16 f1C; s16 max; } Sub;
typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad6[0xA]; Sub *sub; } Ent;
typedef struct Slot { u8 pad0[0xC]; Ent *e0c; u8 pad10[0xC]; Ent *e1c; u8 pad20[0xC]; Ent *e2c; } Slot;
typedef struct Hdr { u8 pad0[0xA]; u16 a; u16 b; u16 c; } Hdr;
typedef struct Parent { u8 pad0[4]; u8 *items; u8 pad8[8]; Hdr *hdr; u8 pad14[0xC]; s32 f20; } Parent;
typedef struct Audio { u8 pad0[4]; s32 sfx; s32 xa1; s32 xa2; u16 vol; u16 mus; u16 amb; } Audio;
typedef struct Menu { u8 pad0[4]; Audio *audio; u8 pad8[8]; s16 sel; u8 step; } Menu;
extern s16 D_80093948[];
extern void Snd_Stop(s32);
extern void Cd_Cancel(s32);
extern void Snd_SetSfxVolume(u16);
extern void Pool_Free(void *);
extern s32 Xa_Play(s32, u16, s32, s32, s32);

void AudioMenu_Close(Parent *parent, Menu *menu) {
    Audio *a;
    Sub *s;
    Ent *e;
    s32 i;

    s = ((Slot *)(parent->items + menu->sel * 16))->e2c->sub;
    s->f18 = 5;
    s->f4 = 0;
    e = ((Slot *)(parent->items + menu->sel * 16))->e1c;
    e->flags |= 1;
    s = e->sub;
    s->f18 = 0;
    s->f10 = -s->max << 16;
    for (i = 1; i <= D_80093948[0]; i++) {
        e = ((Slot *)(parent->items + D_80093948[i] * 16))->e0c;
        e->flags |= 1;
        s = e->sub;
        s->f18 = 10;
        s->f10 = -s->max << 16;
    }
    e = *(Ent **)(parent->items + 0x58C);
    e->flags |= 1;
    s = e->sub;
    s->f18 = 0x14;
    s->f4 = 0;
    s->f10 = 0;
    e = *(Ent **)(parent->items + 0x57C);
    e->flags |= 1;
    s = e->sub;
    s->f18 = 0x1E;
    s->f4 = -s->f1C << 16;
    a = menu->audio;
    menu->step = 6;
    Snd_Stop(a->sfx);
    Cd_Cancel(a->xa1);
    Cd_Cancel(a->xa2);
    Snd_SetSfxVolume(parent->hdr->a);
    Pool_Free(menu->audio);
    parent->f20 = Xa_Play(0x2F, parent->hdr->b, 1, 0, 1);
}
