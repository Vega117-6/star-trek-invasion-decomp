#include "common.h"
/** Script_Cmd_SetTargetLabelNumbered @ 0x800A2880 (GAME.OVL) [confirmed]
 * Cmd 93, 5 args: as cmd 45 but mode 1: format '%s %d' with a4 (global variable) appended to the text. 1 use
 * (MISS1A, 'HOLO SHIP', G0).
 */

void Ship_SetFloatingText(void *, s32 *, s32);
s32 Script_Cmd_SetTargetLabelNumbered(void *self, s32 *args) {
    Ship_SetFloatingText(self, args, 1);
    return 1;
}
