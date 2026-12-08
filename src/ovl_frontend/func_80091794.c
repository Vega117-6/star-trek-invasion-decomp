#include "common.h"
/** MemCardExist @ 0x80091794 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: starts the presence test on the channel; string 'Access Denied. : event multiple open'
 */

typedef struct McEvent { s32 busy; s32 result; s32 step; s32 chan; } McEvent;
extern char D_80075D74[];
s32 printf(const char *, ...);
void Lib_McrdPushEvent(void (*)(void), s32);
void Lib_McrdExistEvent(void);
extern McEvent D_800AFBC8;
s32 MemCardExist(s32 chan) {
    McEvent *p = (McEvent *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    if (p->busy > 0) {
        printf(D_80075D74);
        return 0;
    }
    p->busy = 1;
    p->result = 0;
    p->step = 0;
    p->chan = chan;
    Lib_McrdPushEvent(Lib_McrdExistEvent, chan);
    return 1;
}
