/** Lib_PadWaitAck @ 0x8004BD18 (SLUS_009.24) [confirmed]
 * Read: clears I_STAT bit 7 (0xFFFFFF7F) and waits for bit 0x80 of JOY_STAT with timeout (Lib_PadTimerElapsed);
 * returns 1 or 0.
 */
#include "common.h"

typedef struct SioRegs { u16 data; u16 pad2; volatile u16 stat; u16 pad6; u16 mode; volatile u16 ctrl; } SioRegs;
s32 Lib_PadTimerElapsed(void);
extern volatile s32 *D_800563E8;
extern SioRegs *D_800563EC;

s32 Lib_PadWaitAck(void) {
    volatile s32 *ack = D_800563E8;
    SioRegs *sio = D_800563EC;

    *ack = ~0x80;
    if (sio->stat & 0x80) {
        do {
            if (Lib_PadTimerElapsed()) {
                return 0;
            }
        } while (D_800563EC->stat & 0x80);
    }
    D_800563EC->ctrl |= 0x10;
    return 1;
}
