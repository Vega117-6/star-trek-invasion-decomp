#include "common.h"
/** Lib_McrdStopCard @ 0x800933E4 (FRONTEND.OVL) [confirmed]
 * Read: single instruction StopCARD(); only caller is MemCardEnd.
 */

/* identical to CdFlush (matched), with its names changed by decomp.wtf */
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

M2C_UNK StopCARD();                                 /* extern */

void Lib_McrdStopCard(void) {
    StopCARD();
}
