/** Tween_StepAxis @ 0x80079480 (FRONTEND.OVL) [confirmed]
 * Moves value toward target (16.16) by one step without overshooting; returns 1 when it arrives
 */
#include "common.h"

typedef struct { s32 cur; s32 target; s32 step; } Tween;

s32 Tween_StepAxis(Tween *t) {
    s32 cur = t->cur;
    s32 tgt;
    s32 v;
    if (cur != t->target) {
        if (cur < t->target) {
            t->cur = v = cur + t->step;
            tgt = t->target;
            if (v < tgt) goto out;
        } else {
            t->cur = v = cur - t->step;
            tgt = t->target;
            if (tgt < v) goto out;
        }
        t->cur = tgt;
        return 1;
    }
out:
    return 0;
}
