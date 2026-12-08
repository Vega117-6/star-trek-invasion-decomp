#include "common.h"
/** DualVessel_Cycle @ 0x80082618 (FRONTEND.OVL) [confirmed]
 * Read: next/previous ship (modulo 3) for player param_4 according to bit 0x80, then DualVessel_HideName and
 * HideStatBars.
 */

typedef struct { s32 hidden[2]; s32 cur[2]; s32 next[2]; } DVState;
typedef struct { s32 pad; DVState *st; } DVMenu;
void DualVessel_HideName(s32, DVMenu *, s32);
void DualVessel_HideStatBars(s32, DVMenu *, s32);

void DualVessel_Cycle(s32 arg0, DVMenu *m, s32 pad, s32 side) {
    DVState *st = m->st;
    s32 v = st->cur[side];
    if (pad & 0x80) {
        v--;
        if (v < 0) v += 3;
    } else {
        v++;
        if (v == 3) { v = 0; pad = 0; }
    }
    st->next[side] = v;
    st->hidden[side] = 0;
    DualVessel_HideName(arg0, m, side);
    DualVessel_HideStatBars(arg0, m, side);
}
