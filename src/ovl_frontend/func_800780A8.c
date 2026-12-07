/** Frontend_GetScreen @ 0x800780A8 (FRONTEND.OVL) [confirmed]
 * ctx+0x18=ctx+0x1C, takes ctx[0][id], sets the button mask ~desc+8, marks the widgets of list desc+0 (bit 2),
 * loads new ones and frees unused ones, calls handler(ctx,desc,0) and returns desc
 */
#include "common.h"

struct FrontScreen;

typedef struct Widget {
    u16 flags;
    u8 pad2[14];
} Widget;

typedef struct FrontCtx {
    struct FrontScreen **screens;
    Widget *widgets;
    u8 pad8[0x10];
    s32 prev;
    s32 cur;
    s32 f;
    s32 flags;
} FrontCtx;

typedef struct FrontScreen {
    s16 *ids;
    u8 pad4[4];
    s32 flags;
    void (*callback)(FrontCtx *, struct FrontScreen *, s32);
    u8 pad10[2];
    u8 field12;
    s8 field13;
} FrontScreen;

extern s32 D_800AAA88;
void Widget_Unload(Widget *w);
void Widget_Load(FrontCtx *ctx, FrontScreen *screen, Widget *w);

FrontScreen *Frontend_GetScreen(FrontCtx *ctx) {
    FrontScreen *screen;
    Widget *w;
    Widget *end;
    s16 *id;
    s32 cur;
    s32 f;
    s32 flags;

    cur = ctx->cur;
    ctx->prev = cur;
    screen = ctx->screens[cur];
    id = screen->ids;
    flags = screen->flags;
    screen->field12 = 0;
    screen->field13 = -1;
    D_800AAA88 = ~flags;
    w = ctx->widgets;
    while (*id != -1) {
        w[*id].flags |= 2;
        id++;
    }
    end = w + 510;
    for (; w != end; w++) {
        switch (w->flags & 3) {
        case 1:
            Widget_Unload(w);
            break;
        case 2:
            Widget_Load(ctx, screen, w);
        case 3:
            w->flags &= ~2;
            break;
        }
    }
    screen->callback(ctx, screen, 0);
    return screen;
}
