/** Script_Cmd_SetWeaponsEnabled @ 0x800A3CE4 (GAME.OVL) [confirmed]
 * Cmd 91, 1 arg: 0x8005902c = a0; Player_UpdateWeapons (0x8007a19c l.245, 333) does not fire if 0; default 1 in
 * Game_ResetGlobals. 2 uses (MISS1, MISS1A) with 0.
 */
#include "common.h"

extern u8 D_80058E1A[];

s32 Script_Cmd_SetWeaponsEnabled(void *thread, s32 *args) {
    *(s32 *)(D_80058E1A + 0x212) = args[0];
    return 1;
}
