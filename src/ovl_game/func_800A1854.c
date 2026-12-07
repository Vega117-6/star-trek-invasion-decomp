/** Script_Cmd_ScreenFlash @ 0x800A1854 (GAME.OVL) [confirmed]
 * Native command 20 (3 args): forwards to Fx_AddScreenFlash.
 */
#include "common.h"

void Fx_AddScreenFlash(s32 a, s32 b, s32 c);

s32 Script_Cmd_ScreenFlash(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = *args;
    args++;
    b = *args;
    args++;
    Fx_AddScreenFlash(a, b, args[0]);
    return 1;
}
