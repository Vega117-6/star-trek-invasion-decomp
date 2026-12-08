#include "common.h"
/** MuzzleFlash_Init @ 0x800DB92C (GAME.OVL) [confirmed]
 * Mem_Alloc(0xb0)=4 entries x 0x2c in g8011e0fc; zeroes the active field (short at +4) of each. Called from
 * Fx_InitAll.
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

s32 Mem_Alloc(M2C_UNK);                             /* extern */
extern s32 D_8011E0FC;

void MuzzleFlash_Init(void) {
    s32 temp_v0;
    s32 var_v1;
    void *var_v0;

    temp_v0 = Mem_Alloc(0xB0);
    var_v1 = 3;
    D_8011E0FC = temp_v0;
    var_v0 = temp_v0 + 0x84;
    do {
        M2C_FIELD(var_v0, s16 *, 4) = 0;
        var_v1 -= 1;
        var_v0 -= 0x2C;
    } while (var_v1 >= 0);
}
