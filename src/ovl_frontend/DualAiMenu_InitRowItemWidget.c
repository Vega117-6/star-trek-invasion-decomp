#include "common.h"
/** DualAiMenu_InitRowItemWidget @ 0x800811CC (FRONTEND.OVL) [confirmed]
 * Read: Tween_InitSlideFromRight waiting (0x80000000), Widget_AddHighlight, Tween_InitFadeIn on the second tween
 * and WidgetAnim_PositionBrightness (widgets 269/270/271).
 */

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

M2C_UNK Tween_InitFadeIn(s32, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK Tween_InitSlideFromRight(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(s32, void *);           /* extern */
extern M2C_UNK WidgetAnim_PositionBrightness;

void DualAiMenu_InitRowItemWidget(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitSlideFromRight(temp_s0, M2C_FIELD(temp_s0, s32 *, 0x10), 6, 0x80000000);
    Widget_AddHighlight(arg0, arg2);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s0, void **, 0x18), void **, 0x10), s32 *, 8) = 0x55555;
    Tween_InitFadeIn(M2C_FIELD(temp_s0, s32 *, 0x10) + 0x20, 6, 0x80000000);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_PositionBrightness;
}
