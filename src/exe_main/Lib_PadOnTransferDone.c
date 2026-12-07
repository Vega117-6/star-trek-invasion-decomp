/** Lib_PadOnTransferDone @ 0x8004CEE8 (SLUS_009.24) [confirmed]
 * Read: per port closes the exchange (Lib_PadEndFrame+ClearCmd on error), increments 0x800563C8 and re-runs
 * Lib_PadTransfer; installed as callback by PadInitDirect.
 */
#include "common.h"

typedef struct { u8 pad[0xF0]; } PadPort;
extern s32 D_800563C8;
extern s32 D_800563CC;
extern s32 D_800563DC;
extern s32 D_800563E0[];
extern u8 *D_80056420;
extern PadPort D_8006C068[];
void Lib_PadEndFrame(PadPort *p, s32 status);
void Lib_PadClearCmd(PadPort *p);
s32 Lib_PadTransfer(PadPort *p);

/* Matches only with the reorg that fills `j` delay slots from the destination in the simple pass (GCC 2.8/egcs):
   with the 2.7.2 reorg the same C scores 370. */
void Lib_PadOnTransferDone(s32 status) {
    PadPort *p;
    s32 done;
    s32 n;
    u8 *io;
    s32 skip;
    s32 ports;

    ports = (s32)D_8006C068;
    skip = -9;
    do {
        p = (PadPort *)(D_800563C8 * sizeof(PadPort) + ports);
        if (status != skip) {
            if (status == 0) {
                D_800563E0[D_800563C8] = 0;
            } else {
                Lib_PadEndFrame(p, status);
                Lib_PadClearCmd(p);
            }
        }
        io = D_80056420;
        n = D_800563C8 + 1;
        D_800563CC = 0;
        *(s16 *)(io + 0xA) = 0;
        D_800563C8 = n;
        if (D_800563DC >= n) {
            done = Lib_PadTransfer((PadPort *)(D_800563C8 * sizeof(PadPort) + ports));
        } else {
            done = 1;
        }
        status = 0xFFFF;
    } while (done == 0);
}
