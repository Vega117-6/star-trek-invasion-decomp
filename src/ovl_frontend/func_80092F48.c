/** Lib_McrdPollCallback @ 0x80092F48 (FRONTEND.OVL) [confirmed]
 * Read: if the queue is not empty calls Lib_McrdPollEvent and at the end saves state/result in 0x800AFC10/14 and
 * calls the user callback 0x800AFC08; installed by MemCardStart.
 */
#include "common.h"

typedef struct { s32 a; s32 b; s32 busy; s32 pad[13]; void (*cb)(s32, s32); } McrdState;
typedef struct { s32 a; s32 b; } McrdResult;
extern McrdState D_800AFBC8;
extern McrdResult D_800AFC10;
s32 Lib_McrdIsIdle(void);
void Lib_McrdPollEvent(void);
#define ADDR(T,G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
void Lib_McrdPollCallback(void) {
    McrdState *p; McrdResult *r; void (*cb)(s32, s32); s32 t;
    if (Lib_McrdIsIdle() == 0) {
        Lib_McrdPollEvent();
        if (Lib_McrdIsIdle() != 0) {
            p = ADDR(McrdState, D_800AFBC8);
            *(volatile s32 *)&p->busy = 1;
            r = ADDR(McrdResult, D_800AFC10);
            r->a = *(volatile s32 *)&p->a;
            t = p->b; cb = p->cb;
            r->b = t;
            p->a = 0;
            p->b = 0;
            if (cb != 0) cb(r->a, r->b);
        }
    }
}
