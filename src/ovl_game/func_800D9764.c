#include "common.h"
/** WeaponCharge_Init @ 0x800D9764 (GAME.OVL) [confirmed]
 * Read: Mem_Alloc(0x2b0)=2 entries of 0x158 in 8011E0F0, zeroes the ship pointer +0 of each; from Fx_InitAll.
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

s32 *Mem_Alloc(M2C_UNK);                            /* extern */
extern s32 *D_8011E0F0;

void WeaponCharge_Init(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v0 = Mem_Alloc(0x2B0);
    var_v1 = 2;
    D_8011E0F0 = var_v0;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 = (s32 *)((u8 *)var_v0 + 0x158);
    } while (var_v1 > 0);
}
