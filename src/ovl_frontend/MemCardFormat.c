#include "common.h"
/** MemCardFormat @ 0x80092DB4 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: format('bu00:') and result conversion
 */

typedef struct { s32 busy; s32 a; s32 b; s32 chan; } McrdState3;
extern void Lib_McrdClearEvents(void);
extern s32 Lib_McrdConvertResult(s32);
extern void Lib_McrdMakePath(s32, char *);
extern s32 Lib_McrdWaitHwEvent(void);
extern s32 format(char *);
extern s32 printf(const char *, ...);
extern char D_80075EC4[];
extern s32 D_800AFBC4;
extern McrdState3 D_800AFBC8;

s32 MemCardFormat(s32 chan) {
    char path[64];
    McrdState3 *p = (McrdState3 *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    if (p->busy != 0) {
        printf(D_80075EC4);
        return -1;
    }
    *(volatile s32 *)&D_800AFBC4 = D_800AFBC4 | (1 << p->chan);
    Lib_McrdMakePath(chan, path);
    Lib_McrdClearEvents();
    format(path);
    return Lib_McrdConvertResult(Lib_McrdWaitHwEvent());
}
