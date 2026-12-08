#include "common.h"
/** CD_ready @ 0x800451FC (SLUS_009.24) [confirmed]
 * string 'CD_ready' in the timeout message
 */

s32 CD_flush();
s32 CheckCallback();
s32 Lib_CdGetIntr();
s32 VSync(s32);
s32 printf(const char *, ...);
s32 puts(const char *);
extern char D_80018C00[];
extern char D_80018C10[];
extern char D_80018C90[];
extern void (*D_8004FBE8)(u8, u8 *);
extern void (*D_8004FBEC)(u8, u8 *);
extern volatile u8 D_8004FC05;
extern s32 D_8004FC0C[];
extern s32 D_8004FC8C[];
extern u8 *D_8004FEAC;
extern volatile u8 D_8004FEC4[];
extern u8 D_80069B28[8];
extern u8 D_80069B30[8];
extern u8 D_80069B38[8];
extern s32 D_80069B40;
extern s32 D_80069B44;
extern char *D_80069B48;
s32 CD_ready(s32 wait, u8 *result) {
    s32 ret;
    s32 n, c;
    s32 intr;
    s32 status;
    s32 i;
    u8 saved;
    u8 *src;
    u8 *dst;
    s32 *names;
    s32 *tab;
    char **new_var;
    volatile u8 *st;
    volatile u8 *p1;
    volatile u8 *p2;

    D_80069B40 = VSync(-1) + 0x3C0;
    names = D_8004FC0C;
    tab = D_8004FC8C;
    st = D_8004FEC4;
    p1 = st + 1;
    p2 = st + 2;
    D_80069B44 = 0;
    D_80069B48 = D_80018C90;
    for (;;) {
        if (D_80069B40 < VSync(-1) || (n = D_80069B44, c = n, n++, D_80069B44 = n, c > 0x3C0000)) {
            puts(D_80018C00);
            new_var = &D_80069B48;
            { s32 a = st[0]; s32 x5 = *(volatile s32 *)&tab[st[1]]; printf(D_80018C10, *new_var, names[D_8004FC05], tab[a], x5); }
            CD_flush();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) return -1;
        if (CheckCallback()) {
            saved = *D_8004FEAC & 3;
            while ((intr = Lib_CdGetIntr()) != 0) {
                if (intr & 4) {
                    if (D_8004FBEC) D_8004FBEC(*p1, D_80069B30);
                }
                if (intr & 2) {
                    if (D_8004FBE8) D_8004FBE8(st[0], D_80069B28);
                }
            }
            *D_8004FEAC = saved;
        }
        status = (u8)*p2;
        if (status != 0) {
            st[2] = 0;
            src = D_80069B38;
            if (result) {
                dst = result;
                for (i = 7; i != -1; i--) *dst++ = *src++;
            }
            return status;
        }
        status = (u8)p2[-1];
        if (status != 0) {
            st[1] = 0;
            dst = result;
            src = D_80069B30;
            if (dst) {
                for (i = 7; i != -1; i--) *dst++ = *src++;
            }
            return status;
        }
        if (wait) return 0;
    }
}
