/** DecDCTReset @ 0x80090CA8 (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: with 0 also restores the callbacks (0x80048520), then MDEC_reset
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

M2C_UNK MDEC_reset(s32);                            /* extern */
M2C_UNK ResetCallback();                            /* extern */

void DecDCTReset(s32 arg0) {
    if (arg0 == 0) {
        ResetCallback();
    }
    MDEC_reset(arg0);
}
