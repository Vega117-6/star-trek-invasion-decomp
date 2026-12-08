#include "common.h"
/** Lib_StDataCallback @ 0x800482DC (SLUS_009.24) [confirmed]
 * Read: DMACallback(3, func), i.e. the DMA 3 (CD-ROM) callback; called by StUnSetRing.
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

M2C_UNK DMACallback(M2C_UNK, s32);                  /* extern */

void Lib_StDataCallback(s32 arg0) {
    DMACallback(3, arg0);
}
