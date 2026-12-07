/** DualVessel_ShowStatBars @ 0x80082BEC (FRONTEND.OVL) [confirmed]
 * Read: stretches the 4 bars according to the ship's values (table 0x80093D1C, step 0x30) with delay param_4.
 */
#include "common.h"

extern s32 D_80093CD8[][4];
extern s16 D_80093D1C[][24];

typedef struct {
    u8 pad0[4];
    s32 value;
    u8 pad8[0x10];
    s32 color;
    s16 max;
} StatBar;

typedef struct {
    u8 pad0[0x10];
    StatBar *bar;
} BarWidget;

typedef struct {
    u8 pad0[0xC];
    BarWidget *widget;
} WidgetSlot;

typedef struct {
    u8 pad0[4];
    WidgetSlot *slots;
} Screen;

typedef struct {
    u8 pad0[4];
    s32 *ships;
    u8 pad8[0xA];
    u8 frame;
} VesselMenu;

void DualVessel_ShowStatBars(Screen *screen, VesselMenu *menu, s32 player, s32 color) {
    s16 *stat;
    s32 i;
    StatBar *bar;
    s32 v;
    i = 0;
    stat = D_80093D1C[menu->ships[player + 4]];
    do {
        bar = screen->slots[D_80093CD8[player][i]].widget->bar;
        bar->color = color;
        v = ((((bar->max * *stat) << 16) / 10 + 0x8000) & 0xFFFF0000) - (bar->max << 16);
        if (v > 0) {
            v = 0;
            bar++;
            bar--;
        }
        bar->value = v;
        stat++;
        i++;
    } while (i != 4);
    menu->frame += 4;
}
