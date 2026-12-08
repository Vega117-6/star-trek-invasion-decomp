#include "common.h"
/** DualVessel_InitNameLeftWidget @ 0x80082D40 (FRONTEND.OVL) [confirmed]
 * Init of widgets 352/353 (first half of the pair in 0x80093D88 used by DualVessel_ShowName): slide from the
 * left waiting, initial x 0.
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

M2C_UNK Tween_InitSlideFromLeft(void *, s32 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_AddHighlight(s32, void *);           /* extern */
extern M2C_UNK WidgetAnim_Position;

void DualVessel_InitNameLeftWidget(s32 arg0, s32 arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitSlideFromLeft(temp_s0, M2C_FIELD(temp_s0, s32 **, 0x10), 0x14, 0x80000000);
    *M2C_FIELD(temp_s0, s32 **, 0x10) = 0;
    Widget_AddHighlight(arg0, arg2);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_Position;
}
