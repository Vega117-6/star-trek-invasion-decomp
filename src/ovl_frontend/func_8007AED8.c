/** AudioMenu_InitSliderWidget @ 0x8007AED8 (FRONTEND.OVL) [confirmed]
 * Read: Tween_InitSlideFromTop, links the next bar (tween+0x20) and installs AudioMenu_AnimSlider; slider
 * widgets (90/93/96).
 */
#include "common.h"

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Tween_InitSlideFromTop(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(s32, void *);           /* extern */
extern M2C_UNK AudioMenu_AnimSlider;

void AudioMenu_InitSliderWidget(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg2, void **, 0xC);
    temp_s1 = M2C_FIELD(temp_s2, void **, 0x10);
    Tween_InitSlideFromTop(temp_s2, temp_s1, 0xA, 0);
    M2C_FIELD(temp_s1, s32 *, 0x10) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
    Widget_AddHighlight(arg0, arg2);
    M2C_FIELD(temp_s2, M2C_UNK **, 0x14) = &AudioMenu_AnimSlider;
    M2C_FIELD(temp_s1, void **, 0x20) = (void *) (arg2 + 0x10);
}
