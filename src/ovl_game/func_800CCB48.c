/** Snd_PickExplosionHuge @ 0x800CCB48 (GAME.OVL) [confirmed]
 * Read: sole instruction Snd_PickExplosionLarge(); used by Snd_PlayExplosion for size >= 4.
 */
#include "common.h"

/* identical to CdFlush (matched), with its names changed by decomp.wtf */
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

M2C_UNK Snd_PickExplosionLarge();                                 /* extern */

void Snd_PickExplosionHuge(void) {
    Snd_PickExplosionLarge();
}
