/** Tween_InitSlideFromTop @ 0x80079300 (FRONTEND.OVL) [confirmed]
 * Copies widget w,h into tween+0x1C/0x1E; y (+0xC) from -h to 0 (<<16) with step h/param_3, delay +0x18; callers
 * AudioMenu_InitRowLabelWidget and DualScoreLimit_AnimateIn
 */
#include "common.h"

typedef struct Tween {
    s32 value;      /* 0x00 */
    s32 field04;    /* 0x04 */
    s32 field08;    /* 0x08 */
    s32 field0C;    /* 0x0C */
    s32 field10;    /* 0x10 */
    s32 step;       /* 0x14 */
    s32 field18;    /* 0x18 */
    u16 field1C;    /* 0x1C */
    u16 field1E;    /* 0x1E */
} Tween;

void Tween_InitSlideFromTop(Tween *src, Tween *dst, s16 steps, s32 arg3) {
    u16 height;
    s32 negated;

    dst->field1C = src->field1C;
    height = src->field1E;
    dst->field18 = arg3;
    dst->field08 = 0;
    dst->field04 = 0;
    dst->value = 0;
    dst->field1E = height;
    negated = -(s16)src->field1E;
    dst->field10 = 0;
    dst->field0C = negated << 16;
    dst->step = (s32)((s16)src->field1E << 16) / steps;
}
