/** DualAiMenu_StepBack2 @ 0x80081750 (FRONTEND.OVL) [guessed]
 * RENAMED from StepAnimD: reverse step of StepForward2 (state 3 going down).
 */
#include "common.h"

typedef struct Sub {
    s32 base;
    s32 pos;
    u8 pad8[0x1C];
    s32 speed;
} Sub;
typedef struct Inner {
    u8 pad0[0x10];
    Sub *sub;
} Inner;
typedef struct Obj {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xA];
    Sub *sub;
    u8 pad14[4];
    Inner *inner;
    s16 val;
} Obj;
typedef struct Entry {
    u8 pad0[0xC];
    Obj *obj;
} Entry;
typedef struct Menu {
    u8 pad0[4];
    u8 *ents;
} Menu;
typedef struct Item {
    u8 pad0[0x10];
    s16 key;
    u8 step;
} Item;

extern s16 D_80093C94[];

void DualAiMenu_StepBack2(Menu *menu, Item *item) {
    s16 *p;
    Obj *obj;
    Sub *sub;

    p = D_80093C94;
    while (*p++ != item->key) {
    }
    obj = ((Entry *)(menu->ents + *p * 16))->obj;
    obj->flags |= 1;
    sub = obj->inner->sub;
    sub->pos = sub->base + 0x200000;
    item->step++;
    obj = *(Obj **)(menu->ents + 0x10DC);
    obj->sub->speed = 0x800000;
    item->step++;
    sub = obj->inner->sub;
    sub->pos = sub->base + 0x200000;
    item->step++;
    obj = *(Obj **)(menu->ents + 0x10EC);
    sub = obj->sub;
    sub->pos = obj->val << 16;
    item->step++;
    sub->speed = 0x200000;
    item->step++;
}
