#include "common.h"
/** CD_datasync @ 0x80045D48 (SLUS_009.24) [confirmed]
 * string 'CD_datasync', waits on DMA3 CHCR bit 24
 */

s32 VSync(s32 mode);
s32 CD_flush(void);
s32 printf(char *fmt, ...);
s32 puts(char *str);
extern char D_80018C00[];
extern char D_80018C10[];
extern char D_80018D0C[];
extern u8 D_8004FC05;
extern char *D_8004FC0C[];
extern char *D_8004FC8C[];
extern volatile u8 D_8004FEC4[];
extern u32 *D_8004FEF0;
extern s32 D_80069B40;
extern s32 D_80069B44;
extern char *D_80069B48;
s32 CD_datasync(s32 mode) {
    s32 max;
    char **names;
    volatile u8 *st;
    char **tab;
    s32 ret;
    s32 cnt;
    s32 old;
    char **new_var;
    D_80069B40 = VSync(-1) + 960;
    max = 0x3C0000;
    names = D_8004FC0C;
    st = D_8004FEC4;
    tab = D_8004FC8C;
    D_80069B44 = 0;
    D_80069B48 = D_80018D0C;
    do {
        if (D_80069B40 < VSync(-1) || (cnt = D_80069B44, old = cnt++, D_80069B44 = cnt, old > max)) {
            new_var = &D_80069B48;
            puts(D_80018C00);
            { s32 a = st[0]; s32 b = st[1]; char *f = *(char *volatile *)new_var; char **pb = (char **)(b * 4 + (s32)tab); char **pa; char *x5; do {} while (0); pa = (char **)(a * 4 + (s32)tab); x5 = *(char *volatile *)pb; printf(D_80018C10, f, names[D_8004FC05], *pa, x5); }
            CD_flush();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) return -1;
        if ((*D_8004FEF0 & 0x01000000) == 0) break;
        if (mode != 0) return 1;
    } while (1);
    return 0;
}
