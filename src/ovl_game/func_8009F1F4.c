/** Script_RaiseEvent @ 0x8009F1F4 (GAME.OVL) [confirmed]
 * Args (node, key, event code, argument pointer, n): if node!=0xffff calls Script_ScanNodeTriggers; then
 * 8011c2d4=1. 13 callers (Mission_PostShipEvent 800ad7e0, Script_DispatchEvent 80096384, Player_*LockMode, ...).
 * Events in docs/missions.md 3.3.
 */
#include "common.h"

extern u8 D_8011C2D4;
void Script_ScanNodeTriggers(s32, u8, u8, s32, s32);
void Script_RaiseEvent(s32 id, u8 a, u8 b, s32 c, u16 d) {
    if ((u16)id != 0xFFFF) {
        Script_ScanNodeTriggers(id, a, b, c, d);
    }
    D_8011C2D4 = 1;
}
