/** Pickup_UpdateDespawnCountdown @ 0x800954D0 (GAME.OVL) [confirmed]
 * Installed in +0x48 by Weapon_OnPickup 8009525C right after Ship_StartVanish: decrements +0xB8 and at zero
 * calls destructor +0x4C; it is only the countdown after pickup, not the object's lifetime.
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

void Pickup_UpdateDespawnCountdown(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) - 1;
    M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
    if (temp_v0 <= 0) {
        M2C_FIELD(arg0, M2C_UNK (**)(), 0x4C)();
    }
}
