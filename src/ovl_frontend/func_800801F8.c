/** SplitScreenMenu_Close @ 0x800801F8 (FRONTEND.OVL) [confirmed]
 * Partly read: exit animation of six screen 15 widgets (offsets 0xF1C..0xF6C) with counter +0x12.
 */
#include "common.h"

typedef struct Slot {
    s32 pad0;
    s32 x;
    s32 pad8;
    s32 padC;
    s32 y;
    s32 pad14;
    s32 mode;
    s16 w;
    s16 h;
} Slot;
typedef struct Widget {
    s32 pad0;
    u16 flags;
    u16 pad6;
    s32 pad8;
    s32 padC;
    Slot *slot;
} Widget;
typedef struct Menu {
    s32 pad0;
    u8 *base;
} Menu;
typedef struct Counter {
    u8 pad[0x12];
    u8 count;
} Counter;

void SplitScreenMenu_Close(Menu *menu, Counter *cnt) {
    Widget *w;
    Slot *s;

    w = *(Widget **)(menu->base + 0xF5C);
    s = w->slot;
    s->mode = 0; s->x = 0; s->y = 0;
    w->flags |= 1;
    cnt->count++;
    w = *(Widget **)(menu->base + 0xF6C);
    s = w->slot;
    s->mode = 0; s->x = 0; s->y = 0;
    w->flags |= 1;
    cnt->count++;
    w = *(Widget **)(menu->base + 0xF3C);
    s = w->slot;
    s->mode = 8; s->y = -s->h << 16;
    w->flags |= 1;
    cnt->count++;
    w = *(Widget **)(menu->base + 0xF4C);
    s = w->slot;
    s->mode = 8; s->y = -s->h << 16;
    w->flags |= 1;
    cnt->count++;
    w = *(Widget **)(menu->base + 0xF2C);
    w->flags |= 1;
    s = w->slot;
    s->mode = 0x10; s->x = 0; s->y = 0;
    w->flags |= 1;
    cnt->count++;
    w = *(Widget **)(menu->base + 0xF1C);
    s = w->slot;
    s->mode = 0x18; s->x = -s->w << 16;
    w->flags |= 1;
    cnt->count++;
}
