#include "common.h"
/** Debug_Print @ 0x80096374 (GAME.OVL) [guessed]
 * Empty body (return), called by Mission_MapHandleType 80096154 and Script_ForEachCompositeMember 80096638 in
 * the error branches; the debug printf name was removed, not verifiable from the code.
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

void Debug_Print(void) {

}
