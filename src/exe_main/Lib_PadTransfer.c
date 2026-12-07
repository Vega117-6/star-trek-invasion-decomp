/** Lib_PadTransfer @ 0x8004B50C (SLUS_009.24) [confirmed]
 * Read: writes JOY_MCD_DATA (0x1F801040) offset 0xA/8/0xE (ctrl 0x1003/0x3003, baud 0x88) and starts the
 * exchange with a timer; called by the vsync handler and Lib_PadOnTransferDone.
 */
#include "common.h"

typedef struct {
    volatile u8 data;   /* 0x0 */
    u8 pad1[3];
    volatile u16 stat;  /* 0x4 */
    u16 pad6;
    volatile u16 mode;  /* 0x8 */
    volatile u16 ctrl;  /* 0xA */
    u16 padC;
    volatile u16 baud;  /* 0xE */
} SioRegs;

typedef struct {
    u8 pad0[0xC];
    u8 *buf;            /* 0x0C */
    u8 pad10[0x36 - 0x10];
    u8 flag36;          /* 0x36 */
    u8 pad37[0x50 - 0x37];
    u8 flag50;          /* 0x50 */
    u8 pad51[0xE8 - 0x51];
    u8 curId;           /* 0xE8 */
} PadPortT;

extern void Lib_PadTimerStart(s32 t);
extern s32 Lib_PadTimerElapsed(void);
extern s32 Lib_PadWaitAck(void);
extern void Lib_PadWaitTxReady(void);
extern void (*D_800563A8)(void *p);
extern void (*D_800563AC)(PadPortT *p);
extern s32 D_800563C8;
extern s32 D_800563E0[2];
extern volatile s32 *D_800563E8;
extern SioRegs *D_800563EC;

s32 Lib_PadTransfer(PadPortT *p)
{
    s32 n;
    s32 r;
    s32 *np;
    s32 d;

    D_800563EC->ctrl = 0x40;
    D_800563EC->ctrl = 0;
    D_800563EC->mode = 0xD;
    D_800563EC->baud = 0x88;
    d = p->curId;
    Lib_PadTimerStart(d == 8 ? 0x50 : 0x91);
    D_800563EC->ctrl = D_800563C8 ? 0x3003 : 0x1003;
    np = &D_800563E0[D_800563C8];
    n = *np;
    if (n >= 0) {
        if (n > 0) {
            do {
                D_800563E0[D_800563C8]--;
            D_800563A8(p->buf + D_800563E0[D_800563C8] * 0xF0);
            } while (D_800563E0[D_800563C8] > 0);
        }
        np = &D_800563E0[D_800563C8];
        if (*np == 0) {
            D_800563E0[D_800563C8] = -1;
            D_800563A8(p);
            D_800563AC(p);
        }
    }
    if (D_800563EC->stat & 0x200) {
        D_800563EC->ctrl |= 0x10;
        if (D_800563EC->stat & 0x200) {
            while (Lib_PadTimerElapsed() == 0) {
            }
            D_800563EC->data = 1;
            Lib_PadTimerStart(100);
            if (Lib_PadWaitAck() == 0) {
                return 0;
            }
            Lib_PadWaitTxReady();
            D_800563EC->data;
            Lib_PadTimerStart(0x1AE);
            while (!(*D_800563E8 & 0x80)) {
                if (Lib_PadTimerElapsed()) {
                    return 0;
                }
            }
            D_800563EC->data = 0x42;
            Lib_PadTimerStart(0x3C);
            if (Lib_PadWaitAck() == 0) {
                return 0;
            }
            Lib_PadWaitTxReady();
            D_800563EC->data;
            Lib_PadTimerStart(0x1AE);
            while (!(*D_800563E8 & 0x80)) {
                if (Lib_PadTimerElapsed()) {
                    return 0;
                }
            }
            D_800563EC->data = 1;
            Lib_PadTimerStart(0x3C);
            if (Lib_PadWaitAck() == 0) {
                return 0;
            }
            Lib_PadWaitTxReady();
            D_800563EC->data;
            return 0;
        } else {
            *D_800563E8 = ~0x80;
        }
    }
    if (p->flag50 == 0 || (d = p->flag36) == 0) return 1;
    return 0;
}
