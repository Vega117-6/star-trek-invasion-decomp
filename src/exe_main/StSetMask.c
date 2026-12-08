#include "common.h"
/** StSetMask @ 0x80047790 (SLUS_009.24) [confirmed]
 * saves mask/start/end in 3 globals, called by StSetStream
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

extern s32 D_80069AF4;
extern s32 D_80069B14;
extern s32 D_80069B18;

void StSetMask(s32 arg0, s32 arg1, s32 arg2) {
    D_80069B18 = arg0;
    D_80069AF4 = arg1;
    D_80069B14 = arg2;
}
