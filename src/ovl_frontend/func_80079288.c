/** Tween_InitSlideFromRight @ 0x80079288 (FRONTEND.OVL) [confirmed]
 * Copies widget w,h into tween+0x1C/0x1E; x from +w to 0 (<<16) with step w/param_3, delay +0x18; callers
 * DifficultyMenu_InitItemWidget and Dual*_AnimateIn
 */
#include "common.h"

typedef struct Tween {
    s32 value;      /* 0x00 */
    s32 field04;    /* 0x04 */
    s32 step;       /* 0x08 */
    s32 field0C;    /* 0x0C */
    s32 field10;    /* 0x10 */
    s32 field14;    /* 0x14 */
    s32 field18;    /* 0x18 */
    u16 field1C;    /* 0x1C */
    u16 field1E;    /* 0x1E */
} Tween;

void Tween_InitSlideFromRight(Tween *src, Tween *dst, s16 steps, s32 arg3) {
    u16 height;

    dst->field1C = src->field1C;
    height = src->field1E;
    dst->field18 = arg3;
    dst->field1E = height;
    dst->value = (s32)((s16)src->field1C << 16);
    dst->field04 = 0;
    dst->field14 = 0;
    dst->field10 = 0;
    dst->field0C = 0;
    dst->step = dst->value / steps;
}
