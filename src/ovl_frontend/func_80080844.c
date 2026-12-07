/** DualKillLimit_Close @ 0x80080844 (FRONTEND.OVL) [guessed]
 * RENAMED (see DualKillLimit_InitCursor): exit animation of the 5 entries of list 0x80093C82.
 */
#include "common.h"

typedef struct { u8 pad[4]; s32 unk4; u8 pad2[0x10]; s32 unk18; s16 unk1C; } WidgetGfx;
typedef struct { u8 pad[4]; u16 flags; u8 pad2[0xA]; WidgetGfx *gfx; } WidgetItemData;
typedef struct { u8 pad[0xC]; WidgetItemData *item; } WidgetEntry;
typedef struct { s32 unk0; WidgetEntry *entries; } Widget;
typedef struct { u8 pad[0x12]; u8 state; } WidgetItem;
extern s16 D_80093C8A;
void DualKillLimit_Close(Widget *w, WidgetItem *it) {
    s16 *idx;
    s32 n;
    s32 y;
    WidgetItemData *d;
    WidgetGfx *g;
    y = 0;
    n = 5;
    idx = &D_80093C8A;
    do {
        d = w->entries[*idx].item;
        d->flags |= 1;
        g = d->gfx;
        idx--;
        n--;
        g->unk18 = y;
        y += 8;
        g->unk4 = -g->unk1C << 16;
    } while (n != 0);
    it->state = 5;
}
