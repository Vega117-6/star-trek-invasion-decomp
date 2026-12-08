#include "common.h"
/** Lib_McrdWaitHwEvent @ 0x80093698 (FRONTEND.OVL) [confirmed]
 * Read: spins until one of the 4 HW event flags (0x800AFCA0..AC) is set, TestEvent on the 4 events and clears
 * the flags; returns the mask >>1.
 */

extern s32 TestEvent(s32);
extern s32 D_800AFC70;
extern s32 D_800AFC74;
extern s32 D_800AFC78;
extern s32 D_800AFC7C;
extern volatile s32 D_800AFCA0;
extern volatile s32 D_800AFCA4;
extern volatile s32 D_800AFCA8;
extern volatile s32 D_800AFCAC;

s32 Lib_McrdWaitHwEvent(void) {
    s32 ret;

    do {
        ret = D_800AFCA0 + (D_800AFCA4 * 2) + (D_800AFCA8 * 4) + (D_800AFCAC * 8);
    } while (ret == 0);
    TestEvent(D_800AFC70);
    TestEvent(D_800AFC74);
    TestEvent(D_800AFC78);
    TestEvent(D_800AFC7C);
    D_800AFCA0 = D_800AFCA4 = D_800AFCA8 = D_800AFCAC = 0;
    return ret >> 1;
}
