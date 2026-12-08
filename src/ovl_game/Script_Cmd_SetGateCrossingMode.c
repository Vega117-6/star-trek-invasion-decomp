#include "common.h"
/** Script_Cmd_SetGateCrossingMode @ 0x800A4E84 (GAME.OVL) [confirmed]
 * VM command 122. Writes the argument to 0x8011E0F8. Gate_UpdateGlowAndCrossing uses value 0 to check the
 * player's ship and 1 to check the object tracked by the first player's tractor beam. Three calls in MISS1, all
 * with 1.
 */

/* identical to Script_Cmd_SetWeaponsEnabled (matched), with its names changed by decomp.wtf */
extern u8 D_8011DEE6[];

s32 Script_Cmd_SetGateCrossingMode(void *thread, s32 *args) {
    *(s32 *)(D_8011DEE6 + 0x212) = args[0];
    return 1;
}
