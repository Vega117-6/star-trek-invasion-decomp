/** Lib_CdDefSyncCallback @ 0x800441FC (SLUS_009.24) [confirmed]
 * Read: DeliverEvent(0xF0000003, 0x20); default sync callback installed by CdInit.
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

M2C_UNK DeliverEvent(M2C_UNK, M2C_UNK);             /* extern */

void Lib_CdDefSyncCallback(void) {
    DeliverEvent(0xF0000003, 0x20);
}
