/** Script_Cmd_HudMessage @ 0x800A2630 (GAME.OVL) [confirmed]
 * Cmd 41, 5 args: Hud_ShowMessage(a0 title, a1 text, a2, a3, a4, 2, 0); a0/a1 are strings; a2 (3 x116, 5 x47),
 * a3 (50 x176) and a4 (160 x173) are parameters not yet decoded. 181 uses in 38 DSMs.
 */
#include "common.h"

void Hud_ShowMessage(s32, s32, s32, s32, s32, s32, s32);
s32 Script_Cmd_HudMessage(void *self, s32 *args) {
    s32 a, b, c, d;
    a = *args;
    args++;
    b = *args;
    args++;
    c = *args;
    args++;
    d = *args;
    Hud_ShowMessage(a, b, c, d, args[1], 2, 0);
    return 1;
}
