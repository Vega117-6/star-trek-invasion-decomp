/** PadConfig_SetLayout @ 0x8008357C (FRONTEND.OVL) [confirmed]
 * Read: hides the previous pad drawing (widgets 0x77/0x79 according to bit 4), saves the layout in +0x10,
 * PadConfig_LoadPadImages and animates widgets 0x70/0x71.
 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[4];
    s32 color;
} BarPart;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xA];
    BarPart *part;
} Widget;

typedef struct {
    u8 pad0[0xC];
    Widget *widget;
} WidgetSlot;

typedef struct {
    u8 pad0[4];
    WidgetSlot *slots;
} Screen;

typedef struct {
    u8 pad0[0x10];
    s16 mode;
    u8 frame;
} Menu;

void PadConfig_LoadPadImages(Screen *screen, Menu *menu, s32 mode);

void PadConfig_SetLayout(Screen *screen, Menu *menu, s32 mode, s32 flags) {
    s32 a;
    s32 b;
    s32 mask;
    BarPart *part;
    WidgetSlot *slot;
    WidgetSlot *end;

    b = 0x77;
    if (menu->mode & 4) {
        b = 0x79;
    }
    screen->slots[b].widget->flags |= 2;
    screen->slots[b + 1].widget->flags |= 2;
    menu->mode = mode;
    PadConfig_LoadPadImages(screen, menu, mode);
    if (mode & 4) {
        a = 0x71;
        b = 0x79;
    } else {
        a = 0x70;
        b = 0x77;
    }
    mask = ~2;
    screen->slots[b].widget->flags &= mask;
    screen->slots[b + 1].widget->flags &= mask;
    if (flags & 2) {
        screen->slots[0x72].widget->part->f10 = 0;
        part = screen->slots[a].widget->part;
        part->f10 = 0;
        part->color = 0;
        menu->frame += 2;
    }
    if (flags & 1) {
        part = screen->slots[0x74 + (mode & 3)].widget->part;
        part->f4 = 0;
        part->color = 0;
        menu->frame += 1;
    }
    slot = &screen->slots[0x7F];
    end = &screen->slots[0x83];
    for (; slot != end; slot++) {
        part = slot->widget->part;
        part->color = 0;
        part->f4 = 0x800000;
    }
    menu->frame += 4;
}
