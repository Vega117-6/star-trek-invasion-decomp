#include "common.h"
/** Obj_DestroyAll @ 0x800302C8 (SLUS_009.24) [confirmed]
 * Walks the active list (head 0x80065F4C, link +0x130) calling the destructor callback +0x4C (Obj_Destroy by
 * default), then Obj_FlushPendingFrees. Called from Game_Main and Frontend_Main.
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

M2C_UNK Obj_FlushPendingFrees();                    /* extern */
extern void *D_80065F4C;

void Obj_DestroyAll(void) {
    void *var_s0;

    var_s0 = D_80065F4C;
    if (var_s0 != NULL) {
        do {
            M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x4C)(var_s0);
            var_s0 = M2C_FIELD(var_s0, void **, 0x130);
        } while (var_s0 != NULL);
    }
    Obj_FlushPendingFrees();
}
