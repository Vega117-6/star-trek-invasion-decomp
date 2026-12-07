/** PadSetMainMode @ 0x8004B038 (SLUS_009.24) [confirmed]
 * (port,offs,lock): saves mode (+0x51) and lock (+0x52)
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

M2C_UNK Lib_PadSetMainMode(s32, s32, s32);          /* extern */
extern s32 (*D_8005639C)();

void PadSetMainMode(s32 arg0, s32 arg1, s32 arg2) {
    Lib_PadSetMainMode(D_8005639C(), arg1 & 0xFF, arg2 & 0xFF);
}
