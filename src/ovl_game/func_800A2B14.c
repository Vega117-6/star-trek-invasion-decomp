/** Script_Cmd_StopReinforcementWatch @ 0x800A2B14 (GAME.OVL) [confirmed]
 * Cmd 50, 1 arg: walks Obj_GetListHead(1) and calls +0x4c on objects with flag 0x200 and +0x54 == a0 (id given
 * to cmd 49). 6 uses in 4 DSMs; a0 in {1,2}.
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

void *Obj_GetListHead(M2C_UNK);                     /* extern */

s32 Script_Cmd_StopReinforcementWatch(s32 arg0, s32 *arg1) {
    s32 temp_s1;
    void *var_s0;

    temp_s1 = *arg1;
    var_s0 = Obj_GetListHead(1);
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, s32 *, 0x100) & 0x200) && (M2C_FIELD(var_s0, s32 *, 0x54) == temp_s1)) {
                M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x4C)(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x130);
        } while (var_s0 != NULL);
    }
    return 1;
}
