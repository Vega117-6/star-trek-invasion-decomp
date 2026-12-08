#include "common.h"
/** Borg_DestroyObject @ 0x800D3670 (GAME.OVL) [confirmed]
 * Wrapper of Obj_Destroy; installed by Borg_InitLevel 800d3690 (line 325) as callback +0x4c (destruction) of the
 * Borg ship +0x5c4; no direct call.
 */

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

M2C_UNK Obj_Destroy();                                 /* extern */

void Borg_DestroyObject(void) {
    Obj_Destroy();
}
