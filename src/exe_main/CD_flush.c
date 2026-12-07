/** CD_flush @ 0x80045958 (SLUS_009.24) [confirmed]
 * clears pending CD interrupts (writes 7 to reg3/reg2 until bits 0-2 stay clear)
 */
#include "common.h"

extern u8 *D_8004FEAC;
extern u8 *D_8004FEB4;
extern u8 *D_8004FEB8;
extern s32 *D_8004FEBC;
typedef struct { u8 a; u8 b; volatile u8 c; } CdState;
extern CdState D_8004FEC4;

void CD_flush(void) {
    CdState *p;
    u8 *flag;
    *D_8004FEAC = 1;
    while (*D_8004FEB8 & 7) {
        *D_8004FEAC = 1;
        *D_8004FEB8 = 7;
        *D_8004FEB4 = 7;
    }
    p = (CdState *)((u32)&D_8004FEC4 >> 31 >> 1 | (u32)&D_8004FEC4);
    p->c = 0;
    p->b = p->c;
    flag = D_8004FEAC;
    p->a = 2;
    *flag = 0;
    *D_8004FEB8 = 0;
    *D_8004FEBC = 0x1325;
}
