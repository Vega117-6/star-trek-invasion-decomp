/** PadConfig_InitLayoutNameWidget @ 0x80083A24 (FRONTEND.OVL) [confirmed]
 * Init of widgets 116/117/118: slide from the left waiting (0x80000000); PadConfig_SetLayout starts the tween of
 * widget 116 + (layout & 3) (offset 0x74C of the widget table).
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

M2C_UNK Tween_InitSlideFromLeft(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(s32, void *);           /* extern */
extern M2C_UNK WidgetAnim_Position;

void PadConfig_InitLayoutNameWidget(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitSlideFromLeft(temp_s0, M2C_FIELD(temp_s0, s32 *, 0x10), 8, 0x80000000);
    Widget_AddHighlight(arg0, arg2);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_Position;
}
