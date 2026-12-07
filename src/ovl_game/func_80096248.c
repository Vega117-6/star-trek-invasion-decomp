/** Script_GetTriggerIndex @ 0x80096248 (GAME.OVL) [confirmed]
 * Returns (param_1 - 8011c2a0) / 0x30: index of the trigger in the table.
 */
#include "common.h"

extern u8 *D_8011C2A0;
u16 Script_GetTriggerIndex(u8 *t) {
    return (u32)(t - D_8011C2A0) / 48;
}
