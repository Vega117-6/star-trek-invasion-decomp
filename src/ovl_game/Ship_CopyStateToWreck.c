#include "common.h"
/** Ship_CopyStateToWreck @ 0x800897A8 (GAME.OVL) [confirmed]
 * Read: copies onto the wreck flag +0xfc|=0x800, +0x54..68 velocities, angles +0xe/+0x10/+0x12, +0x8c,
 * +0x94/+0x98, pos +0x14, +0xac, +0xc4 and matrix +0x10c; called by Ship_BreakApart.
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
M2C_UNK Math_CopySVector(void *, void *);           /* extern */
M2C_UNK Math_CopyVector(void *, void *);            /* extern */

void Ship_CopyStateToWreck(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0xFC) = (s32) (M2C_FIELD(arg1, s32 *, 0xFC) | 0x800);
    M2C_FIELD(arg1, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x54);
    M2C_FIELD(arg1, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
    M2C_FIELD(arg1, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
    M2C_FIELD(arg1, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x60);
    M2C_FIELD(arg1, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0x64);
    M2C_FIELD(arg1, s32 *, 0x68) = (s32) M2C_FIELD(arg0, s32 *, 0x68);
    M2C_FIELD(arg1, u16 *, 0xE) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
    M2C_FIELD(arg1, u16 *, 0x10) = (u16) M2C_FIELD(arg0, u16 *, 0x10);
    M2C_FIELD(arg1, u16 *, 0x12) = (u16) M2C_FIELD(arg0, u16 *, 0x12);
    M2C_FIELD(arg1, s32 *, 0x8C) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C);
    M2C_FIELD(arg1, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(arg1, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    Math_CopyVector(arg0 + 0x14, arg1 + 0x14);
    Math_CopyVector(arg0 + 0xAC, arg1 + 0xAC);
    Math_CopySVector(arg0 + 0xC4, arg1 + 0xC4);
    Math_CopyMatrixRot(arg0 + 0x10C, arg1 + 0x10C);
}
