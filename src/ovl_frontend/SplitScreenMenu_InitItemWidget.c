#include "common.h"
/** SplitScreenMenu_InitItemWidget @ 0x80080570 (FRONTEND.OVL) [confirmed]
 * Init of widgets 245/246 = entries 0xF5/0xF6 of screen 15: Tween_InitGrow + blink parameters,
 * WidgetAnim_SizeSelectable.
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

M2C_UNK Tween_InitGrow(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_SetAnchor(void *, void *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK WidgetAnim_SizeSelectable;

void SplitScreenMenu_InitItemWidget(s32 arg0, void *arg1, void *arg2) {
    void *temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg2, void **, 0xC);
    temp_s0 = M2C_FIELD(temp_s1, void **, 0x10);
    Tween_InitGrow(temp_s1, temp_s0, 8, 0x18);
    Widget_SetAnchor(arg2, temp_s0, 2, 2);
    M2C_FIELD(temp_s0, s32 *, 0x24) = 0x800000;
    M2C_FIELD(temp_s0, s32 *, 0x28) = 0xF80000;
    M2C_FIELD(temp_s0, s32 *, 0x2C) = 0x60000;
    M2C_FIELD(temp_s1, M2C_UNK **, 0x14) = &WidgetAnim_SizeSelectable;
    M2C_FIELD(temp_s1, u16 *, 4) = (u16) (M2C_FIELD(temp_s1, u16 *, 4) | 1);
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
