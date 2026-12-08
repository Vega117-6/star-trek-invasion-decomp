#include "common.h"
/** Ai_IsPlacedObjectAlive @ 0x800A0414 (GAME.OVL) [confirmed]
 * Renamed (ex IsOrderTargetAlive): the argument is always a placed object of the .DSM (0x24 bytes, +0x1C =
 * entity, +0x20 bit 0 = not created/destroyed), i.e. the slot+4 recipient of the order or an arg1/arg2 object,
 * not the order target. Returns 1 if the entity exists, the bit is off and obj+0xC != 0. Used by all order
 * handlers, Ai_PushOrder, Ai_InitPathFollow.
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

s32 Ai_IsPlacedObjectAlive(void *arg0) {
    s32 var_v1;
    void *temp_a0;

    var_v1 = 1;
    if ((M2C_FIELD(arg0, void **, 0x1C) == NULL) || (M2C_FIELD(arg0, u8 *, 0x20) & 1)) {
        var_v1 = 0;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x1C);
    if ((temp_a0 != NULL) && (M2C_FIELD(temp_a0, s8 *, 0xC) == 0)) {
        var_v1 = 0;
    }
    return var_v1;
}
