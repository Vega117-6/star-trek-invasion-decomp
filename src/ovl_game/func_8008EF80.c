/** Pad_StartVibrationRamp @ 0x8008EF80 (GAME.OVL) [confirmed]
 * Read: creates an object (Obj_Create) with duration param_1*3 frames, initial intensity param_2<<8 and step
 * (param_2-param_3)*256/duration, callback Pad_UpdateVibrationRamp; called only by Script_Cmd_VibratePad.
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Pad_UpdateVibrationRamp;

void Pad_StartVibrationRamp(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    if (arg0 != 0) {
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, s32 *, 0x54) = (s32) (arg0 * 3);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Pad_UpdateVibrationRamp;
        M2C_FIELD(temp_v0, s32 *, 0x58) = (s32) (arg1 << 8);
        M2C_FIELD(temp_v0, s32 *, 0x5C) = (s32) ((s32) ((arg1 - arg2) << 8) / (s32) M2C_FIELD(temp_v0, s32 *, 0x54));
    }
}
