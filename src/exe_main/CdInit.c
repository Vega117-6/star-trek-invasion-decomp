/** CdInit @ 0x80044130 (SLUS_009.24) [confirmed]
 * string 'CdInit: Init failed', 4 CdReset attempts, sets the default callbacks
 */
#include "common.h"

extern s32 CdReset();
extern int printf(const char *, ...);
extern char D_80018A94[];
extern void *D_8004FB50;
extern s32 D_8004FB54;
extern void *D_8004FBE8;
extern void *D_8004FBEC;
extern void Lib_CdDefReadCallback();
extern void Lib_CdDefReadyCallback();
extern void Lib_CdDefSyncCallback();
s32 CdInit(void) {
    s32 i = 4;
    do {
        if (CdReset() == 1) goto ok;
    } while (--i != -1);
    printf(D_80018A94);
    return 0;
ok:
    D_8004FBE8 = Lib_CdDefSyncCallback;
    D_8004FBEC = Lib_CdDefReadyCallback;
    D_8004FB50 = Lib_CdDefReadCallback;
    D_8004FB54 = 0;
    return 1;
}
