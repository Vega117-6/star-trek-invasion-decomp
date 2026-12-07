/** Lib_PadClearCmd @ 0x8004CFDC (SLUS_009.24) [confirmed]
 * Read: moves +0x36 to +0x37 and zeroes +0x36.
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

void Lib_PadClearCmd(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x36);
    M2C_FIELD(arg0, u8 *, 0x36) = 0U;
    M2C_FIELD(arg0, u8 *, 0x37) = temp_v0;
}
