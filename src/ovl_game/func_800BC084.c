/** Ship_UpdateDelayedAppear @ 0x800BC084 (GAME.OVL) [confirmed]
 * Callback +0x48 of the timer from Ship_StartTemporaryVanish: if ship +0xd0 is alive (+0xc) decrements +0xb8 and
 * at 0 calls Ship_StartAppear; then closes with +0x4c.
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

M2C_UNK Ship_StartAppear(void *);                   /* extern */

void Ship_UpdateDelayedAppear(void *arg0) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0xD0);
    if (M2C_FIELD(temp_a0, s8 *, 0xC) != 0) {
        temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) - 1;
        M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
        if (temp_v0 <= 0) {
            Ship_StartAppear(temp_a0);
            goto block_3;
        }
    } else {
block_3:
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
    }
}
