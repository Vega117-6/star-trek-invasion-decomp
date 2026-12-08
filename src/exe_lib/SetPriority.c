#include "common.h"
/** SetPriority @ 0x80012258 (SLUS_009.24) [confirmed]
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

void SetPriority(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    M2C_FIELD(arg0, s8 *, 3) = 2;
    var_v0 = 0xE6000000;
    if (arg1 != 0) {
        var_v0 = 0xE6000002;
    }
    if (arg2 != 0) {
        var_v0 |= 1;
    }
    M2C_FIELD(arg0, s32 *, 4) = var_v0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
