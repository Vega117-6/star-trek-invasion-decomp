/** DualVessel_UpdateBars @ 0x80082550 (FRONTEND.OVL) [confirmed]
 * Read: if the displayed ship (+8/+0xC) differs from the confirmed one (+0x10/+0x14) calls DualVessel_ShowName
 * and ShowStatBars and updates; for each player.
 */
#include "common.h"

typedef struct { s32 pad0; s32 pad4; s32 curA; s32 curB; s32 newA; s32 newB; } BarState;
typedef struct { s32 pad0; BarState *bars; } Vessel;

extern void DualVessel_ShowName(void *a, void *b, s32 c, s32 d);
extern void DualVessel_ShowStatBars(void *a, void *b, s32 c, s32 d);

s32 DualVessel_UpdateBars(void *a0, Vessel *a1) {
    BarState *bars = a1->bars;
    s32 changed = 0;

    if (bars->curA != bars->newA) {
        DualVessel_ShowName(a0, a1, 0, 0);
        DualVessel_ShowStatBars(a0, a1, 0, 0);
        bars->curA = bars->newA;
        changed = 1;
    }
    if (bars->curB != bars->newB) {
        DualVessel_ShowName(a0, a1, 1, 0);
        DualVessel_ShowStatBars(a0, a1, 1, 0);
        bars->curB = bars->newB;
        changed = 1;
    }
    return changed;
}
