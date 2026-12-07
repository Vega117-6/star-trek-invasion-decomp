#include "common.h"

typedef struct {
    u8 count;
    u8 pad[3];
    u8 *data;
} PadActEntry;

typedef struct {
    u16 *idTable;           /* 0x00 */
    u8 *actTable;           /* 0x04 */
    PadActEntry *combTable; /* 0x08 */
    u8 pad0C[0x3C - 0x0C];
    u8 *rxBuf;              /* 0x3C */
    u8 pad40[6];
    u8 state;               /* 0x46 */
    u8 index;               /* 0x47 */
    u8 remain;              /* 0x48 */
    u8 error;               /* 0x49 */
    u8 pad4A[0xE3 - 0x4A];
    u8 idCount;             /* 0xE3 */
    u8 padE4[5];
    u8 actCount;            /* 0xE9 */
    u8 combCount;           /* 0xEA */
} PadTblPort;

extern u8 *D_8006BFC8[];

s32 func_8004C170(PadTblPort *p)
{
    u8 *src;
    u8 *act;
    u8 *d;
    PadActEntry *e;
    s32 n;
    s32 t;

    switch (p->state) {
    case 2:
        p->idTable[p->index] = (p->rxBuf[4] << 8) + p->rxBuf[5];
        if (++p->index < p->idCount) {
            return 0;
        }
        p->index = 0;
        break;
    case 3:
        act = p->actTable + p->index * 5;
        act[0] = p->rxBuf[4];
        act[1] = p->rxBuf[5] & 0x7F;
        act[2] = p->rxBuf[6];
        act[3] = p->rxBuf[7];
        t = p->rxBuf[5];
        act[4] = t >> 7;
        if (++p->index < p->actCount) {
            return 0;
        }
        p->index = 0;
        p->remain = 0;
        break;
    case 4:
        e = &p->combTable[p->index];
        if (p->remain == 0) {
            e->count = p->remain = p->rxBuf[4];
            n = 3;
            src = p->rxBuf + 5;
            if (p->index == 0) {
                D_8006BFC8[0] = e->data = (u8 *)p->combTable + p->combCount * 8;
            } else {
                D_8006BFC8[0] = e->data = e[-1].data + ((e[-1].count + 3) & 0x1FC);
            }
        } else {
            src = p->rxBuf + 2;
            n = 6;
        }
        n--;
        while (n != -1) {
            t = p->remain;
            n--;
            if (t == 0) {
                goto next;
            }
            d = D_8006BFC8[0]; *d = *src++; D_8006BFC8[0] = d + 1;
            do { p->remain--; } while (0);
        }
        if (p->remain == 0) {
            goto next;
        }
    ret0:
        return 0;
    next:
        if (++p->index >= p->combCount) {
            p->error = 6;
            p->state = 0xFE;
            return 0;
        }
        p->remain = 0;
        goto ret0;
    }
    return 1;
}
