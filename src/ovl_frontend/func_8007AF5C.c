#include "common.h"
/** AudioMenu_AnimSlider @ 0x8007AF5C (FRONTEND.OVL) [confirmed]
 * Partly read: animation callback that moves the widget with Tween_ApplyPosition/Brightness and attaches the
 * primitives of the linked bar; plays Snd_Play when it arrives.
 */

typedef struct Sprite {
    u8 pad0[8];
    u16 x8;
    u16 yA;
    u8 padC[4];
    u16 x10;
    u16 y12;
    u8 pad14[4];
    u16 x18;
    u16 y1A;
    u16 h1C;
    u16 h1E;
    u16 x20;
    u16 y22;
} Sprite;

typedef struct Tween {
    u8 pad0[0x18];
    s32 active;
    u8 pad1C[4];
    struct Group *link;
} Tween;

typedef struct Group {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    Sprite *items[2];
    Tween *tween;
    u8 pad14[0xA];
    u16 h1E;
} Group;

typedef struct Holder { u8 pad[0xC]; Group *group; } Holder;

typedef struct Menu { u8 pad[0x4C]; s32 sel; } Menu;
typedef struct Item { u8 pad[0x12]; u8 pending; } Item;

extern void Snd_Play(s32, s32);
extern s32 Tween_ApplyBrightness(Sprite *, void *);
extern s32 Tween_ApplyPosition(Sprite *, Tween *);

void AudioMenu_AnimSlider(Menu *menu, Item *item, Group *group) {
    Tween *tween;
    Sprite *src;
    Sprite *dst;
    Sprite *ref;
    s16 y;
    u16 v;

    tween = group->tween;
    src = group->items[menu->sel];
    if (Tween_ApplyPosition(src, tween) == 1) {
        item->pending--;
    } else if ((group->flags & 1) && tween->active == 0) {
        Snd_Play(0xD5, 0xF);
        group->flags &= 0xFFFE;
    }
    group = ((Holder *)tween->link)->group;
    dst = group->items[menu->sel];
    ref = (Sprite *)group->tween;
    if (Tween_ApplyBrightness(dst, ref) == 1) {
        item->pending--;
    }
    v = src->x8;
    dst->x18 = v;
    dst->x8 = v;
    v = src->x10;
    dst->x20 = v;
    dst->x10 = v;
    y = (src->yA + ref->h1C) - ((s16)group->h1E >> 1);
    dst->y12 = y;
    dst->yA = y;
    y = group->h1E + y;
    dst->y22 = y;
    dst->y1A = y;
}
