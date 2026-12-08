#include "common.h"
/** Snd_PickExplosionLarge @ 0x800CCAEC (GAME.OVL) [confirmed]
 * Read: LFSR, index %8 in the table at 0x80117078; used by Snd_PlayExplosion, Snd_PickExplosionHuge, debris.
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

extern M2C_UNK D_80117078;
extern s32 g_RandomSeed;

s32 Snd_PickExplosionLarge(void) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_v0;

    temp_v1 = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    temp_a0 = temp_v1 & 0x7FFFFFFF;
    g_RandomSeed = temp_v1;
    var_v0 = temp_a0;
    if (temp_a0 < 0) {
        var_v0 = temp_a0 + 7;
    }
    return *(&D_80117078 + ((temp_a0 - ((var_v0 >> 3) * 8))));
}
