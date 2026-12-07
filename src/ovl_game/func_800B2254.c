/** Weapon_FireStunWeapon @ 0x800B2254 (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'STUN WEAPON' by Weapon_BuildSecondaryList.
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

void *Weapon_FireAllHardpoints();                   /* extern */

void Weapon_FireStunWeapon(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0xFC) & 0x60000) {
        temp_v0 = Weapon_FireAllHardpoints();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, u16 *, 8) = (u16) (M2C_FIELD(temp_v0, u16 *, 8) | 0x10);
        }
    }
}
