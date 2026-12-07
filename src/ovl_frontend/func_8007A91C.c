/** AudioMenu_MoveCursor @ 0x8007A91C (FRONTEND.OVL) [confirmed]
 * Partly read: on the entry left (0x59/0x5C/0x5F) stops the preview (Snd_Stop/Cd_Cancel), Menu_CycleItem and
 * starts the preview of the new entry with Snd_Play/Xa_Play.
 */
#include "common.h"

typedef struct Sub { u8 pad0[4]; s32 f4; u8 pad8[8]; s32 f10; u8 pad14[4]; s32 f18; s16 f1C; s16 max; } Sub;
typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad6[0xA]; Sub *sub; } Ent;
typedef struct Slot { u8 pad0[0xC]; Ent *e0c; u8 pad10[0xC]; Ent *e1c; u8 pad20[0xC]; Ent *e2c; } Slot;
typedef struct Parent { u8 pad0[4]; u8 *items; } Parent;
typedef struct Audio { u8 pad0[4]; s32 sfx; s32 xa1; s32 xa2; u16 vol; u16 mus; u16 amb; } Audio;
typedef struct Menu { u8 pad0[4]; Audio *audio; u8 pad8[8]; s16 sel; u8 step; } Menu;
extern s16 D_80093948[];
extern void Snd_Stop(s32);
extern void Cd_Cancel(s32);
extern s16 Menu_CycleItem(s16 *, s32, s32, Sub *);
extern s32 Snd_Play(s32, s32);
extern s32 Xa_Play(s32, s32, s32, s32, s32);

void AudioMenu_MoveCursor(Parent *parent, Menu *menu, s32 dir) {
    Audio *a;
    s16 sel;
    Sub *s;
    Sub *t;

    sel = menu->sel;
    a = menu->audio;
    switch (sel) {
    case 0x59:
        Snd_Stop(a->sfx);
        a->sfx = 0;
        break;
    case 0x5C:
        Cd_Cancel(a->xa1);
        a->xa1 = 0;
        break;
    case 0x5F:
        Cd_Cancel(a->xa2);
        a->xa2 = 0;
        break;
    }
    s = ((Slot *)(parent->items + sel * 16))->e1c->sub;
    s->f10 = -s->max << 16;
    s = ((Slot *)(parent->items + sel * 16))->e2c->sub;
    s->f18 = 5;
    s->f4 = 0;
    sel = Menu_CycleItem(D_80093948, sel, dir, s);
    switch (sel) {
    case 0x59:
        a->sfx = Snd_Play(14, 15);
        break;
    case 0x5C:
        a->xa1 = Xa_Play(0x3B, a->mus, 1, 0, 1);
        break;
    case 0x5F:
        a->xa2 = Xa_Play(0x132, a->amb, 1, 0, 0);
        break;
    }
    s = ((Slot *)(parent->items + sel * 16))->e1c->sub;
    s->f10 = 0;
    s = ((Slot *)(parent->items + sel * 16))->e2c->sub;
    s->f18 = 5;
    s->f4 = 0x800000;
    menu->step = 4;
    menu->sel = sel;
}
