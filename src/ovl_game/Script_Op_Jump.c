#include "common.h"
/** Script_Op_Jump @ 0x8009E3D8 (GAME.OVL) [confirmed]
 * Opcode 66: unconditional relative big-endian s16 jump.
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

s32 Script_Op_Jump(void **arg0, s32 arg1, s32 arg2) {
    void *temp_v1;

    temp_v1 = *arg0;
    *arg0 = temp_v1 + ((M2C_FIELD(temp_v1, u8 *, 0) << 8) | M2C_FIELD(temp_v1, u8 *, 1));
    return arg2;
}
