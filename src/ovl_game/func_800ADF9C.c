/** Fx_AllocSpark @ 0x800ADF9C (GAME.OVL) [confirmed]
 * Verified: returns 0x8011D61C + 0x80116A08*0x24, clears +0x12/+0x13 (previous-position valid flag for the
 * viewport) and +0x20, sets +0x1F=1, advances the index with wrap-around at DAT_8005905C (circular buffer,
 * overwrites the oldest), 0x8011D618=1. Callers: Fx_SpawnSparkBurst, Fx_SpawnSparkJet, Beam_SpawnSparks.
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

extern M2C_UNK D_8005905A;
extern s32 D_80116A08;
extern s32 D_8011D618;
extern s32 D_8011D61C;

void *Fx_AllocSpark(void) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = D_8011D61C + (D_80116A08 * 0x24);
    M2C_FIELD(temp_a0, s8 *, 0x12) = 0;
    M2C_FIELD(temp_a0, s8 *, 0x13) = 0;
    M2C_FIELD(temp_a0, s8 *, 0x1F) = 1;
    M2C_FIELD(temp_a0, s8 *, 0x20) = 0;
    temp_v0 = D_80116A08 + 1;
    D_80116A08 = temp_v0;
    if (temp_v0 >= M2C_FIELD(&D_8005905A, s16 *, 2)) {
        D_80116A08 = 0;
    }
    D_8011D618 = 1;
    return temp_a0;
}
