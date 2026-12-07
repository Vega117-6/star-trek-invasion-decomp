/** Color_InitFade @ 0x800288B0 (SLUS_009.24) [confirmed]
 * from two 24-bit RGB colours and a number of steps, computes the initial 8.8 value and the per-component
 * increment in the structure param_1 (+0..+8 values, +0xC..+0x10 steps, +0x12 counter).
 */
#include "common.h"

typedef struct ColorFade {
    s32 red; s32 green; s32 blue;
    s16 redStep; s16 greenStep; s16 blueStep; s16 frames; s16 frames2; s16 extra;
} ColorFade;
void Color_InitFade(ColorFade *fade, s32 from, s32 to, s32 frames, s32 extra) {
    s32 unused[2];
    s32 fromR = from & 0xFF;
    s32 fromG = from & 0xFF00;
    s32 fromB = (s32)(from & 0xFF0000) >> 16;
    s32 toG = (s32)(to & 0xFF00) >> 8;
    fade->red = fromR << 8;
    fade->green = fromG;
    fade->blue = fromB << 8;
    fade->frames2 = frames;
    fade->frames = frames;
    fade->extra = extra;
    fade->redStep = ((fromR - (to & 0xFF)) << 8) / frames;
    fade->greenStep = (((fromG >> 8) - toG) << 8) / frames;
    fade->blueStep = ((fromB - ((s32)(to & 0xFF0000) >> 16)) << 8) / frames;
}
