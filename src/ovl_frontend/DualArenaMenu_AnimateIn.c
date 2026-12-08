#include "common.h"
/** DualArenaMenu_AnimateIn @ 0x80081FD4 (FRONTEND.OVL) [confirmed]
 * Read: Tween_InitSlideFromBottom/Right on the 5 widget pairs of list 0x80093CB4 with Widget_AddHighlight.
 */

extern s16 D_80093CB4[];
extern u8 WidgetAnim_PositionSelectable[];
extern u8 WidgetAnim_Position[];
void Tween_InitSlideFromBottom(void *w, void *anim, s32 a2, s32 a3);
void Tween_InitSlideFromRight(void *w, void *anim, s32 a2, s32 a3);
void Widget_AddHighlight(void *menu, void *node);

void DualArenaMenu_AnimateIn(void *arg0, u8 *arg1) {
    s16 *idx = D_80093CB4;
    s32 slot = 0x10;
    s32 count;
    u8 *node;
    u8 *widget;
    u8 *anim;

    count = 0;
    do {
        node = *(u8 **)((u8 *)arg0 + 4) + idx[0] * 16;
        widget = *(u8 **)(node + 0xC);
        *(void **)(widget + 0x14) = WidgetAnim_PositionSelectable;
        *(u16 *)(widget + 4) = *(u16 *)(widget + 4) | 1;
        anim = *(u8 **)(widget + 0x10);
        Tween_InitSlideFromBottom(widget, anim, 6, slot);
        Widget_AddHighlight(arg0, node);
        *(s32 *)(anim + 0x20) = 0x800000;
        *(s32 *)(anim + 0x24) = 0xF80000;
        *(s32 *)(anim + 0x28) = 0x60000;
        arg1[0x12] = arg1[0x12] + 1;

        slot += 6;
        idx++;
        node = *(u8 **)((u8 *)arg0 + 4) + idx[0] * 16;
        widget = *(u8 **)(node + 0xC);
        *(void **)(widget + 0x14) = WidgetAnim_Position;
        *(u16 *)(widget + 4) = *(u16 *)(widget + 4) | 1;
        Tween_InitSlideFromRight(widget, *(void **)(widget + 0x10), 6, slot);
        Widget_AddHighlight(arg0, node);
        arg1[0x12] = arg1[0x12] + 1;

        slot += 6;
        idx++;
        count++;
    } while (count != 5);
}
