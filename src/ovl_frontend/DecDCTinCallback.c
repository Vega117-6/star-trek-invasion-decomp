#include "common.h"
/** DecDCTinCallback @ 0x80090F20 (FRONTEND.OVL) [confirmed]
 * libpress: DMACallback(0, func), DMA channel 0 = MDEC in; the twin DecDCToutCallback (0x80090F44) uses channel
 * 1.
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

void DecDCTinCallback(s32 arg0) {
    DMACallback(0, arg0);
}
