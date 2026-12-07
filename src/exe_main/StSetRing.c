/** StSetRing @ 0x80044100 (SLUS_009.24) [confirmed]
 * Saves ring_addr and ring_size (0x80069B20/24) and calls StClearRing, like StSetRing of libcd.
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

M2C_UNK StClearRing();                              /* extern */
extern s32 D_80069B20;
extern s32 D_80069B24;

void StSetRing(s32 arg0, s32 arg1) {
    D_80069B20 = arg0;
    D_80069B24 = arg1;
    StClearRing();
}
