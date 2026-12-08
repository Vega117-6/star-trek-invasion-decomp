#include "common.h"
/** ScreenAdjust_InitPanelWidget2 @ 0x8007E694 (FRONTEND.OVL) [confirmed]
 * Read: OT depth 17999, Tween_InitGrow(4,0x18), Widget_SetAnchor(1,0), WidgetAnim_Size; second panel (widget
 * 107).
 */

typedef struct Widget {
    u8 pad0[6];
    s16 flags;
    u8 pad8[8];
    s32 size;
    void *anim;
} Widget;

typedef struct Panel {
    u8 pad0[0xC];
    Widget *widget;
} Panel;

typedef struct Screen {
    u8 pad0[0x12];
    u8 count;
} Screen;

void Tween_InitGrow(Widget *w, s32 size, s32 a, s32 b);
void Widget_SetAnchor(Panel *p, s32 size, s32 a, s32 b);
extern s32 WidgetAnim_Size;

void ScreenAdjust_InitPanelWidget2(void *arg0, Screen *screen, Panel *panel) {
    Widget *w;

    w = panel->widget;
    w->flags = 0x464F;
    Tween_InitGrow(w, w->size, 4, 0x18);
    Widget_SetAnchor(panel, w->size, 1, 0);
    w->anim = &WidgetAnim_Size;
    screen->count++;
}
