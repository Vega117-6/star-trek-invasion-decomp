/** Path_GetFirstNodeAny @ 0x8007FD34 (GAME.OVL) [confirmed]
 * RENAMED: searches with Path_FindLinkedNode(node, id +0, flag 0); in the normal branch finds nodes whose +4
 * equals own +0 (predecessors) or +0 equals (siblings), then climbs back to the start of the chain; not the last
 * node. In the alternate branch 8011c278 the key is node +4. Sole caller Ai_FollowPath (reverse direction).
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

u16 *Path_FindLinkedNode(u16 *, u16, M2C_UNK);      /* extern */

u16 *Path_GetFirstNodeAny(u16 *arg0) {
    u16 *temp_v0;
    u16 *var_s0;

    var_s0 = arg0;
loop_1:
    temp_v0 = Path_FindLinkedNode(var_s0, *var_s0, 0);
    if (temp_v0 != NULL) {
        var_s0 = temp_v0;
        goto loop_1;
    }
    return var_s0;
}
