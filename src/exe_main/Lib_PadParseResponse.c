#include "common.h"
/** Lib_PadParseResponse @ 0x8004D4C4 (SLUS_009.24) [confirmed]
 * Read: saves the type (>>4) in +0xE8, copies the response into buffer +0x30, advances the state with
 * Lib_PadQueryResult; pointer in 0x800563A8.
 */

typedef struct PadPortR {
    u8 pad0[0x14];
    s32 val14;              /* 0x14 */
    s32 (*query)(struct PadPortR *); /* 0x18 */
    u8 pad1C[0x30 - 0x1C];
    u8 *outBuf;             /* 0x30 */
    u8 pad34[2];
    u8 flag36;              /* 0x36 */
    u8 flag37;              /* 0x37 */
    u8 pad38[4];
    u8 *rxBuf;              /* 0x3C */
    u8 pad40[4];
    u8 rxLen;               /* 0x44 */
    u8 pad45;
    u8 state;               /* 0x46 */
    u8 index;               /* 0x47 */
    u8 pad48;
    u8 error;               /* 0x49 */
    u8 flag4A;              /* 0x4A */
    u8 pad4B[0x50 - 0x4B];
    u8 flag50;              /* 0x50 */
    u8 pad51[0xE8 - 0x51];
    u8 curId;               /* 0xE8 */
} PadPortR;

extern s32 Lib_PadIsBusy(PadPortR *p);
extern s32 Lib_PadQueryResult(PadPortR *p);
extern void (*D_8005638C)(PadPortR *p);

void Lib_PadParseResponse(PadPortR *p)
{
    u8 old;
    s32 i;
    u32 id;
    s32 st;

    old = p->curId;
    id = p->rxBuf[0] >> 4;
    p->curId = id;
    if (id == 0xF) {
        p->curId = old;
    } else {
        p->outBuf[0] = 0;
        p->outBuf[1] = p->rxBuf[0];
        for (i = 2; i < p->rxLen; i++) {
            p->outBuf[i] = p->rxBuf[i];
        }
    }
    if ((p->rxBuf[1] == 0 && (p->state != 1 || p->val14 != 0) && p->flag50 == 0)
        || (Lib_PadIsBusy(p) == 0 && p->flag37 == 0 && p->flag4A == 0 && p->curId != old)) {
        D_8005638C(p);
    }
    st = p->state;
    p->flag4A = 0;
    if (st != 0xFF) {
        if ((u8)(st - 2) < 0xFC && p->rxBuf[0] != 0xF3) {
            D_8005638C(p);
        }
        if (*(volatile u8 *)&p->state == 0 || p->flag36 != 0) {
            i = 1;
            switch (p->state) {
            case 0:
                p->error = i;
                p->state++;
                break;
            case 1:
                p->index = 0;
                p->state++;
                break;
            case 0xFE:
                p->state = 0xFF;
                break;
            default:
                if (p->query != NULL) {
                    p->state += p->query(p);
                } else {
                    p->state += Lib_PadQueryResult(p);
                }
                break;
            }
        }
    }
}
