#include "common.h"
/** Math_InitSinTable @ 0x800190AC (SLUS_009.24) [confirmed]
 * fills 0x1000 shorts at 0x80056C98 with rsin(i) for i=0..0xFFF; called only from main.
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

s16 rsin(s32);                                      /* extern */
extern s16 D_80056C98;

void Math_InitSinTable(void) {
    s16 *var_s1;
    s32 var_s0;

    var_s0 = 0;
    var_s1 = &D_80056C98;
    do {
        *var_s1 = rsin(var_s0);
        var_s0 += 1;
        var_s1 = (s16 *)((u8 *)var_s1 + 2);
    } while (var_s0 < 0x1000);
}
