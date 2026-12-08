#include "common.h"
/** VibrationMenu_Apply @ 0x8007B424 (FRONTEND.OVL) [confirmed]
 * Read: entry 0x9B -> option +7 = 1, otherwise 0, and writes 0x8005BD56 (vibration enable read by
 * Pad_SetVibration).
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

extern s16 D_8005BD56;

void VibrationMenu_Apply(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s16 *, 0x10) == 0x9B) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 7) = 1U;
    } else {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 7) = 0U;
    }
    D_8005BD56 = (s16) (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 7);
}
