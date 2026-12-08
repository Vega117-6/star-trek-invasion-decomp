#include "common.h"
/** Ship_UpdateVanish @ 0x800A5AC8 (GAME.OVL) [confirmed]
 * Read: if the ship is alive and +0xb8==0x5a Snd_PlayAtPosition(0x13), decrements, and at 0 calls +0x4C.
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

M2C_UNK Snd_PlayAtPosition(void *, M2C_UNK);        /* extern */

void Ship_UpdateVanish(void *arg0) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0xD0);
    if (M2C_FIELD(temp_a0, s8 *, 0xC) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0xB8) == 0x5A) {
            Snd_PlayAtPosition(temp_a0 + 0x14, 0x13);
        }
        temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) - 1;
        M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
        if (temp_v0 <= 0) {
            goto block_4;
        }
    } else {
block_4:
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
    }
}
