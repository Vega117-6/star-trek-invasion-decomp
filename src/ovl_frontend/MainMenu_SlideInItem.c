#include "common.h"
/** MainMenu_SlideInItem @ 0x800863D0 (FRONTEND.OVL) [confirmed]
 * Read: Widget_AddHighlight, depth 16000, WidgetAnim_Position, delay param_4 and slide from left or right
 * according to param_3; called from Screen_MainMenu_Handler and Screen_CampaignMenu_Handler.
 */

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC[3];
    s32 x18;
    u16 x1C;
    u16 x1E;
} AnimTarget;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u16 speed;
    u8 pad8[8];
    AnimTarget *target;
    void *anim;
    u8 pad18[4];
    s16 width;
    u16 height;
} Widget;

typedef struct {
    u8 pad0[0xC];
    Widget *widget;
} MenuItem;

typedef struct {
    u8 pad0[4];
    MenuItem *items;
} Menu;

s32 Widget_AddHighlight();
extern s32 WidgetAnim_Position;

void MainMenu_SlideInItem(void *menu, s32 index, s32 fromLeft, s32 param) {
    s32 offset;
    u16 flags;
    u16 height;
    MenuItem *item;
    Widget *w;
#define t ((AnimTarget *)menu)

    item = ((Menu *)menu)->items;
    do { } while (0);
    index <<= 4;
    item = (MenuItem *)((u8 *)item + index);
    Widget_AddHighlight(menu, item);
    w = item->widget;
    flags = w->flags;
    menu = w->target;
    index = (u16)w->width;
    w->speed = 0x3E80;
    w->anim = &WidgetAnim_Position;
    flags |= 1;
    w->flags = flags;
    do { do { t->x1C = index; } while (0); } while (0);
    height = w->height;
    t->x18 = param;
    t->x1E = height;
    t->x0 = 0;
    if (fromLeft == 0) {
        offset = -w->width;
    } else {
        offset = w->width;
    }
    t->x4 = offset << 16;
    t->x8 = (w->width << 16) / 20;
    menu = (u8 *)menu + 0xC;
    t->x8 = 0;
    t->x4 = 0;
    do { } while (0);
    t->x0 = 0;
}
