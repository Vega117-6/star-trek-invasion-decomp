#include "common.h"
/** WeaponCharge_AddParticle @ 0x800D9850 (GAME.OVL) [confirmed]
 * Read: first free particle (life +0x18 == 0, step 10, max 32): life=0x20, random angle 0..0xFFF (+0x1A), random
 * radius -800..800 (+0x1C), rgb from charge level +0x14 (>>6, >>6+0x32, >>5+0x64).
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

s16 Math_RandRange(M2C_UNK, M2C_UNK);               /* extern */

void WeaponCharge_AddParticle(void *arg0) {
    s32 var_v1;
    void *var_s0;

    var_v1 = 0;
    var_s0 = arg0;
loop_1:
    var_v1 += 1;
    if (M2C_FIELD(var_s0, s16 *, 0x18) == 0) {
        M2C_FIELD(var_s0, s16 *, 0x18) = 0x20;
        M2C_FIELD(var_s0, s16 *, 0x1A) = Math_RandRange(0, 0xFFF);
        M2C_FIELD(var_s0, s16 *, 0x1C) = Math_RandRange(-0x320, 0x320);
        M2C_FIELD(var_s0, s8 *, 0x1E) = (s8) ((u16) M2C_FIELD(arg0, u16 *, 0x14) >> 6);
        M2C_FIELD(var_s0, s8 *, 0x1F) = (s8) (((s32) (M2C_FIELD(arg0, u16 *, 0x14) << 0x10) >> 0x16) + 0x32);
        M2C_FIELD(var_s0, s8 *, 0x20) = (s8) (((s32) (M2C_FIELD(arg0, u16 *, 0x14) << 0x10) >> 0x15) + 0x64);
        return;
    }
    var_s0 += 0xA;
    if (var_v1 >= 0x20) {
        return;
    }
    goto loop_1;
}
