#include "common.h"
/** Script_Cmd_FadeAmbientColor @ 0x800A2460 (GAME.OVL) [confirmed]
 * Cmd 39, 4 args: ambient colour (SetBackColor, 0x8005c484/86/88, default 0x60) fades toward R,G,B=a0..a2 over
 * a3*30 frames; step 8.8 in 0x80058cd0.., counter 0x80058df6, applied by Gfx_UpdateBackColorFade. 2 uses,
 * MISS13A.
 */

extern s32 D_80058CC4;
extern s32 D_80058CC8;
extern s32 D_80058CCC;
extern s32 D_80058CD0;
extern s32 D_80058CD4;
extern s32 D_80058CD8;
extern s16 D_80058DF6;
extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;

s32 Script_Cmd_FadeAmbientColor(void *ctx, s32 *args) {
    s32 r;
    s32 g;
    s32 b;
    s32 frames;

    r = *args;
    args++;
    g = *args;
    args++;
    b = *args;
    frames = args[1] * 30;
    r = ((r - D_8005C484) << 8) / (s16)frames;
    g = ((g - D_8005C486) << 8) / (s16)frames;
    b = ((b - D_8005C488) << 8) / (s16)frames;
    D_80058CC4 = 0;
    D_80058CC8 = 0;
    D_80058CCC = 0;
    D_80058DF6 = frames;
    D_80058CD0 = r;
    D_80058CD4 = g;
    D_80058CD8 = b;
    return 1;
}
