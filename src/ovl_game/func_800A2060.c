/** Script_Cmd_IsCurrentOrder @ 0x800A2060 (GAME.OVL) [confirmed]
 * Command 31 (2 args), 0 uses in the DSMs: Ai_IsCurrentOrder 800a2088 returns 1 if the ship is alive and its
 * type (short +0 of the 0x24 record at order-list index +0x60) equals arg1, otherwise 0xFFFF.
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

s32 Ai_IsCurrentOrder(s32, s32);                    /* extern */

s32 Script_Cmd_IsCurrentOrder(s32 arg0, void *arg1) {
    return Ai_IsCurrentOrder(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 4)) & 0xFFFF;
}
