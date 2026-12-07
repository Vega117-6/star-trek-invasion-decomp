/** CdSync @ 0x800443D4 (SLUS_009.24) [confirmed]
 * One-line wrapper of CD_sync, just before CdReady (0x800443F4, wrapper of CD_ready) and after CdFlush: same
 * structure as libcd.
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

M2C_UNK CD_sync();                                  /* extern */

void CdSync(void) {
    CD_sync();
}
