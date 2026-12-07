/** DMACallback @ 0x80048580 (SLUS_009.24) [confirmed]
 * slot +4; called by CdDataCallback with (3,f) and by _SpuDataCallback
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

extern void *D_80051120;

void DMACallback(void) {
    M2C_FIELD(D_80051120, M2C_UNK (**)(), 4)();
}
