#include "common.h"
/** Vortex_TriggerCollapse @ 0x800FD760 (GAME.OVL) [confirmed]
 * If +0x166 == 1 sets it to 2 and sets the timer +0xB8 = 1 (detonation starts on the next frame); installed in
 * +0x50 by Weapon_FireChargedType10Phaser and called from 800FDB4C when Vortex_PullShips returns 1.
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

void Vortex_TriggerCollapse(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x166);
    if (temp_v1 == 1) {
        M2C_FIELD(arg0, u8 *, 0x166) = 2U;
        M2C_FIELD(arg0, s32 *, 0xB8) = (s32) temp_v1;
    }
}
