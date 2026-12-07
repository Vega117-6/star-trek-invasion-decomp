/** Fx_InitHitBursts @ 0x8010FB38 (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: Mem_Alloc(0x3C0) = 16 elements of 0x3C bytes at 0x8012116C, zeroes life (int +0x14) of
 * each and the ring index 0x80121160.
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

s32 Mem_Alloc(M2C_UNK);                             /* extern */
extern s32 D_80121160;
extern s32 D_8012116C;

void Fx_InitHitBursts(void) {
    s32 temp_v0;
    s32 var_v1;
    void *var_v0;

    temp_v0 = Mem_Alloc(0x3C0);
    var_v1 = 0xF;
    D_8012116C = temp_v0;
    var_v0 = temp_v0 + 0x384;
    do {
        M2C_FIELD(var_v0, s32 *, 0x14) = 0;
        var_v1 -= 1;
        var_v0 -= 0x3C;
    } while (var_v1 >= 0);
    D_80121160 = 0;
}
