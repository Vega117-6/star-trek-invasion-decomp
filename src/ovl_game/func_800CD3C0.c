/** BorgTube_GetNodeBoundingSphere @ 0x800CD3C0 (GAME.OVL) [confirmed]
 * From the node's collision record (+2 radius, +4/+6/+8 center) and the ship scale obj+0xD computes radius and
 * center, rotated with matrix obj+0x10c and translated to the position; sole caller 800cdb40, which passes nodes
 * of 0x30 bytes of the model: Part was a node of the tube.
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

M2C_UNK ApplyMatrixLV(void *, void *, void *);      /* extern */

void BorgTube_GetNodeBoundingSphere(void *arg0, void *arg1, void *arg2, void *arg3, s32 *arg4, void *arg5) {
    *arg4 = M2C_FIELD(arg2, s16 *, 2) << M2C_FIELD(arg0, s8 *, 0xD);
    M2C_FIELD(arg5, s32 *, 0) = (s32) ((M2C_FIELD(arg3, s32 *, 0) + M2C_FIELD(arg2, s16 *, 4)) << M2C_FIELD(arg0, s8 *, 0xD));
    M2C_FIELD(arg5, s32 *, 4) = (s32) ((M2C_FIELD(arg3, s32 *, 4) + M2C_FIELD(arg2, s16 *, 6)) << M2C_FIELD(arg0, s8 *, 0xD));
    M2C_FIELD(arg5, s32 *, 8) = (s32) ((M2C_FIELD(arg3, s32 *, 8) + M2C_FIELD(arg2, s16 *, 8)) << M2C_FIELD(arg0, s8 *, 0xD));
    ApplyMatrixLV(arg0 + 0x10C, arg5, arg5);
    M2C_FIELD(arg5, s32 *, 0) = (s32) (M2C_FIELD(arg5, s32 *, 0) + M2C_FIELD(arg1, s32 *, 0));
    M2C_FIELD(arg5, s32 *, 4) = (s32) (M2C_FIELD(arg5, s32 *, 4) + M2C_FIELD(arg1, s32 *, 4));
    M2C_FIELD(arg5, s32 *, 8) = (s32) (M2C_FIELD(arg5, s32 *, 8) + M2C_FIELD(arg1, s32 *, 8));
}
