#include "common.h"
/** Tween_ApplyPulse @ 0x80079618 (FRONTEND.OVL) [confirmed]
 * Tween_Step, then writes (value+0x8000)>>16 into r,g,b (prim+4..6); at end of run, if target != rest (+0x1C) it
 * resets it (flash and return), otherwise returns 1; caller WidgetAnim_Pulse
 */

s32 Tween_Step(void *);

typedef struct TweenState {
    s32 value;
    s32 current;
    s32 pad[5];
    s32 target;
} TweenState;

s32 Tween_ApplyPulse(void *out, void *state) {
    TweenState *s = state;
    s32 stepResult;
    u32 value;

    stepResult = Tween_Step(state);
    value = (u32)(s->value + 0x8000) >> 16;
    *((u8 *)out + 6) = value;
    *((u8 *)out + 5) = value;
    *((u8 *)out + 4) = value;
    if (stepResult == 0) {
        return 0;
    } else {
        if (s->current == s->target) {
            return 1;
        }
        s->current = s->target;
        return 0;
    }
}
