#include "common.h"
/** Widget_InitBlinkSelectable @ 0x80079B5C (FRONTEND.OVL) [confirmed]
 * Read: like Widget_InitBlink and also installs WidgetAnim_DimOrHighlight in widget+0x14.
 */

typedef struct {
    s32 value;          /* 0x0 */
    s32 target;         /* 0x4 */
    s32 step;           /* 0x8 */
} Fade;

typedef struct {
    u8 pad0[0x4];
    u8 r, g, b;         /* 0x4 */
} Prim;

typedef struct Widget {
    u8 pad0[0x4];
    u16 flags;          /* 0x04 */
    u8 pad6[0x2];
    Prim *prim[2];      /* 0x08 */
    Fade *fade;         /* 0x10 */
    void (*anim)();     /* 0x14 */
} Widget;

typedef struct {
    u8 pad0[0xC];
    Widget *widget;     /* 0x0C */
} MenuItem;

typedef struct {
    u8 pad0[0x10];
    s16 selected;       /* 0x10 */
} Menu;

typedef struct {
    u8 pad0[0x4];
    MenuItem *items;    /* 0x04 */
    u8 pad8[0x44];
    s32 buffer;         /* 0x4C */
} Screen;

void Tween_FadeToDim(Prim *p, Fade *f);
void Tween_PingPongBrightness(Prim *p, Fade *f);
void WidgetAnim_DimOrHighlight(Screen *screen, Menu *menu, Widget *w);

void WidgetAnim_Dim(Screen *screen, Menu *menu, Widget *w);

void Widget_InitBlink(void *screen, Menu *menu, MenuItem *item);

void WidgetAnim_FadeToMin(Screen *screen, Menu *menu, Widget *w);

void Tween_PingPongBrightness(Prim *p, Fade *f);

void Widget_InitBlinkSelectable(void *screen, Menu *menu, MenuItem *item) {
    Widget *w;
    Fade *f;

    w = item->widget;
    f = w->fade;
    f->value = 0x800000;
    f->target = 0xF80000;
    f->step = 0x60000;
    w->anim = WidgetAnim_DimOrHighlight;
}

void WidgetAnim_DimOrHighlight(Screen *screen, Menu *menu, Widget *w);
