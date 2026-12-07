/** Fx_DestroySpriteBurst @ 0x80091390 (GAME.OVL) [confirmed]
 * Verified: walks the block chain from +0x54 following +0x6D8 with Mem_Free, then Obj_Destroy; installed in
 * +0x4C by Fx_SpawnSpriteBurst (the DAT_8005904C pointer is not cleared here).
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
M2C_UNK Obj_Destroy(void *);                        /* extern */

void Fx_DestroySpriteBurst(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = M2C_FIELD(arg0, void **, 0x54);
    if (var_a0 != NULL) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 0x6D8);
            Mem_Free(var_a0);
            var_a0 = temp_s0;
        } while (var_a0 != NULL);
    }
    Obj_Destroy(arg0);
}
