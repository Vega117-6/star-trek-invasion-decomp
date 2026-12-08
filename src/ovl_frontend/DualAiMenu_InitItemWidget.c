#include "common.h"
/** DualAiMenu_InitItemWidget @ 0x80080F80 (FRONTEND.OVL) [confirmed]
 * Init of widgets 262/263 = entries 0x106/0x107 of screen 20 (longer delay for widget+0x1070 = 263): slide from
 * the top + highlight, WidgetAnim_PositionSelectable.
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

M2C_UNK Tween_InitSlideFromTop(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(void *, void *);        /* extern */
extern M2C_UNK WidgetAnim_PositionSelectable;

void DualAiMenu_InitItemWidget(void *arg0, void *arg1, void *arg2) {
    M2C_UNK var_a3;
    void *temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg2, void **, 0xC);
    temp_s1 = M2C_FIELD(temp_s2, void **, 0x10);
    var_a3 = 0xA;
    if (arg2 == (M2C_FIELD(arg0, s32 *, 4) + 0x1070)) {
        var_a3 = 0x12;
    }
    Tween_InitSlideFromTop(temp_s2, temp_s1, 8, var_a3);
    Widget_AddHighlight(arg0, arg2);
    M2C_FIELD(temp_s1, s32 *, 0x20) = 0x800000;
    M2C_FIELD(temp_s1, s32 *, 0x24) = 0xF80000;
    M2C_FIELD(temp_s1, s32 *, 0x28) = 0x60000;
    M2C_FIELD(temp_s2, M2C_UNK **, 0x14) = &WidgetAnim_PositionSelectable;
    M2C_FIELD(temp_s2, u16 *, 4) = (u16) (M2C_FIELD(temp_s2, u16 *, 4) | 1);
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
