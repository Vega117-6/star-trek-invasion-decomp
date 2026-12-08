#include "common.h"
/** CdMix @ 0x800447F8 (SLUS_009.24) [confirmed]
 * wrapper of CD_vol (0x800458D0) that writes the CD attenuation; returns 1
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

M2C_UNK CD_vol();                                   /* extern */

s32 CdMix(void) {
    CD_vol();
    return 1;
}
