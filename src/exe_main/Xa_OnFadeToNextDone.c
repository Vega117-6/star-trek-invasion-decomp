/** Xa_OnFadeToNextDone @ 0x800415F8 (SLUS_009.24) [confirmed]
 * Read: calls slot +0x18 of the driver (saves position), resets the level to 0x7F and sets flag 0x40 if there is
 * a next request.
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

extern M2C_UNK D_800699A0;

s32 Xa_OnFadeToNextDone(void *arg0) {
    M2C_FIELD(((void **)&D_800699A0)[M2C_FIELD(arg0, u8 *, 8)], M2C_UNK (**)(), 0x18)();
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s8 *, 5) = 0x7F;
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) | 0x40);
    }
    return 1;
}
