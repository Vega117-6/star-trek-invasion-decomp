#include "common.h"
/** _param @ 0x800133E0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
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

extern s32 *D_8001406C;
extern s32 *D_80014070;

s32 _param(s32 arg0) {
    *D_80014070 = arg0 | 0x10000000;
    return *D_8001406C & 0xFFFFFF;
}
