/** MotionLockMenu_Apply @ 0x8007B830 (FRONTEND.OVL) [hot]
 * Writes to option +6 the value 1 (DEFAULT, entry 0x97), 2 (LOCK 3RD PERSON, 0x99) or 0 (OFF, 0x98).
 * Player_UpdateControl uses the value copied to 0x8005BD54.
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

void MotionLockMenu_Apply(void *arg0, void *arg1) {
    s16 temp_a1;
    s8 var_v1;

    temp_a1 = M2C_FIELD(arg1, s16 *, 0x10);
    var_v1 = 0;
    if (temp_a1 != 0x97) {
        if (temp_a1 == 0x99) {
            var_v1 = 1;
            goto block_3;
        }
    } else {
block_3:
        var_v1 += 1;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s8 *, 6) = var_v1;
}
