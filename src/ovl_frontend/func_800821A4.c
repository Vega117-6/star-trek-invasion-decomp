/** DualArenaMenu_InitPanelWidget @ 0x800821A4 (FRONTEND.OVL) [confirmed]
 * Read: WidgetAnim_Size, Tween_InitGrow(8,8), Widget_SetAnchor(0,1); panel (widget 249).
 */
#include "common.h"

typedef struct Widget {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0xA];
    s32 size;
    void *anim;
} Widget;
typedef struct Panel {
    u8 pad0[0xC];
    Widget *widget;
} Panel;
typedef struct Menu {
    u8 pad0[0x12];
    u8 count;
} Menu;

void Tween_InitGrow(Widget *, s32, s32, s32);
void Widget_SetAnchor(Panel *, s32, s32, s32);
extern u8 WidgetAnim_Size;

void DualArenaMenu_InitPanelWidget(void *ctx, Menu *menu, Panel *panel) {
    Widget *w;

    w = panel->widget;
    w->anim = &WidgetAnim_Size;
    w->flags |= 1;
    Tween_InitGrow(w, w->size, 8, 8);
    Widget_SetAnchor(panel, w->size, 0, 1);
    menu->count++;
}
