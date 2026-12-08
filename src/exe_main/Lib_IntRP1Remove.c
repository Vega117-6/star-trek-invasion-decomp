#include "common.h"
/** Lib_IntRP1Remove @ 0x80043C1C (SLUS_009.24) [confirmed]
 * Read: SysDeqIntRP(1,0x80069A90) between Enter/ExitCriticalSection; inverse of Lib_IntRP1Install, called by
 * StopPAD.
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

M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK SysDeqIntRP(M2C_UNK, M2C_UNK *);            /* extern */
extern M2C_UNK D_80069A90;

s32 Lib_IntRP1Remove(void) {
    EnterCriticalSection();
    SysDeqIntRP(1, &D_80069A90);
    ExitCriticalSection();
    return 1;
}
