/** Tractor_Reset @ 0x800E0964 (GAME.OVL) [confirmed]
 * Called from Weapon_ClearSlots: zeroes +0x14 (sound), +0x5c (active), sets +0x58=0x14 and +0x5e=1000 in the
 * player's tractor structure.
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

void Tractor_Reset(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x5E) = 0x3E8;
    M2C_FIELD(arg0, s16 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0x14;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
}
