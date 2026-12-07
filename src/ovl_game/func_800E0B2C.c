/** Tractor_Stop @ 0x800E0B2C (GAME.OVL) [confirmed]
 * Callback with +0x54=tractor structure: Snd_Stop(+0x14), closes object +0x10 with its +0x4c, zeroes +0x5c and
 * closes itself with +0x4c.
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

M2C_UNK Snd_Stop(s32);                              /* extern */

void Tractor_Stop(void *arg0) {
    void *temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x54);
    Snd_Stop(M2C_FIELD(temp_s0, s32 *, 0x14));
    temp_a0 = M2C_FIELD(temp_s0, void **, 0x10);
    M2C_FIELD(temp_s0, s32 *, 0x14) = 0;
    if (temp_a0 != NULL) {
        M2C_FIELD(temp_a0, M2C_UNK (**)(void *), 0x4C)(temp_a0);
        M2C_FIELD(temp_s0, void **, 0x10) = NULL;
    }
    M2C_FIELD(temp_s0, s16 *, 0x5C) = 0;
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
