/** Lib_PadRecvByte @ 0x8004BAE0 (SLUS_009.24) [confirmed]
 * Read: waits for JOY_STAT bit 1, reads a byte from JOY_MCD_DATA, checks I_STAT bit 7 (ACK) with timer; called
 * by Lib_PadExchangeData/Header.
 */
#include "common.h"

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
    u8 pad46[0xE8 - 0x46];
    u8 type;      /* 0xE8 */
} PadPort;

extern s32 D_800563CC;
extern volatile s32 *D_800563E8;
extern SioRegs *D_800563EC;
extern u32 D_8006C248;
extern u32 D_8006C24C;
void Lib_PadTimerStart(s32 ticks);
s32 Lib_PadTimerElapsed(void);

s32 Lib_PadRecvByte(PadPort *port, s32 byte) {
    s32 baud;
    s32 c;
    s32 id;
    u32 now;

    id = *port->recv;
    if ((id >> 4) == 8 && port->count >= 9) {
        baud = 0x22;
    } else {
        baud = 0x88;
    }
    while (!(D_800563EC->stat & 2)) {
    }
    Lib_PadTimerStart(400);
    c = D_800563EC->data & 0xFF;
    if (port->count != 0 || (c >> 4) != 8) {
        D_800563EC->baud = baud;
    } else {
        D_800563EC->baud = 0x22;
    }
    while (!(*D_800563E8 & 0x80)) {
        now = *(volatile u16 *)0x1F801120;
        if (now < D_8006C248) {
            if (*(volatile u16 *)0x1F801128 != 0) {
                now += *(volatile u16 *)0x1F801128;
            } else {
                now += 0x10000;
            }
        }
        if (*(volatile u16 *)0x1F801124 & 0x200) {
            if (now - D_8006C248 >= D_8006C24C) return -2;
        } else {
            if ((now - D_8006C248) >> 3 >= D_8006C24C) return -2;
        }
    }
    if (port->type != 8 && D_800563CC == 2) {
        Lib_PadTimerStart(60);
        while (Lib_PadTimerElapsed() == 0) {
        }
    }
    D_800563EC->data = byte;
    { s32 tail_id = port->count;
    port->sent++;
    if (tail_id != 0xFF) {
        port->recv[port->count] = c;
    }
    }
    port->count++;
    return c;
}
