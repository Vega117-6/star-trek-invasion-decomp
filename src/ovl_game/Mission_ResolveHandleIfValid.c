#include "common.h"
/** Mission_ResolveHandleIfValid @ 0x800960EC (GAME.OVL) [guessed]
 * Verifies a handle: calls Mission_ResolveHandle(param_2) only if (flag&0x80)==0, otherwise does not write the
 * return value; callers Script_CheckEventParam (where 0x80 changes == into >=) and Script_BuildProximityWatches:
 * meaning of the bit not verified.
 */

s32 Mission_ResolveHandle(s32);
s32 Mission_ResolveHandleIfValid(s32 flags, s32 handle) {
    if (!(flags & 0x80)) {
        handle = Mission_ResolveHandle(handle);
    }
    return handle;
}
