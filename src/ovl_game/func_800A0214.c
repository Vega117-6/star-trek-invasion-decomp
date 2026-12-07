/** Script_NopBeginApply @ 0x800A0214 (GAME.OVL) [confirmed]
 * Empty body; only caller Script_ApplyToTarget (jal 8009fdd4) before ApplyToShip on a single object when byte +8
 * of the composite member is not 0xff (args: byte, 8011d558).
 */
#include "common.h"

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

void Script_NopBeginApply(void) {

}
