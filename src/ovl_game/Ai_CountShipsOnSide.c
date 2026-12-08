#include "common.h"
/** Ai_CountShipsOnSide @ 0x80084D58 (GAME.OVL) [confirmed]
 * Counts the ships of list 80065F4C with +0xFC&0x4000 (hostile) and without +0x100&0x4000, excluding capitals if
 * param_1 != 0. Callers Script_Cmd_IsSideEmpty and Carrier_Update. The meaning of +0x100&0x4000 remains unknown.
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

extern void *D_80065F4C;

s32 Ai_CountShipsOnSide(s32 arg0) {
    s32 var_a1;
    void *var_v1;

    var_v1 = D_80065F4C;
    var_a1 = 0;
    if (var_v1 != NULL) {
        do {
            if ((!(arg0 & 0xFF) || !(M2C_FIELD(var_v1, s32 *, 0xFC) & 0x100000)) && (M2C_FIELD(var_v1, s32 *, 0xFC) & 0x4000) && !(M2C_FIELD(var_v1, s32 *, 0x100) & 0x4000)) {
                var_a1 += 1;
            }
            var_v1 = M2C_FIELD(var_v1, void **, 0x130);
        } while (var_v1 != NULL);
    }
    return var_a1;
}
