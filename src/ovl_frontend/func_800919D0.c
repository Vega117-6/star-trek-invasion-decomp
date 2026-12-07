/** MemCardAccept @ 0x800919D0 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: starts the full card test on the channel
 */
#include "common.h"

typedef struct McEvent { s32 busy; s32 result; s32 step; s32 chan; } McEvent;
extern char D_80075D74[];
s32 printf(const char *, ...);
void Lib_McrdPushEvent(void (*)(void), s32);
void Lib_McrdAcceptEvent(void);
extern McEvent D_800AFBC8;
s32 MemCardAccept(s32 chan) {
    McEvent *p = (McEvent *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    if (p->busy > 0) {
        printf(D_80075D74);
        return 0;
    }
    p->busy = 2;
    p->result = 0;
    p->step = 0;
    p->chan = chan;
    Lib_McrdPushEvent(Lib_McrdAcceptEvent, chan);
    return 1;
}
