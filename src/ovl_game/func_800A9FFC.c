/** Ai_OrderStopScriptedFire @ 0x800A9FFC (GAME.OVL) [confirmed]
 * Order 24: sets state 1 (2->1, otherwise 0 = off) in the ext+0x94 entries and frees the turret list ext+0x98;
 * Ai_FinishOrder.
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

M2C_UNK Ai_FinishOrder(void **);                    /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Mem_Free(void *);                           /* extern */

void Ai_OrderStopScriptedFire(void *arg0) {
    void **temp_s1;
    void *temp_a0;
    void *temp_s0;
    void *var_a0;
    void *var_s0;
    void *var_v1;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_s1 = M2C_FIELD(temp_s0, void ***, 0x1C);
        var_v1 = M2C_FIELD(*temp_s1, void **, 0x94);
        if (var_v1 != NULL) {
            do {
                if (M2C_FIELD(var_v1, s16 *, 0xC) != 2) {
                    M2C_FIELD(var_v1, s16 *, 0xC) = 0;
                } else {
                    M2C_FIELD(var_v1, s16 *, 0xC) = 1;
                }
                var_v1 = M2C_FIELD(var_v1, void **, 8);
            } while (var_v1 != NULL);
        }
        var_a0 = M2C_FIELD(*temp_s1, void **, 0x98);
        if (var_a0 != NULL) {
            var_s0 = M2C_FIELD(var_a0, void **, 8);
            if (var_s0 != NULL) {
                do {
                    temp_a0 = var_s0;
                    var_s0 = M2C_FIELD(var_s0, void **, 8);
                    Mem_Free(temp_a0);
                } while (var_s0 != NULL);
                var_a0 = M2C_FIELD(*temp_s1, void **, 0x98);
            }
            Mem_Free(var_a0);
            M2C_FIELD(*temp_s1, void **, 0x98) = NULL;
        }
        Ai_FinishOrder(temp_s1);
    }
}
