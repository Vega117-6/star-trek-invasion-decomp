#include "common.h"
/** Fx_FreeExplosions @ 0x80109E38 (GAME.OVL) [confirmed]
 * Sole caller Fx_FreeAll: Mem_Free of the 7 sprite buffers (+0x48 of each explosion, stride 0x60) and then of
 * the pool 0x80121174.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_80121174;

void Fx_FreeExplosions(void) {
    s32 temp_a0;
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = M2C_FIELD((var_s0 + D_80121174), s32 *, 0x48);
        var_s1 += 1;
        var_s0 += 0x60;
        Mem_Free(temp_a0);
    } while (var_s1 < 7);
    Mem_Free(D_80121174);
}
