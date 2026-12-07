/** DualBlastUnits_InitItemWidget @ 0x8007FFE0 (FRONTEND.OVL) [guessed]
 * RENAMED (see DualBlastUnits_Apply): Tween_InitSlideFromLeft(10,10) + highlight +
 * WidgetAnim_PositionSelectable; entries (widgets 276/277).
 */
#include "common.h"

extern void Tween_InitSlideFromLeft(void *, s32, s32, s32);
extern void Widget_AddHighlight(s32, void *);
extern s32 WidgetAnim_PositionSelectable;

void DualBlastUnits_InitItemWidget(s32 arg0, u8 *arg1, void *arg2) {
    u8 *w;
    s32 *p;

    w = *(u8 **)((u8 *)arg2 + 0xC);
    p = *(s32 **)(w + 0x10);
    Tween_InitSlideFromLeft(w, (s32)p, 0xA, 0xA);
    Widget_AddHighlight(arg0, arg2);
    p[8] = 0x800000;
    p[9] = 0xF80000;
    p[10] = 0x60000;
    *(s32 **)(w + 0x14) = &WidgetAnim_PositionSelectable;
    *(u16 *)(w + 4) |= 1;
    arg1[0x12]++;
}
