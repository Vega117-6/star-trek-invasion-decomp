/** Script_Cmd_VibratePad @ 0x800A33DC (GAME.OVL) [confirmed]
 * Cmd 64, 3 args: Pad_StartVibrationRamp(a0 duration, a1 initial force 0..255, a2 final force). 16 uses in 5
 * DSMs.
 */
#include "common.h"

/* identical to Script_Cmd_ScreenFlash (matched), with its names changed by decomp.wtf */
void Pad_StartVibrationRamp(s32 a, s32 b, s32 c);

s32 Script_Cmd_VibratePad(void *self, s32 *args) {
    s32 a;
    s32 b;

    a = *args;
    args++;
    b = *args;
    args++;
    Pad_StartVibrationRamp(a, b, args[0]);
    return 1;
}
