/** PadConfig_InitPulseWidget @ 0x80083B54 (FRONTEND.OVL) [confirmed]
 * Starts Tween_InitPulse and WidgetAnim_Pulse for the PLAYER 1 and PLAYER 2 labels (widgets 131 and 132).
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

M2C_UNK Tween_InitPulse(s32, M2C_UNK);              /* extern */
extern M2C_UNK WidgetAnim_Pulse;

void PadConfig_InitPulseWidget(s32 arg0, void *arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitPulse(M2C_FIELD(temp_s0, s32 *, 0x10), 0);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_Pulse;
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
