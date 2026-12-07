/** Tween_ApplyBrightness @ 0x800795C4 (FRONTEND.OVL) [confirmed]
 * Tween_Step and copies the integer value into r,g,b of the primitive
 */
#include "common.h"

s32 Tween_Step(void *);

typedef struct TweenState {
    s32 value;
} TweenState;

/* the result of Tween_Step stays in $v0 and is returned */
s32 Tween_ApplyBrightness(void *out, void *state) {
    TweenState *s = state;
    s32 stepResult;
    u32 value;

    stepResult = Tween_Step(state);
    value = (u32)(s->value + 0x8000) >> 16;
    *((u8 *)out + 6) = value;
    *((u8 *)out + 5) = value;
    *((u8 *)out + 4) = value;
    return stepResult;
}
