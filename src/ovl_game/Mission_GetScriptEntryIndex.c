#include "common.h"
/** Mission_GetScriptEntryIndex @ 0x80096AB4 (GAME.OVL) [confirmed]
 * (p-8011c2f4)/0x1c & 0xFFFF: index of the section 9 function entry; only caller Script_StartAutoThread, which
 * passes it to Script_StartThread as the trigger id (thread+0x8f).
 */

extern u8 *D_8011C2F4;
u16 Mission_GetScriptEntryIndex(u8 *p) {
    return (u32)(p - D_8011C2F4) / 28;
}
