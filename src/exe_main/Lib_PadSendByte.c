#include "common.h"
/** Lib_PadSendByte @ 0x8004B908 (SLUS_009.24) [confirmed]
 * Read: writes one byte to JOY_MCD_DATA (offset 0), waits for JOY_STAT bit 0 and the timer; only caller
 * Lib_PadExchangeData.
 */

typedef struct {
    volatile u8 data;     /* 0x0 */
    u8 pad1[3];
    volatile u16 stat;    /* 0x4 */
    volatile u16 mode;    /* 0x6 */
    volatile u16 ctrl;    /* 0x8 */
    u16 padA;
    volatile u16 misc;    /* 0xC */
    volatile u16 baud;    /* 0xE */
} SioRegs;

typedef struct {
    u8 pad0[0x3C];
    u8 *recv;     /* 0x3C */
    u8 *send;     /* 0x40 */
    u8 count;     /* 0x44 */
    u8 sent;      /* 0x45 */
} PadPort;

extern volatile s32 *D_800563E8;
extern SioRegs *D_800563EC;
extern s32 D_8006C248;
extern s32 D_8006C24C;
s32 Lib_PadTimerElapsed(void);

s32 Lib_PadSendByte(PadPort *port, s32 byte) {
    s32 baud;
    s32 c;
    s32 id;

    if (byte < 0) {
        c = D_800563EC->data;
        port->count = 0xFF;
        port->sent = 1;
        *port->send = ~byte;
        while (!(D_800563EC->stat & 1)) {
        }
        while (Lib_PadTimerElapsed() == 0) {
        }
        D_800563EC->data = ~byte;
        goto end;
    }
    baud = 0x88;
    id = *port->recv;
    if ((id >> 4) == 8 && port->count >= 9) {
        baud = 0x22;
    }
    D_8006C24C = 0x1AE;
    D_8006C248 = *(volatile u16 *)0x1F801120;
    while (!(D_800563EC->stat & 2)) {
    }
    c = D_800563EC->data;
    D_800563EC->baud = baud;
    while (!(*D_800563E8 & 0x80)) {
        if (Lib_PadTimerElapsed()) return -0x14;
    }
    D_800563EC->data = byte;
    port->sent++;
    port->recv[port->count] = c;
    port->count++;
end:
    return c;
}
