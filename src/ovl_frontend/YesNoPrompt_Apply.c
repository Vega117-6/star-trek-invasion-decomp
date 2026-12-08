#include "common.h"
/** YesNoPrompt_Apply @ 0x8008A138 (FRONTEND.OVL) [confirmed]
 * Writes option +0 to 0x800937E8: 0 for widget 499 (YES), 1 for widget 500 (NO). Both choices were observed by
 * opening the screen via debug. Frontend_SelectStartScreen skips the selector if the field is -1; initial value
 * verified in NTSC-U.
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

void YesNoPrompt_Apply(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s16 *, 0x10) == 0x1F3) {
        *M2C_FIELD(arg0, s32 **, 0x10) = 0;
        return;
    }
    *M2C_FIELD(arg0, s32 **, 0x10) = 1;
}
