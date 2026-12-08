#include "common.h"
/** Lib_PadStopCom @ 0x8004B4C8 (SLUS_009.24) [confirmed]
 * Read: ChangeClearRCnt(3,1) and SysDeqIntRP(2,...); only caller PadStopCom.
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

M2C_UNK ChangeClearRCnt(M2C_UNK, M2C_UNK);          /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK SysDeqIntRP(M2C_UNK, M2C_UNK *);            /* extern */
extern M2C_UNK D_8006BFA8;

void Lib_PadStopCom(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &D_8006BFA8);
    ExitCriticalSection();
}
