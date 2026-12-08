#include "common.h"
/** CD_init @ 0x80045B68 (SLUS_009.24) [confirmed]
 * strings 'CD_init:' and 'addr=%08x'
 */

s32 CD_cw(s32, s32, s32, s32);
s32 CD_sync(s32, s32);
s32 InterruptCallback(s32, void *);
s32 ResetCallback(void);
s32 printf(void *, void *);
s32 puts(void *);
extern u8 D_80018CF4[];
extern u8 D_80018D00[];
extern s32 D_8004FBE8;
extern s32 D_8004FBEC;
extern s32 D_8004FBF4;
extern s32 D_8004FBF8;
extern s8 D_8004FC04;
extern s8 D_8004FC05;
extern u8 *D_8004FEAC;
extern u8 *D_8004FEB4;
extern u8 *D_8004FEB8;
extern s32 *D_8004FEBC;
typedef struct { u8 a; u8 b; volatile u8 c; } CdState;
extern CdState D_8004FEC4;
extern u8 D_8004FEC8[];
extern u8 func_800460A8[];

s32 CD_init(void) {
    s32 r, z, two; static void *label = &&error;
    CdState *p;
    u8 *flag;
    puts(D_80018CF4);
    printf(D_80018D00, D_8004FEC8);
    D_8004FC05 = 0;
    D_8004FC04 = 0;
    D_8004FBEC = 0;
    D_8004FBE8 = 0;
    D_8004FBF8 = 0;
    D_8004FBF4 = 0;
    ResetCallback();
    InterruptCallback(2, func_800460A8);
    *D_8004FEAC = 1;
    while (*D_8004FEB8 & 7) {
        *D_8004FEAC = 1;
        two = 7;
        *D_8004FEB8 = two;
        *D_8004FEB4 = two;
    }
    p = (CdState *)((u32)&D_8004FEC4 >> 31 >> 1 | (u32)&D_8004FEC4);
    p->c = 0;
    p->b = p->c;
    flag = D_8004FEAC;
    p->a = 2;
    *flag = 0;
    *D_8004FEB8 = 0;
    *D_8004FEBC = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (D_8004FBF4 & 0x10) {
        CD_cw(1, 0, 0, 0);
    }
    if (CD_cw(0xA, 0, 0, 0)) return -1;
    r = CD_cw(0xC, 0, 0, 0); z = (u32)r >> 31 >> 1; if (r == 0) {
        z = CD_sync(z, 0);
        two = 2 + ((u32)z >> 30 >> 2); if (z == two) return 0;
        return -1 + ((u32)z >> 31 >> 1);
    }
error:
    return -1;
}
