/** Snd_PickExplosionSmall @ 0x800CCA80 (GAME.OVL) [confirmed]
 * Read: LFSR, index %6 in the table at 0x80117060; used for size -1..0 and by Snd_UpdateAmbientExplosions.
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

extern M2C_UNK D_80117060;
extern s32 g_RandomSeed;

s32 Snd_PickExplosionSmall(void) {
    s32 temp_v0;

    temp_v0 = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = temp_v0;
    return *(&D_80117060 + (((temp_v0 & 0x7FFFFFFF) % 6)));
}
