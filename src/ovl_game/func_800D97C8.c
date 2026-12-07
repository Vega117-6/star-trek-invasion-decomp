/** WeaponCharge_AllocSlot @ 0x800D97C8 (GAME.OVL) [confirmed]
 * Read: returns the first entry (stride 0x158) with ship +0 == 0, clearing its 32 particles (life u16 at
 * +0x18+10*i) and +0x16; 0 if full.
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

extern void *D_8011E0F0;

void *WeaponCharge_AllocSlot(void) {
    s32 var_v1;
    s32 var_v1_2;
    void *var_a0;
    void *var_v0;

    var_a0 = D_8011E0F0;
    var_v1 = 2;
loop_1:
    var_v1 -= 1;
    if (M2C_FIELD(var_a0, s32 *, 0) == 0) {
        var_v1_2 = 0x1F;
        var_v0 = var_a0 + 0x136;
        do {
            M2C_FIELD(var_v0, s16 *, 0x18) = 0;
            var_v1_2 -= 1;
            var_v0 -= 0xA;
        } while (var_v1_2 >= 0);
        M2C_FIELD(var_a0, s16 *, 0x16) = 0;
        return var_a0;
    }
    var_a0 += 0x158;
    if (var_v1 <= 0) {
        return NULL;
    }
    goto loop_1;
}
