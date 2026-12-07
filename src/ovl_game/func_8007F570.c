/** Path_GetLastNode @ 0x8007F570 (GAME.OVL) [confirmed]
 * Follows Path_FindLinkedNode(.., flag 1) (true successors only) to the end; used by Player_CheckCinematicSkip
 * to find the end_obj to inspect for trigger 0x28.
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

void *Path_FindLinkedNode(void *, u16, M2C_UNK);    /* extern */

void *Path_GetLastNode(void *arg0) {
    void *temp_v0;
    void *var_s0;

    var_s0 = arg0;
loop_1:
    temp_v0 = Path_FindLinkedNode(var_s0, M2C_FIELD(var_s0, u16 *, 4), 1);
    if (temp_v0 != NULL) {
        var_s0 = temp_v0;
        goto loop_1;
    }
    return var_s0;
}
