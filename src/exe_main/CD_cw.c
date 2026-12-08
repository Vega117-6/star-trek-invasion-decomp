#include "common.h"
/** CD_cw @ 0x800454C4 (SLUS_009.24) [confirmed]
 * string 'CD_cw', writes the command and parameters to the CD registers
 */

extern char D_80018C00[], D_80018C10[], D_80018C9C[], D_80018CA4[], D_80018CB4[];
extern void (*D_8004FBE8)(u8, u8 *);
extern void (*D_8004FBEC)(u8, u8 *);
extern s32 D_8004FBF0;
extern u8 D_8004FC00[4];
extern u8 D_8004FC04;
extern u8 D_8004FC05;
extern char *D_8004FC0C[];
extern char *D_8004FC8C[];
extern s32 D_8004FD2C[];
extern volatile u8 *D_8004FEAC;
extern volatile u8 *D_8004FEB0;
extern volatile u8 *D_8004FEB4;
typedef struct { u8 c, s; } Intr_t;
extern volatile Intr_t D_8004FEC4;
#define INTR ((volatile Intr_t *)((u32)&D_8004FEC4 >> 31 >> 1 | (u32)&D_8004FEC4))
extern u8 D_80069B28[8];
extern u8 D_80069B30[8];
extern s32 D_80069B40;
extern s32 D_80069B44;
extern char *D_80069B48;
int printf(const char *, ...);
int puts(const char *);
int VSync(int);
int CD_sync(int, u8 *);
int CD_flush(void);
int CheckCallback(void);
int Lib_CdGetIntr(void);

#define T0C D_8004FC0C
#define T8C D_8004FC8C
static inline void set_alarm(void)
{
    D_80069B40 = VSync(-1) + 960;
    D_80069B44 = 0;
}

static inline int get_alarm(char **names, char **tab, volatile Intr_t *ip)
{
    int *p = &D_80069B44;
    int n, c;
    if (D_80069B40 < VSync(-1) || (n = *p, c = n, n++, *p = n, c > 0x3C0000)) {
        puts(D_80018C00);
        {
            int a = ip->c;
            char *x5 = *(char *volatile *)&tab[ip->s];
            char **pg = &D_80069B48;
            printf(D_80018C10, *pg, names[D_8004FC05], tab[a], x5);
        }
        CD_flush();
        return -1;
    }
    return 0;
}

int CD_cw(u8 com, u8 *param, u8 *result, int async)
{
    int i;
    int st;
    int m;
    u8 *r;
    volatile Intr_t *ip;
    s32 *np;
    int k;
    char **names, **tab;
    volatile u8 *p1;

    if (D_8004FBF0 >= 2)
        printf(D_80018C9C, D_8004FC0C[com]);
    if (D_8004FD2C[64 + com] && param == 0) {
        if (D_8004FBF0 > 0)
            printf(D_80018CA4, D_8004FC0C[com]);
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2) {
        i = 0;
    loop1:
        D_8004FC00[i] = param[i];
        i++;
        if (i < 4)
            goto loop1;
    }
    if (com == 14)
        D_8004FC04 = param[0];
    INTR->c = 0;
    np = &D_8004FD2C[com];
    if (*np)
        INTR->s = 0;
    *D_8004FEAC = 0;
    do { np = &D_8004FD2C[64 + com]; } while (0);
    {
    i = 0;
    if (0 < *np) {
        s32 *q = np;
    loop2:
        *D_8004FEB4 = param[i];
        if (++i < *q)
            goto loop2;
    }
    }
    D_8004FC05 = com;
    *D_8004FEB0 = com;
    if (async)
        return 0;
    set_alarm();
    i = INTR->c;
    D_80069B48 = D_80018CB4;
    if (i == 0) {
      names = D_8004FC0C;
      tab = (char **)((u32)D_8004FC8C + ((u32)D_8004FC8C >> 31 >> 1));
      ip = INTR;
      p1 = &ip->s;
      do {
        if (get_alarm(names, tab, ip))
            return -1;
        if (CheckCallback()) {
            m = *D_8004FEAC;
            m &= 3;
            while ((param = (u8 *)Lib_CdGetIntr())) {
                if ((int)param & 4 && D_8004FBEC)
                    D_8004FBEC(*p1, D_80069B30);
                if ((int)param & 2 && D_8004FBE8)
                    D_8004FBE8(ip->c, D_80069B28);
            }
            *D_8004FEAC = m;
        }
      } while (ip->c == 0);
    }
    r = result;
    {
        u8 *s = D_80069B28;
        int n;
        if (r)
            for (n = 7; n != -1; n--)
                *r++ = *s++;
    }
    i = 0;
    k = 5;
    if (INTR->c == k) {
        i = 1;
        i = -1;
    }
    return i;
}
