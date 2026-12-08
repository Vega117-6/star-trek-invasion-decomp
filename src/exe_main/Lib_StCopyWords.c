#include "common.h"
/** Lib_StCopyWords @ 0x800480CC (SLUS_009.24) [confirmed]
 * Read: copies n words from param_2 to param_1; only caller Lib_StReadyCallback.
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

void Lib_StCopyWords(s32 *arg0, s32 *arg1, u32 arg2) {
    s32 *var_a0;
    s32 *var_a1;
    s32 temp_v0;
    u32 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = 0;
    if (arg2 != 0) {
        do {
            temp_v0 = *var_a1;
            var_a1 = (s32 *)((u8 *)var_a1 + 4);
            var_v1 += 1;
            *var_a0 = temp_v0;
            var_a0 = (s32 *)((u8 *)var_a0 + 4);
        } while (var_v1 < arg2);
    }
}
