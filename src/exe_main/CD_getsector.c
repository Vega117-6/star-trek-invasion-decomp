/** CD_getsector @ 0x80045EB0 (SLUS_009.24) [confirmed]
 * DMA channel 3 (CD) synchronous: MADR/BCR/CHCR=0x11000000
 */
#include "common.h"

extern volatile u8 *D_8004FEAC;
extern volatile u8 *D_8004FEB8;
extern volatile s32 *D_8004FEBC;
extern volatile s32 *D_8004FEE0;
extern volatile s32 *D_8004FEE4;
extern volatile s32 *D_8004FEE8;
extern volatile s32 *D_8004FEEC;
extern volatile s32 *D_8004FEF0;

s32 CD_getsector(s32 madr, s32 size) {
    s32 delay = 0x20943;
    *D_8004FEAC = 0;
    *D_8004FEB8 = 0x80;
    *D_8004FEE0 = delay;
    *D_8004FEBC = 0x1323;
    *D_8004FEE4 |= 0x8000;
    *D_8004FEE8 = madr;
    size |= 0x10000;
    *D_8004FEEC = size;
    while (!(*D_8004FEAC & 0x40)) {
    }
    *D_8004FEF0 = 0x11000000;
    while (*D_8004FEF0 & 0x01000000) {
    }
    *D_8004FEBC = 0x1325;
    return 0;
}
