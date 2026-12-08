#include "common.h"
/** CD_sync @ 0x80044F7C (SLUS_009.24) [confirmed]
 * string 'CD_sync' in the timeout message
 */

s32 VSync(s32 mode);
s32 CD_flush(void);
s32 CheckCallback(void);
s32 Lib_CdGetIntr(void);
s32 printf(char *fmt, ...);
s32 puts(char *str);

extern char D_80018C00[];
extern char D_80018C10[];
extern char D_80018C88[];
extern void (*D_8004FBE8)(u8, u8 *);
extern void (*D_8004FBEC)(u8, u8 *);
extern u8 D_8004FC05;
extern char *D_8004FC0C[];
extern char *D_8004FC8C[];
extern u8 *D_8004FEAC;
extern volatile u8 D_8004FEC4[];
extern u8 D_80069B28[8];
extern u8 D_80069B30[8];
extern s32 D_80069B40;
extern s32 D_80069B44;
extern char *D_80069B48;

s32 CD_sync(s32 mode, u8 *result) {
    char **names;
    char **tab;
    volatile u8 *st;
    volatile u8 *st1;
    s32 two;
    s32 ret;
    s32 cnt;
    s32 old;
    s32 intr;
    char **new_var;
    s32 saved;
    s32 status;
    s32 i;
    u8 *src;
    u8 *dst;

    D_80069B40 = VSync(-1) + 960;
    names = D_8004FC0C;
    tab = D_8004FC8C;
    st = D_8004FEC4;
    st1 = st + 1;
    two = 2;
    D_80069B44 = 0;
    D_80069B48 = D_80018C88;
    do {
        if (D_80069B40 < VSync(-1) || (cnt = D_80069B44, old = cnt++, D_80069B44 = cnt, old > 0x3C0000)) {
            new_var = &D_80069B48;
            puts(D_80018C00);
            { s32 a = st[0]; char *x5 = *(char *volatile *)&tab[st[1]]; printf(D_80018C10, *new_var, names[D_8004FC05], tab[a], x5); }
            CD_flush();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) {
            return -1;
        }
        if (CheckCallback()) {
            saved = *D_8004FEAC & 3;
            while ((intr = Lib_CdGetIntr()) != 0) {
                if (intr & 4) {
                    if (D_8004FBEC) D_8004FBEC(*st1, D_80069B30);
                }
                if (intr & 2) {
                    if (D_8004FBE8) D_8004FBE8(st[0], D_80069B28);
                }
            }
            *D_8004FEAC = saved;
        }
        status = st[0] & 0xFF;
        if (status == two) goto hit;
        if (status == 5) {
        hit:
            st[0] = two;
            dst = result;
            src = D_80069B28;
            if (dst) {
                for (i = 7; i != -1; i--) *dst++ = *src++;
            }
            return status;
        }
    } while (!mode);
    return 0;
}
