/** PadConfig_Open @ 0x80083778 (FRONTEND.OVL) [confirmed]
 * Screen 12: chooses the pad to configure (0x80093DA0: 0/1, 2 = single pad), reads the pad type (0x80056B90/92,
 * 7 = analog) and forces bit 4 of the layout in option +8/+9, then loads the images
 */
#include "common.h"

typedef struct {
    u8 pad0[0x18];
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
    u8 pad0[8];
    signed char mode[4];
} PadInfo;

typedef struct {
    u8 pad0[4];
    WidgetSlot *slots;
    u8 pad8[8];
    PadInfo *info;
} Screen;

typedef struct {
    u8 pad0[0x10];
    s16 mode;
    u8 frame;
} Menu;

extern s32 D_80093DA0;
extern s16 D_80056B90;
extern s16 D_80056B92;
void Pad_Read(s32 port);
void PadConfig_LoadPadImages(Screen *screen, Menu *menu, s32 mode);

s16 *PadConfig_Open(Screen *screen, Menu *menu) {
    s32 port;
    s16 *type;
    s32 mode;
    s32 mask;
    s32 a;
    s32 b;

    port = D_80093DA0;
    if (port == 1) {
        type = &D_80056B92;
        screen->slots[0x83].widget->flags |= 2;
    } else {
        type = &D_80056B90;
        screen->slots[0x84].widget->flags |= 2;
        if (port == 2) {
            screen->slots[0x83].widget->flags |= 2;
            D_80093DA0 = 0;
        }
    }
    Pad_Read(port);
    if (*type == 7) {
        screen->info->mode[D_80093DA0] |= 4;
    } else {
        screen->info->mode[D_80093DA0] &= 3;
    }
    mode = screen->info->mode[D_80093DA0];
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
    screen->slots[0x72].widget->part->color = 8;
    screen->slots[a].widget->part->color = 8;
    screen->slots[0x74 + (mode & 3)].widget->part->color = 8;
    menu->frame += 3;
    return type;
}
