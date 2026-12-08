#include "common.h"
/** _spu_FsetDelayW @ 0x8004E368 (SLUS_009.24) [confirmed]
 * Read: SPU_DELAY = (x & 0xF0FFFFFF) | 0x20000000 (write delay).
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

extern s32 *D_80056444;

void _spu_FsetDelayW(void) {
    *D_80056444 = (*D_80056444 & 0xF0FFFFFF) | 0x20000000;
}
