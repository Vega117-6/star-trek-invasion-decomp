/** Script_Cmd_WarpIn @ 0x800A09F4 (GAME.OVL) [confirmed]
 * Command 7 (4 args): arg0 target, arg1 arrival nav object, arg2 (0: speed from ship type, 1: arrives at speed
 * 0), arg3 (1: screen flash). Applies Script_WarpInObject. 349 uses/30 files.
 */
#include "common.h"

void Script_WarpInObject();
void Script_ApplyToTargetReset(s32 target, s32 *args, void (*fn)());

s32 Script_Cmd_WarpIn(void *thread, s32 *args) {
    Script_ApplyToTargetReset(args[0], args + 1, Script_WarpInObject);
    return 1;
}
