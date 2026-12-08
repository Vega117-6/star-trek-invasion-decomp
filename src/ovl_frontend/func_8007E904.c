#include "common.h"
/** ScreenAdjust_InitArrowFromRight @ 0x8007E904 (FRONTEND.OVL) [confirmed]
 * Read: Tween_InitSlideFromRight(8,0x28) + highlight with horizontal step = width/8 (widget 102).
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

M2C_UNK Tween_InitSlideFromRight(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(s32, void *);           /* extern */
extern M2C_UNK WidgetAnim_Position;

void ScreenAdjust_InitArrowFromRight(s32 arg0, void *arg1, void *arg2) {
    void *temp_s2;
    void *temp_v1;

    temp_s2 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitSlideFromRight(temp_s2, M2C_FIELD(temp_s2, s32 *, 0x10), 8, 0x28);
    Widget_AddHighlight(arg0, arg2);
    temp_v1 = M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x18), void **, 0x10);
    M2C_FIELD(temp_v1, s32 *, 8) = (s32) ((s32) (M2C_FIELD(temp_v1, s16 *, 0x1C) << 0x10) / 8);
    M2C_FIELD(temp_s2, M2C_UNK **, 0x14) = &WidgetAnim_Position;
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
