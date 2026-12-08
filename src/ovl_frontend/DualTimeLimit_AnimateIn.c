#include "common.h"
/** DualTimeLimit_AnimateIn @ 0x8007F72C (FRONTEND.OVL) [confirmed]
 * Partly read: for the 4 entries of list 0x80093C5A, Tween_InitSlideFromTop with increasing delay and
 * Widget_AddHighlight.
 */

extern s16 D_80093C5A[];
extern u8 WidgetAnim_PositionSelectable[];
void Tween_InitSlideFromTop(void *, void *, s32, s32);
void Widget_AddHighlight(void *, void *);

void DualTimeLimit_AnimateIn(void *arg0, void *arg1) {
    s16 *var_s3;
    s32 var_s4;
    s32 var_s5;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_s2;
    u16 temp_v1;

    var_s5 = 0x10;
    var_s4 = 1;
    var_s3 = D_80093C5A;
    do {
        temp_s0 = *(u8 **)((u8 *)arg0 + 4) + (*var_s3 * 0x10);
        temp_s2 = *(u8 **)(temp_s0 + 0xC);
        temp_s1 = *(u8 **)(temp_s2 + 0x10);
        Tween_InitSlideFromTop(temp_s2, temp_s1, 8, var_s5);
        Widget_AddHighlight(arg0, temp_s0);
        *(u32 *)(temp_s1 + 0x20) = 0x800000;
        *(u32 *)(temp_s1 + 0x24) = 0xF80000;
        *(u32 *)(temp_s1 + 0x28) = 0x60000;
        temp_v1 = *(u16 *)(temp_s2 + 4);
        *(u32 *)(temp_s2 + 0x14) = (u32)WidgetAnim_PositionSelectable;
        *(u16 *)(temp_s2 + 4) = temp_v1 | 1;
        *(u8 *)((u8 *)arg1 + 0x12) = *(u8 *)((u8 *)arg1 + 0x12) + 1;
        var_s5 += 8;
        var_s4 += 1;
        var_s3++;
    } while (var_s4 != 5);
}
