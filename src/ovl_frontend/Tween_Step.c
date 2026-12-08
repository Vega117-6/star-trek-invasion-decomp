#include "common.h"
/** Tween_Step @ 0x800793F4 (FRONTEND.OVL) [confirmed]
 * If delay +0x18 is 0 advances the x axis then the y axis (Tween_StepAxis) and returns 1 at end of run,
 * otherwise decrements the delay
 */

typedef struct { s32 cur; s32 target; s32 speed; } TweenAxis;
typedef struct { TweenAxis a; TweenAxis b; s32 delay; } Tween;

s32 Tween_StepAxis(TweenAxis *);

s32 Tween_Step(Tween *t) {
    if (t->delay < 0) {
        return 0;
    }
    if (t->delay != 0) {
        t->delay--;
        return 0;
    }
    if (Tween_StepAxis(&t->a) == 1) {
        t->b.cur = t->b.target;
        return 1;
    }
    if (Tween_StepAxis(&t->b) == 1) {
        t->a.cur = t->a.target;
        return 1;
    }
    return 0;
}
