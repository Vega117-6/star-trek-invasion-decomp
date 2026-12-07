/** Lib_McrdWaitSwEvent @ 0x800935C0 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: waits for one of the 4 software events, clears them and returns the index
 */
#include "common.h"

extern s32 TestEvent(s32);
extern s32 D_800AFC80;
extern s32 D_800AFC84;
extern s32 D_800AFC88;
extern s32 D_800AFC8C;
extern volatile s32 D_800AFC90;
extern volatile s32 D_800AFC94;
extern volatile s32 D_800AFC98;
extern volatile s32 D_800AFC9C;

s32 Lib_McrdWaitSwEvent(void) {
    s32 ret;

    do {
        ret = D_800AFC90 + (D_800AFC94 * 2) + (D_800AFC98 * 4) + (D_800AFC9C * 8);
    } while (ret == 0);
    TestEvent(D_800AFC80);
    TestEvent(D_800AFC84);
    TestEvent(D_800AFC88);
    TestEvent(D_800AFC8C);
    D_800AFC90 = D_800AFC94 = D_800AFC98 = D_800AFC9C = 0;
    return ret >> 1;
}
