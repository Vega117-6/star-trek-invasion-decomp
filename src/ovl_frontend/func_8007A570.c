/** AudioMenu_Open @ 0x8007A570 (FRONTEND.OVL) [confirmed]
 * Partly read: Pool_Alloc(6) for the context, copies the three current volumes (options +0xA/+0xC/+0xE) into
 * ctx+0x10/12/14 and starts the previews (Snd_Play, Xa_Play); called from Screen_Audio_Handler.
 */
#include "common.h"

typedef struct Hdr { u8 pad0[0xA]; u16 a; u16 b; u16 c; } Hdr;
typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad6[0xA]; struct Sub *sub; } Ent;
typedef struct Sub { u8 pad0[4]; s32 f4; u8 pad8[8]; s32 f10; u8 pad14[4]; s32 f18; } Sub;
typedef struct Slot { u8 pad0[0x1C]; Ent *e1c; u8 pad20[0xC]; Ent *e2c; } Slot;
typedef struct Parent { u8 pad0[4]; u8 *items; u8 pad8[8]; Hdr *hdr; } Parent;
typedef struct Audio { u8 pad0[4]; s32 sfx; s32 xa1; s32 xa2; u16 vol; u16 mus; u16 amb; } Audio;
typedef struct Menu { u8 pad0[4]; Audio *audio; u8 pad8[8]; s16 sel; u8 step; } Menu;

extern Audio *Pool_Alloc(s32);
extern s32 Snd_Play(s32, s32);
extern void Snd_SetSfxVolume(u16);
extern s32 Xa_Play(s32, s32, s32, s32, s32);

void AudioMenu_Open(Parent *parent, Menu *menu) {
    Audio *a;
    Ent *e;
    Sub *s;

    a = Pool_Alloc(6);
    a->xa2 = 0;
    a->xa1 = 0;
    a->sfx = 0;
    a->vol = parent->hdr->a;
    a->mus = parent->hdr->b;
    a->amb = parent->hdr->c;
    menu->audio = a;
    switch (menu->sel) {
    case 0x59:
        Snd_SetSfxVolume(a->vol);
        a->sfx = Snd_Play(14, 15);
        break;
    case 0x5C:
        a->xa1 = Xa_Play(0x3B, a->mus, 1, 0, 1);
        break;
    case 0x5F:
        a->xa2 = Xa_Play(0x132, a->amb, 1, 0, 0);
        break;
    }
    e = ((Slot *)(parent->items + menu->sel * 16))->e1c;
    s = e->sub;
    e->flags |= 1;
    s->f18 = 30;
    s->f10 = 0;
    s = ((Slot *)(parent->items + menu->sel * 16))->e2c->sub;
    s->f18 = 35;
    s->f4 = 0x800000;
    menu->step += 2;
}
