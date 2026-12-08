#include "common.h"
/** Borg_DestroyRingPods @ 0x80107B5C (GAME.OVL) [confirmed]
 * Obj_Destroy of the 6 non-null pods 8011FDA0 and zeroes the table; only caller Borg_EndCoreBattle 80109948.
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

M2C_UNK Obj_Destroy(s32);                           /* extern */
extern s32 D_8011FDA0;

void Borg_DestroyRingPods(void) {
    s32 *var_s0;
    s32 temp_a0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &D_8011FDA0;
    do {
        temp_a0 = *var_s0;
        if (temp_a0 != 0) {
            Obj_Destroy(temp_a0);
            *var_s0 = 0;
        }
        var_s1 += 1;
        var_s0 = (s32 *)((u8 *)var_s0 + 4);
    } while (var_s1 < 6);
}
