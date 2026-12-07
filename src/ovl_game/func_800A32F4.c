/** Script_Cmd_FadeScreen @ 0x800A32F4 (GAME.OVL) [confirmed]
 * Cmd 63, 5 args: Color_InitFade(0x80058d78 from the current colour to R,G,B=a0..a2, a3 frames (not *30), 1);
 * 0x80058d90=1 if black, otherwise 2; 0x80058d92=a4. 86 uses in 19 DSMs (a3: 15 x21, 1 x17, 30 x14; a4: 0 x47, 1
 * x39).
 */
#include "common.h"

/* Script command: starts a screen fade towards the given colour. */
extern void Color_InitFade(void *, s32, s32, s32, s32);
extern s32 D_80058D78[];
extern s32 D_80058D7C;
extern s32 D_80058D80;
extern s16 D_80058D90;
extern s16 D_80058D92;

s32 Script_Cmd_FadeScreen(void *ctx, s32 *args) {
    s32 red;
    s32 green;
    s32 blue;
    s32 duration;
    s32 frames;
    s32 pos;
    s32 colour;
    s32 flag;

    red = *args;
    args++;
    green = *args;
    args++;
    blue = *args;
    args++;
    duration = *args;
    frames = args[1];

    flag = 1;
    if (duration == 0) {
        duration = 1;
    }
    pos = red + (green << 8) + (blue << 16);
    colour = (D_80058D78[0] >> 8) + ((D_80058D7C >> 8) << 8) + ((D_80058D80 >> 8) << 16);
    Color_InitFade(D_80058D78, colour, pos, duration, flag);
    /* store in every branch: cross-jumping merges them only after sched2 */
    if (red != 0) {
        D_80058D90 = 2;
    } else if (green != 0) {
        D_80058D90 = 2;
    } else if (blue != 0) {
        D_80058D90 = 2;
    } else {
        D_80058D90 = 1;
    }
    D_80058D92 = (s16)frames;
    return 1;
}
