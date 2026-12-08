#include "common.h"
/** Color_StepFade @ 0x800289B8 (SLUS_009.24) [confirmed]
 * subtracts the steps from the three components, decrements the counter and at zero reloads it inverting the
 * steps (ping-pong); returns true at the direction change.
 */

typedef struct ColorFade {
    s32 r;
    s32 g;
    s32 b;
    s16 stepR;
    s16 stepG;
    s16 stepB;
    u16 frames;
    u16 framesReset;
} ColorFade;

s32 Color_StepFade(ColorFade *fade) {
    s32 finished = 0;

    fade->r -= fade->stepR;
    fade->g -= fade->stepG;
    fade->b -= fade->stepB;
    fade->frames--;
    if ((s16)fade->frames <= 0) {
        finished = 1;
        fade->frames = fade->framesReset;
        fade->stepR = -fade->stepR;
        fade->stepG = -fade->stepG;
        fade->stepB = -fade->stepB;
    }
    return finished;
}
