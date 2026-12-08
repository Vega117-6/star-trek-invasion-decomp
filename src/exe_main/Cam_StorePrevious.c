#include "common.h"
/** Cam_StorePrevious @ 0x8001EF94 (SLUS_009.24) [confirmed]
 * Math_CopyMatrixRot(cam+0x58 -> +0x78) and copy of pos (+8..+0x10) into +0x18..+0x20: previous-frame state.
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

M2C_UNK Math_CopyMatrixRot(s32, s32);               /* extern */

void Cam_StorePrevious(void *arg0) {
    Math_CopyMatrixRot(arg0 + 0x58, arg0 + 0x78);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
}
