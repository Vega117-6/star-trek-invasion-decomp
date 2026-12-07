/** Boss_PruneDeadParts @ 0x80100450 (GAME.OVL) [confirmed]
 * For i=0..5 clears bit i in data+0x3B if Boss_IsPartAlive(i) is false; called from states 6, 7, 8 of
 * Boss_Update.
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

s32 Boss_IsPartAlive(s32, s32);                     /* extern */

void Boss_PruneDeadParts(s32 arg0, void *arg1) {
    s32 temp_s0;
    s32 var_s1;

    var_s1 = 0;
    do {
        temp_s0 = var_s1 & 0xFFFF;
        if ((((s32) M2C_FIELD(arg1, u8 *, 0x3B) >> temp_s0) & 1) && (Boss_IsPartAlive(arg0, temp_s0) == 0)) {
            M2C_FIELD(arg1, u8 *, 0x3B) = (u8) (M2C_FIELD(arg1, u8 *, 0x3B) & ~(1 << temp_s0));
        }
        var_s1 += 1;
    } while ((u32) (var_s1 & 0xFFFF) < 6U);
}
