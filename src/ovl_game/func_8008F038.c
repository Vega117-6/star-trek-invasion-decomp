#include "common.h"
/** Pad_UpdateVibrationRamp @ 0x8008F038 (GAME.OVL) [confirmed]
 * Read: Pad_SetVibration(0,1,intensity>>8,1) every frame, reduces intensity by the step and at end of duration
 * calls callback +0x4C.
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

M2C_UNK Pad_SetVibration(M2C_UNK, M2C_UNK, s32, M2C_UNK); /* extern */

void Pad_UpdateVibrationRamp(void *arg0) {
    s32 temp_v1;

    Pad_SetVibration(0, 1, (s32) (M2C_FIELD(arg0, s32 *, 0x58) << 8) >> 0x10, 1);
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x54) - 1;
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) (M2C_FIELD(arg0, s32 *, 0x58) - M2C_FIELD(arg0, s32 *, 0x5C));
    M2C_FIELD(arg0, s32 *, 0x54) = temp_v1;
    if ((temp_v1 <= 0) || (M2C_FIELD(arg0, s32 *, 0x58) <= 0)) {
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
    }
}
