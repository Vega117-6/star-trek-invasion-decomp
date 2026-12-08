#include "common.h"
/** Frontend_DrawWidgets @ 0x80078648 (FRONTEND.OVL) [confirmed]
 * Adds the current buffer's DR_ENV and the primitives of every visible widget of the screen (flag bit 1 =
 * hidden), children included, to the OT (0x8001D06C)
 */

typedef struct Widget {
    u8 pad0[4];
    u16 flags;
    u16 depth;
    void *prims[4];
    struct Widget *shadow;
} Widget;

typedef struct {
    u8 pad0[0xC];
    Widget *widget;
} WidgetSlot;

typedef struct {
    u8 pad0[4];
    WidgetSlot *slots;
    u8 pad8[0x44];
    s32 page;
} Frontend;

extern u8 D_800AA97C[];
void Gfx_AddPrimByDepth(u16, void *);

void Frontend_DrawWidgets(Frontend *fe, s16 **list) {
    s16 *p;
    s32 page;
    WidgetSlot *slots;
    Widget *w;

    page = fe->page;
    p = *list;
    slots = fe->slots;
    Gfx_AddPrimByDepth(0x3E80, D_800AA97C + page * 0x5C);
    for (; *p != -1; ) {
        w = slots[*p].widget;
        p++;
        if (!(w->flags & 2)) {
            Gfx_AddPrimByDepth(w->depth, w->prims[page]);
            if (w->shadow != NULL) {
                Gfx_AddPrimByDepth(w->depth, w->shadow->prims[page]);
            }
        }
    }
}
