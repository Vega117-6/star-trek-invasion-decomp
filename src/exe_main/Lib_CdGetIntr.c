#include "common.h"
/** Lib_CdGetIntr @ 0x80044A20 (SLUS_009.24) [confirmed]
 * Read: accesses the CDROM_REG0/REG3 registers (0x1F801800/03) and prints 'DiskError:', 'CDROM: unknown intr';
 * called by CD_cw, CD_ready, CD_sync (getintr of libcd).
 */

extern char D_80018C2C[], D_80018C38[], D_80018C54[], D_80018C68[];
extern s32 D_8004FBF0;
extern s32 D_8004FBF4;
extern s32 D_8004FBF8;
extern s32 D_8004FBFC;
extern u8 D_8004FC05;
extern char *D_8004FC0C[];
extern s32 D_8004FCAC[];
extern s32 D_8004FDAC[];
extern volatile u8 *D_8004FEAC;
extern volatile u8 *D_8004FEB0;
extern volatile u8 *D_8004FEB4;
extern volatile u8 *D_8004FEB8;
typedef struct { u8 c, s, e; } Intr_t;
extern volatile Intr_t D_8004FEC4;
#define INTR ((volatile Intr_t *)((u32)&D_8004FEC4 >> 31 >> 1 | (u32)&D_8004FEC4))
extern u8 D_80069B28[8];
extern u8 D_80069B30[8];
extern u8 D_80069B38[8];
int printf(const char *, ...);
int puts(const char *);

static inline void cd_memcpy(u8 *dst, u8 *src, int n)
{
    if (dst)
        for (n--; n != -1; n--)
            *dst++ = *src++;
}

static inline void cd_copy4(u8 *dst, u8 *src) { volatile Intr_t *q = INTR; q->e = 4; q->s = q->e; cd_memcpy(dst, src, 8); }
static inline void cd_copy5(u8 *dst, u8 *src) { volatile Intr_t *q = INTR; q->s = 5; q->c = q->s; cd_memcpy(dst, src, 8); }
int Lib_CdGetIntr(void)
{
    volatile u8 intr; int k3, k5;
    volatile u8 result[8];
    int i, j;
    int err = 0;

    *D_8004FEAC = 1;
    if ((intr = *D_8004FEB8 & 7) == 0)
        return 0;
    while (intr != (*D_8004FEB8 & 7))
        intr = *D_8004FEB8 & 7;
    for (i = 0; i < 8; i++) {
        volatile u8 *q = &result[((u32)i >> 31 >> 1) | i];
        if (!(*D_8004FEAC & 0x20))
            break;
        *q = *D_8004FEB0;
    }
    if (i < 8) { j = i; do { result[((u32)j >> 31 >> 1) | j] = 0; j++; } while (j < 8); }
    *D_8004FEAC = 1;
    *D_8004FEB8 = 7;
    *D_8004FEB4 = 7;
    k3 = 3; if (intr != k3 || D_8004FDAC[D_8004FC05]) {
        if (!(D_8004FBF4 & 0x10) && (result[0] & 0x10))
            D_8004FBFC++;
        D_8004FBF4 = result[0];
        D_8004FBF8 = result[1];
        err = D_8004FBF4 & 0x1D;
    }
    k5 = 5; if (intr == k5 && D_8004FBF0 > 0) {
        printf(D_80018C2C);
        if (D_8004FBF0 > 0)
            printf(D_80018C38, D_8004FC0C[D_8004FC05], D_8004FBF4, D_8004FBF8);
    }
    switch (intr) {
    case 3:
        if (err) {
            INTR->c = 5;
            cd_memcpy(D_80069B28, result, 8);
            return 2;
        }
        if (D_8004FCAC[D_8004FC05]) {
            INTR->c = 3;
            cd_memcpy(D_80069B28, result, 8);
            return 1;
        }
        INTR->c = 2;
        cd_memcpy(D_80069B28, result, 8);
        return 2;
    case 2:
        D_8004FEC4.c = err ? 5 : 2;
        cd_memcpy(D_80069B28, result, 8);
        return 2;
    case 1:
        if (err) {
            if (i == 1)
                err = j = 0;
        }
        j = 1;
        if (err)
            j = i = 5;
        INTR->s = j;
        cd_memcpy(D_80069B30, result, 8);
        *D_8004FEAC = 0;
        *D_8004FEB8 = 0;
        return 4;
    case 4:
        cd_copy4(D_80069B38, result);
        cd_memcpy(D_80069B30, result, 8);
        return 4;
    case 5:
        cd_copy5(D_80069B28, result);
        cd_memcpy(D_80069B30, result, 8);
        return 6;
    default:
        puts(D_80018C54);
        printf(D_80018C68, intr);
        return 0;
    }
}
