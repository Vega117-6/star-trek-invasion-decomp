/** Pool_FreeChain @ 0x8003C4C8 (SLUS_009.24) [confirmed]
 * Follows the +4 chain calling Pool_Free on each node until NULL. No caller in the decompile.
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

M2C_UNK Pool_Free(void *);                          /* extern */

void Pool_FreeChain(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != NULL) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 4);
            Pool_Free(var_a0);
            var_a0 = temp_s0;
        } while (var_a0 != NULL);
    }
}
