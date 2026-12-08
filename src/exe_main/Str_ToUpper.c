#include "common.h"
/** Str_ToUpper @ 0x8002E274 (SLUS_009.24) [confirmed]
 * Converts the string to uppercase in place with toupper. Called from Res_FindByName.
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

u8 toupper(u8);                                     /* extern */

void Str_ToUpper(u8 *arg0) {
    u8 *var_s0;
    u8 var_a0;

    var_s0 = arg0;
    var_a0 = *var_s0;
    if (var_a0 != 0) {
        do {
            *var_s0 = toupper(var_a0);
            var_s0 += 1;
            var_a0 = *var_s0;
        } while (var_a0 != 0);
    }
}
