#include "common.h"
/** Lib_McrdClearEvents @ 0x800934B8 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: TestEvent on the 8 events and clears flags 0x800AFC90-0x800AFCAC
 */

extern s32 TestEvent(s32);
extern s32 D_800AFC70;
extern s32 D_800AFC74;
extern s32 D_800AFC78;
extern s32 D_800AFC7C;
extern s32 D_800AFC80;
extern s32 D_800AFC84;
extern s32 D_800AFC88;
extern s32 D_800AFC8C;
extern volatile s32 D_800AFC90;
extern volatile s32 D_800AFC94;
extern volatile s32 D_800AFC98;
extern volatile s32 D_800AFC9C;
extern volatile s32 D_800AFCA0;
extern volatile s32 D_800AFCA4;
extern volatile s32 D_800AFCA8;
extern volatile s32 D_800AFCAC;

void Lib_McrdClearEvents(void) {
    TestEvent(D_800AFC70);
    TestEvent(D_800AFC74);
    TestEvent(D_800AFC78);
    TestEvent(D_800AFC7C);
    TestEvent(D_800AFC80);
    TestEvent(D_800AFC84);
    TestEvent(D_800AFC88);
    TestEvent(D_800AFC8C);
    D_800AFC90 = D_800AFC94 = D_800AFC98 = D_800AFC9C = 0;
    D_800AFCA0 = D_800AFCA4 = D_800AFCA8 = D_800AFCAC = 0;
}
