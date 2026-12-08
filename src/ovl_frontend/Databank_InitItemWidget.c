#include "common.h"
/** Databank_InitItemWidget @ 0x8007DC54 (FRONTEND.OVL) [confirmed]
 * Init of widgets 148/149/298/508 = the four entries 0x94/0x95/0x12A/0x1FC of screen 8 (different delay for
 * widget+0x950/0x12A0/0x1FC0), slide from bottom, WidgetAnim_PositionSelectable.
 */

typedef struct Sprite {
    u8 pad0[0x20];
    s32 x;
    s32 y;
    s32 z;
} Sprite;

typedef struct Widget {
    u8 pad0[4];
    u16 flags;
    u8 pad6[6];
    struct Widget *child;
    Sprite *sprite;
    void *anim;
} Widget;

typedef struct Menu {
    u8 pad0[4];
    u8 *items;
} Menu;

typedef struct Page {
    u8 pad0[0x12];
    u8 count;
} Page;

void Tween_InitSlideFromBottom(Widget *w, Sprite *s, s32 a, s32 delay);
void Widget_AddHighlight(Menu *menu, Widget *w);
extern s32 WidgetAnim_PositionSelectable;

void Databank_InitItemWidget(Menu *menu, Page *page, Widget *item) {
    Widget *w;
    Sprite *s;
    u8 *base; u8 *saved;
    s32 delay; s32 extra;

    w = item->child;
    base = menu->items; saved = base;
    s = w->sprite;
    delay = 0x14;
    if (item == (Widget *)(base + 0x950)) {
        delay = 0x1E;
        base = 0;
    }
    base = saved; if (item == (Widget *)(base + 0x12A0)) {
        delay += 0x14;
    }
    if (item == (Widget *)(base + 0x1FC0)) {
        delay += 0x1E;
    }
    Tween_InitSlideFromBottom(w, s, 0xA, delay);
    Widget_AddHighlight(menu, item);
    s->x = 0x800000;
    s->y = 0xF80000;
    s->z = 0x60000;
    w->anim = &WidgetAnim_PositionSelectable;
    w->flags |= 1;
    page->count++;
}
