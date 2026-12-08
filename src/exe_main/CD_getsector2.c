#include "common.h"
/** CD_getsector2 @ 0x80045FB0 (SLUS_009.24) [confirmed]
 * like CD_getsector but CHCR=0x11400100 without waiting
 */

extern volatile u8 *D_8004FEAC;
extern u8 *D_8004FEB8;
extern s32 *D_8004FEBC;
extern s32 *D_8004FEE0;
extern s32 *D_8004FEE4;
extern s32 *D_8004FEE8;
extern s32 *D_8004FEEC;
extern s32 * volatile D_8004FEF0;

s32 CD_getsector2(s32 arg0, s32 arg1) {
    volatile s32 sp0;
    s32 cmd;

    cmd = 0x21020843;
    *D_8004FEAC = 0;
    *D_8004FEB8 = 0x80;
    *D_8004FEE0 = cmd;
    *D_8004FEBC = 0x1325;
    *D_8004FEE4 |= 0x8000;
    *D_8004FEE8 = arg0;
    arg1 = arg1 | 0x10000;
    *D_8004FEEC = arg1;
    if (!(*D_8004FEAC & 0x40)) {
        do {
        } while (!(*D_8004FEAC & 0x40));
    }
    *D_8004FEF0 = 0x11400100;
    sp0 = *D_8004FEF0;
    return 0;
}
