#include "common.h"
/** Obj_SaveTransform @ 0x8010394C (GAME.OVL) [confirmed]
 * memcpy, then saves to param_2 the position obj+0x14..0x1C into +0x3C..0x44 and the matrix obj+0x10C into +4
 * (Math_CopyMatrixRot); called from Borg_DetachPart, mirror of 801038E0.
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

M2C_UNK Math_CopyMatrixRot(void *, void *);         /* extern */
M2C_UNK memcpy(s32, s32, M2C_UNK);                  /* extern */

void Obj_SaveTransform(void *arg0, void *arg1, s32 arg2, M2C_UNK arg3) {
    memcpy(M2C_FIELD(arg1, s32 *, 0x74), arg0 + 0x68, arg3);
    M2C_FIELD(arg1, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg1, s32 *, 0x40) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg1, s32 *, 0x44) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    Math_CopyMatrixRot(arg0 + 0x10C, arg1 + 4);
}
