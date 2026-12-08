#include "common.h"
/** Obj_Detach @ 0x8008B8D0 (GAME.OVL) [confirmed]
 * Clears the active flag of entries of 0x8011b800 whose child (+0x10) is param_1; called by Ai_ClearOrders,
 * Ai_OrderReleaseShips, Script_DetachShip.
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

extern M2C_UNK D_8011B800;

void Obj_Detach(s32 arg0) {
    M2C_UNK *var_v1;
    s32 var_a1;

    var_v1 = &D_8011B800;
    var_a1 = 0;
    do {
        if ((M2C_FIELD(var_v1, s16 *, 0) != 0) && (M2C_FIELD(var_v1, s32 *, 0x10) == arg0)) {
            M2C_FIELD(var_v1, s16 *, 0) = 0;
        }
        var_a1 += 1;
        var_v1 = (M2C_UNK *)((u8 *)var_v1 + 0x2C);
    } while (var_a1 < 0x2D);
}
