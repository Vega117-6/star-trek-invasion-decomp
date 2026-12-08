#include "common.h"
/** Lib_DispatchVBlank @ 0x80048C98 (SLUS_009.24) [confirmed]
 * IRQ 0 handler registered by Lib_StartIntrVSync. Increments counter 0x80051160 and visits in order the eight
 * non-null callbacks in table 0x80051140.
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

extern M2C_UNK (*D_80051140)();
extern s32 D_80051160;

void Lib_DispatchVBlank(void) {
    M2C_UNK (**var_s0)();
    M2C_UNK (*temp_v0)();
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &D_80051140;
    D_80051160 += 1;
    do {
        temp_v0 = *var_s0;
        if (temp_v0 != NULL) {
            temp_v0();
        }
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 8);
}
