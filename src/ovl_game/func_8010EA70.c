#include "common.h"
/** Fx_EmptyHitDebrisHook @ 0x8010EA70 (GAME.OVL) [confirmed]
 * Empty body (jr ra, no useful instruction). Sole caller Fx_TrySpawnHitDebris, in the branch where
 * Borg_IsAdaptedToWeapon is nonzero. The decompiler comment 'SsUtVibrateOff' is spurious.
 */

/* identical to func_80023524 (matched), with its names changed by decomp.wtf */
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

void Fx_EmptyHitDebrisHook(void) {

}
