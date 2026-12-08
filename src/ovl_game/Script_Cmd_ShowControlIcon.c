#include "common.h"
/** Script_Cmd_ShowControlIcon @ 0x800A34A4 (GAME.OVL) [confirmed]
 * Cmd 66, 4 args: Hud_ShowControlIcon(a0 icon 0..9, a1*30 duration, a2, a3) with Obj_Create class 7, callback
 * +0x48 Hud_UpdateControlIcon; a2 = x (59..332), a3 = y (30/42/50). 22 uses in 5 DSMs (MISS1 tutorial).
 */

void Hud_ShowControlIcon(s32, s32, s32, s32);
s32 Script_Cmd_ShowControlIcon(void *self, s32 *args) {
    s32 a, b;
    a = *args;
    args++;
    b = *args;
    args++;
    Hud_ShowControlIcon(a, b * 30, args[0], args[1]);
    return 1;
}
