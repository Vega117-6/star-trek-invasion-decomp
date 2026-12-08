#include "common.h"
/** PadConfig_InitButtonLabelWidget @ 0x80083AF4 (FRONTEND.OVL) [confirmed]
 * Starts the fade-in of the four quadrants of the controller diagram (widgets 127–130) with Tween_InitFadeIn and
 * WidgetAnim_Brightness. Updates the counter to +0x12.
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
extern M2C_UNK WidgetAnim_Brightness;

void PadConfig_InitButtonLabelWidget(s32 arg0, void *arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitFadeIn(M2C_FIELD(temp_s0, s32 *, 0x10), 0x10, 0);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_Brightness;
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
