/** Proj_ShutdownPool @ 0x80071F6C (GAME.OVL) [confirmed]
 * Calls Proj_FlushDeleted, then Proj_Kill on each active element of g8011a1e4 (byte +0 != 0) and
 * Mem_Free(g8011a1e0); called by Game_Main.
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

M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Proj_FlushDeleted();                        /* extern */
M2C_UNK Proj_Kill(void *);                          /* extern */
extern s32 D_8011A1E0;
extern void *D_8011A1E4;

void Proj_ShutdownPool(void) {
    void *var_s0;

    Proj_FlushDeleted();
    var_s0 = D_8011A1E4;
    if (var_s0 != NULL) {
        do {
            if (M2C_FIELD(var_s0, u8 *, 0) != 0) {
                Proj_Kill(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x68);
        } while (var_s0 != NULL);
    }
    Mem_Free(D_8011A1E0);
}
