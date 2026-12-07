/** Mission_CountPairList @ 0x8009693C (GAME.OVL) [confirmed]
 * Counts 8-byte pairs until the first null field, handling a null pointer. Only caller
 * Script_BuildProximityWatches, on the list at +4 of the event descriptor (801199e4+ev*0x18+4). Like
 * Script_CountHandlerEntries but with a null check.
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

s32 Mission_CountPairList(s32 *arg0) {
    s32 *var_a0;
    s32 var_v1;

    var_a0 = arg0;
    var_v1 = 0;
    if ((var_a0 != NULL) && (*var_a0 != 0)) {
        do {
            var_a0 = (s32 *)((u8 *)var_a0 + 8);
            var_v1 += 1;
        } while (*var_a0 != 0);
    }
    return var_v1 & 0xFFFF;
}
