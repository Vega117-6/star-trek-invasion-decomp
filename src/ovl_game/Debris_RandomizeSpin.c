#include "common.h"
/** Debris_RandomizeSpin @ 0x8008920C (GAME.OVL) [confirmed]
 * Verified: +0x74 and +0x78 = Math_RandRange(1,5) (angular increment per frame on angles +0xE and +0x12 used by
 * Debris_UpdateDrift); called by Ship_BreakApart and Ship_SpawnDebrisPieces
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

s32 Math_RandRange(M2C_UNK, M2C_UNK);               /* extern */

void Debris_RandomizeSpin(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x74) = Math_RandRange(1, 5);
    M2C_FIELD(arg0, s32 *, 0x78) = Math_RandRange(1, 5);
}
