/** WidgetAnim_Highlight @ 0x80079ABC (FRONTEND.OVL) [confirmed]
 * Wrapper of Tween_PingPongBrightness; the handlers of screens 2 and 14 put it on the selected entry.
 */
#include "common.h"

/* identical to WidgetAnim_Dim (matched), with its names changed by decomp.wtf */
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

void Tween_PingPongBrightness(Prim *p, Fade *f);
void Tween_PingPongBrightness(Prim *p, Fade *f);
void WidgetAnim_DimOrHighlight(Screen *screen, Menu *menu, Widget *w);

void WidgetAnim_Highlight(Screen *screen, Menu *menu, Widget *w) {
    Tween_PingPongBrightness(w->prim[screen->buffer], w->fade);
}

void Widget_InitBlink(void *screen, Menu *menu, MenuItem *item) {
    Fade *f;

    f = item->widget->fade;
    f->value = 0x800000;
    f->target = 0xF80000;
    f->step = 0x60000;
}

void WidgetAnim_FadeToMin(Screen *screen, Menu *menu, Widget *w) {
    Fade *f;
    Prim *p;
    u32 c;

    f = w->fade;
    f->target = 0xF80000;
    if (f->value != 0x200000) {
        f->value -= f->step;
        if (f->value < 0x200000) {
            f->value = 0x200000;
        }
    }
    p = w->prim[screen->buffer];
    c = (u32)(f->value + 0x8000) >> 16;
    p->b = c;
    p->g = c;
    p->r = c;
}

void Tween_PingPongBrightness(Prim *p, Fade *f) {
    u32 c;

    if (f->value < f->target) {
        f->value += f->step;
        if (f->value >= f->target) {
            f->value = f->target;
            f->target = 0x800000;
        }
    } else if (f->value > f->target) {
        f->value -= f->step;
        if (f->value <= f->target) {
            f->value = f->target;
            f->target = 0xF80000;
        }
    }
    c = (u32)(f->value + 0x8000) >> 16;
    p->b = c;
    p->g = c;
    p->r = c;
}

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

void WidgetAnim_DimOrHighlight(Screen *screen, Menu *menu, Widget *w) {
    if (w == screen->items[menu->selected].widget) {
        Tween_PingPongBrightness(w->prim[screen->buffer], w->fade);
    } else {
        Tween_PingPongBrightness(w->prim[screen->buffer], w->fade);
    }
}
