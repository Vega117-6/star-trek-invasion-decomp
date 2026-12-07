/** Trail_FreeAll @ 0x80024E98 (SLUS_009.24) [confirmed]
 * calls Trail_Unregister only on the first trail of obj_dati+0x4C, then Mem_Free of all trails in the chain
 * (+0x28) and zeroes the pointer; no null check; 6 callers (Obj_Destroy, Ship_EndWarpIn,
 * Ship_UpdateWarpJump/Out, Cutscene_FastForwardTimers, Ai_OrderSetTrail).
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

M2C_UNK Mem_Free(void *);                           /* extern */
M2C_UNK Trail_Unregister(void *);                   /* extern */

void Trail_FreeAll(void **arg0) {
    void *var_a0;
    void *var_s0;

    Trail_Unregister(M2C_FIELD(*arg0, void **, 0x4C));
    var_s0 = M2C_FIELD(M2C_FIELD(*arg0, void **, 0x4C), void **, 0x28);
    var_a0 = var_s0;
    if (var_s0 != NULL) {
        do {
            var_s0 = M2C_FIELD(var_s0, void **, 0x28);
            Mem_Free(var_a0);
            var_a0 = var_s0;
        } while (var_s0 != NULL);
    }
    Mem_Free(M2C_FIELD(*arg0, void **, 0x4C));
    M2C_FIELD(*arg0, void **, 0x4C) = NULL;
}
