#include "common.h"
/** ShieldBubble_Init @ 0x800DA2E0 (GAME.OVL) [confirmed]
 * Mem_Alloc(0x18) in g8011e0e8 = 2 entries of 0xc and zeroes the ship pointer (+0) of both; only caller
 * Fx_InitAll 800d6690.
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
extern s32 D_8011E0E8;

void ShieldBubble_Init(void) {
    s32 *var_v0;
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = Mem_Alloc(0x18);
    var_v1 = 1;
    D_8011E0E8 = temp_v0;
    var_v0 = temp_v0 + 0xC;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 = (s32 *)((u8 *)var_v0 - 0xC);
    } while (var_v1 >= 0);
}
