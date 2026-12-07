/** Text_AppendString @ 0x80085928 (FRONTEND.OVL) [confirmed]
 * Appends string param_2 at the write cursor *param_1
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

void Text_AppendString(u8 **arg0, s8 *arg1) {
    s8 *var_a1;
    u8 var_v1;

    var_a1 = arg1;
    var_v1 = (u8) *var_a1;
    if (*var_a1 != 0) {
        do {
            **arg0 = var_v1;
            var_a1 += 1;
            *arg0 += 1;
            var_v1 = (u8) *var_a1;
        } while (*var_a1 != 0);
    }
}
