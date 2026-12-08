#include "common.h"
/** Obj_UpdateCountdownDestroy @ 0x80030BC4 (SLUS_009.24) [confirmed]
 * Update installed (+0x48) by Obj_Destroy for live objects with +0xB8=1: decrements +0xB8 and at <1 calls
 * Obj_Destroy, which queues the object for release. Two-phase destruction. No direct caller.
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

M2C_UNK Obj_Destroy();                              /* extern */

void Obj_UpdateCountdownDestroy(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) - 1;
    M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
    if (temp_v0 <= 0) {
        Obj_Destroy();
    }
}
