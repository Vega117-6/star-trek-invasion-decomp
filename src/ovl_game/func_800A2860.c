/** Script_Cmd_SetTargetLabel @ 0x800A2860 (GAME.OVL) [confirmed]
 * Cmd 45, 4 args: Ship_SetFloatingText(mode -1): text a1 shown by Player_Update (0x8006ef74) under the ship only
 * if it is the locked target (0x8011e668); a2 = seconds (0 = permanent), a3 = BGR colour. 36 uses in 8 DSMs.
 */
#include "common.h"

void Ship_SetFloatingText(void *, s32 *, s32);
s32 Script_Cmd_SetTargetLabel(void *self, s32 *args) {
    Ship_SetFloatingText(self, args, -1);
    return 1;
}
