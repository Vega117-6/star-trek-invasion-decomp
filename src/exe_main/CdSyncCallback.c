/** CdSyncCallback @ 0x80044414 (SLUS_009.24) [confirmed]
 * swaps and returns the callback 0x8004FBE8 used by CD_sync/CdControl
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

extern s32 D_8004FBE8;

s32 CdSyncCallback(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8004FBE8;
    D_8004FBE8 = arg0;
    return temp_v0;
}
