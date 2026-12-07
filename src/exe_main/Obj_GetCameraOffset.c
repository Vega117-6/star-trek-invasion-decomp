/** Obj_GetCameraOffset @ 0x8001F088 (SLUS_009.24) [confirmed]
 * -(Z column of obj+0x10C: +0x110,+0x116,+0x11C)/2 - (Y column: +0x10E,+0x114,+0x11A)/8: point behind and above
 * the object; callers Cam_SnapToTarget and Cam_SetViewMode.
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

void Obj_GetCameraOffset(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = (s32) -((s32) (M2C_FIELD(arg0, u16 *, 0x110) << 0x10) >> 0x11);
    M2C_FIELD(arg1, s32 *, 4) = (s32) -((s32) (M2C_FIELD(arg0, u16 *, 0x116) << 0x10) >> 0x11);
    M2C_FIELD(arg1, s32 *, 8) = (s32) -((s32) (M2C_FIELD(arg0, u16 *, 0x11C) << 0x10) >> 0x11);
    M2C_FIELD(arg1, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) - ((s32) (M2C_FIELD(arg0, u16 *, 0x10E) << 0x10) >> 0x13));
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) - ((s32) (M2C_FIELD(arg0, u16 *, 0x114) << 0x10) >> 0x13));
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 8) - ((s32) (M2C_FIELD(arg0, u16 *, 0x11A) << 0x10) >> 0x13));
}
