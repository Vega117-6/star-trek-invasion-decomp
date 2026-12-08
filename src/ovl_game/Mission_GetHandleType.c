#include "common.h"
/** Mission_GetHandleType @ 0x8009623C (GAME.OVL) [confirmed]
 * Returns (handle>>16)&0xff; only caller Mission_ResolveHandle 80096118, which then translates it with
 * Mission_MapHandleType (0, 1, 0x16).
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

s32 Mission_GetHandleType(u32 arg0) {
    return (arg0 >> 0x10) & 0xFF;
}
