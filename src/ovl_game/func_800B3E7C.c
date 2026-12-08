#include "common.h"
/** Ship_FindNearestOther @ 0x800B3E7C (GAME.OVL) [confirmed]
 * Read: nearest live ship with flag +0xfc&4 (Math_ApproxDistance3), excluding param_1 and param_3, result in
 * *param_2; caller Ai_UpdateCloakAttack.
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

s32 Math_ApproxDistance3(s32, s32, s32, s32);       /* extern */
void *Obj_GetListHead(M2C_UNK);                     /* extern */

s32 Ship_FindNearestOther(void *arg0, void **arg1, s32 arg2) {
    s32 temp_a3;
    s32 temp_v0;
    s32 var_s2;
    void *var_s0;
    void *var_s3;

    var_s3 = NULL;
    var_s2 = 0x98967F;
    var_s0 = Obj_GetListHead(1);
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, s8 *, 0xC) != 0) && (M2C_FIELD(var_s0, s32 *, 0xFC) & 4) && (var_s0 != arg0) && (var_s0 != arg2)) {
                temp_a3 = M2C_FIELD(var_s0, s32 *, 0x14);
                temp_v0 = Math_ApproxDistance3(temp_a3 - M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(var_s0, s32 *, 0x18) - M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(var_s0, s32 *, 0x1C) - M2C_FIELD(arg0, s32 *, 0x1C), temp_a3);
                if (temp_v0 < var_s2) {
                    var_s2 = temp_v0;
                    var_s3 = var_s0;
                }
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x130);
        } while (var_s0 != NULL);
    }
    if (arg1 != NULL) {
        *arg1 = var_s3;
    }
    return var_s2;
}
