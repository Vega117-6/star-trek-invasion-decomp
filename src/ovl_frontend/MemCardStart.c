#include "common.h"
/** MemCardStart @ 0x80091704 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: clears the event stack and opens the card events (Lib_McrdOpenEvents)
 */

extern void Lib_McrdClearEventStack(void);
extern void Lib_McrdOpenEvents(void);
extern void Lib_McrdPollCallback(void);
extern void VSyncCallbacks(s32, void (*)(void));
typedef struct { s32 a, b, c, d, e; } MemCardState;
extern MemCardState D_800AFBC8;
void MemCardStart(void) {
    MemCardState *p;
    Lib_McrdClearEventStack();
    p = (MemCardState *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->e = -1;
    Lib_McrdOpenEvents();
    VSyncCallbacks(7, Lib_McrdPollCallback);
}
