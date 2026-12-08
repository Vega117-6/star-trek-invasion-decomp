#include "common.h"
/** BorgTube_DeactivateAllElements @ 0x800CE7A0 (GAME.OVL) [confirmed]
 * Cycles the 15 slots of tube+0x14 and calls BorgTube_DeactivateElement on the non-empty ones; callers the
 * states 800d252c 800d25bc 800d28e8.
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

M2C_UNK BorgTube_DeactivateElement(void *, s32, M2C_UNK); /* extern */

void BorgTube_DeactivateAllElements(void *arg0) {
    s32 var_s0;
    void *var_s1;

    var_s0 = 0;
    var_s1 = arg0;
    do {
        if (M2C_FIELD(var_s1, s32 *, 0x14) != 0) {
            BorgTube_DeactivateElement(arg0, var_s0, 0);
        }
        var_s0 += 1;
        var_s1 += 4;
    } while (var_s0 < 0xF);
}
