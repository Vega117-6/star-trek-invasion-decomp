#include "common.h"
/** DualKillLimit_AnimateIn @ 0x800808B0 (FRONTEND.OVL) [guessed]
 * RENAMED (see DualKillLimit_InitCursor): Tween_InitSlideFromLeft and Widget_AddHighlight on the 5 entries of
 * list 0x80093C82.
 */

extern s16 D_80093C82[];
extern void WidgetAnim_PositionSelectable();
void Tween_InitSlideFromLeft(void *, void *, s32, s32);
void Widget_AddHighlight(void *, void *);

void DualKillLimit_AnimateIn(u8 *ctx, u8 *out) {
    s32 off = 0;
    s32 i = 1;
    s16 *p = D_80093C82;
    for (; i != 6; i++) {
        u8 *it = *(u8 **)(ctx + 4) + (*p << 4);
        u8 *w = *(u8 **)(it + 0xC);
        u8 *tw = *(u8 **)(w + 0x10);
        s32 o = off;
        off += 8;
        Tween_InitSlideFromLeft(w, tw, 8, o);
        Widget_AddHighlight(ctx, it);
        *(s32 *)(tw + 0x20) = 0x800000;
        *(s32 *)(tw + 0x24) = 0xF80000;
        *(s32 *)(tw + 0x28) = 0x60000;
        p++;
        *(void **)(w + 0x14) = WidgetAnim_PositionSelectable;
        *(u16 *)(w + 4) |= 1;
    }
    *(s8 *)(out + 0x12) = 5;
}
