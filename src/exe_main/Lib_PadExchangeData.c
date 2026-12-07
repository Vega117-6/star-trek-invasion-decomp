/** Lib_PadExchangeData @ 0x8004C99C (SLUS_009.24) [confirmed]
 * Read partly: exchange of the packet body with Lib_PadSendByte/RecvByte/WaitAck, multitap handling with step
 * 0xF0 and callback 0x80056388.
 */
#include "common.h"

typedef struct PadPort {
    u8 pad0[0xC];
    u8 *buf;        /* 0x0C */
    u8 pad10[0x26];
    u8 unk36;       /* 0x36 */
    u8 pad37[5];
    u8 *unk3C;      /* 0x3C */
    u8 pad40[4];
    u8 unk44;       /* 0x44 */
    u8 pad45[0xF0 - 0x45];
} PadPort;
extern int Lib_PadRecvByte(PadPort *, int);
extern int Lib_PadSendByte(PadPort *, int);
extern void Lib_PadTimerStart(int);
extern int Lib_PadWaitAck(void);
extern void Lib_PadWaitTxReady(void);
extern void (*D_80056388)(int);
extern int (*D_80056390)(PadPort *, int);
extern void (*D_80056394)(void *);
extern void (*D_800563A8)(void *);
extern void (*D_800563AC)(void *);
extern PadPort *D_800563BC;
extern int D_800563C8;
extern int D_800563D4;
extern int D_800563E0[];
extern int D_80056400;
extern u8 *D_80056404;

int Lib_PadExchangeData(PadPort *p)
{
    int i, ret, mode, sel, id, base, three, v, k;
    int *st;
    u8 *cur;

    D_80056394(p);
    mode = 0;
    if (D_800563D4) {
        id = *p->unk3C;
        if ((id >> 4) == 8) mode = p->unk36 == 0;
    }
    if (mode) {
        for (i = -1; i < 4; i++) {
            if (--D_80056400 <= 0) break;
            if (i >= 0) D_80056394(p->buf + i * 0xF0);
            if ((ret = Lib_PadRecvByte(p, D_80056390(p, 1) & 0xFF)) < 0) return ret;
            Lib_PadTimerStart(0x3C);
            if (!Lib_PadWaitAck()) return -3;
        }
    }
    sel = D_800563C8 == 0;
    if (D_80056400 >= 2) {
        { int *tb = D_800563E0; st = tb + sel; }
        base = sel * 0xF0;
        three = 3;
loop2:
        if (*st < 0) goto out;
        if (*st > 0) {
            cur = ((PadPort *)(base + (int)D_800563BC))->buf + *st * 0xF0 - 0xF0;
            D_800563A8(cur);
        }
        v = *st;
        if (v == three) goto c3;
        if (v >= 4) goto c4;
        if (v >= 2) goto dflt;
        if (v < 0) goto dflt;
        goto c01;
c4:
        if (v != 4) goto dflt;
        *st = three;
        goto dflt;
c3:
        D_800563A8(cur - 0xF0);
        k = 1;
        goto store;
c01:
        cur = (u8 *)D_800563BC + base;
        D_800563A8(cur);
        D_800563AC(cur);
        k = -1;
store:
        *st = k;
dflt:
        if ((ret = Lib_PadSendByte(p, D_80056390(p, mode) & 0xFF)) < 0) return ret;
        Lib_PadTimerStart(0x3C);
        if (!Lib_PadWaitAck()) return -3;
        if (--D_80056400 >= 2) goto loop2;
    }
out:
    while (--D_80056400 > 0) {
        if ((ret = Lib_PadSendByte(p, D_80056390(p, mode) & 0xFF)) < 0) return ret;
        Lib_PadTimerStart(0x3C);
        if (!Lib_PadWaitAck()) return -3;
    }
    Lib_PadWaitTxReady();
    p->unk3C[p->unk44++] = *D_80056404;
    D_80056388(0);
    return 0;
}
