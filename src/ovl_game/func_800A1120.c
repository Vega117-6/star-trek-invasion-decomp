/** Script_Cmd_SetAmbientColor @ 0x800A1120 (GAME.OVL) [confirmed]
 * Native command 11 (3 args): saves R,G,B in 0x8005c484/86/88 and calls SetBackColor.
 */
#include "common.h"

void SetBackColor(s16, s16, s16);
extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;

s32 Script_Cmd_SetAmbientColor(void *ctx, s32 *args) {
    s32 r, g, b;
    r = *args;
    args++;
    g = *args;
    b = args[1];
    D_8005C484 = r;
    D_8005C486 = g;
    D_8005C488 = b;
    SetBackColor(r, g, b);
    return 1;
}
