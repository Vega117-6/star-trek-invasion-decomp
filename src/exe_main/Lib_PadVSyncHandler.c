#include "common.h"
/** Lib_PadVSyncHandler @ 0x8004B27C (SLUS_009.24) [confirmed]
 * Read: increments the timeouts of the two ports (cap 0x96); if libpad is active (0x800563C0) calls
 * Lib_PadTransfer and Lib_PadNextStep for each port and writes JOY_CTRL; pad IRQ handler.
 */

typedef struct { u8 b[0xF0]; } PadPort;
s32 Lib_PadNextStep(PadPort *);
s32 Lib_PadTransfer(PadPort *);
extern void (*D_80056388)(s32);
extern PadPort *D_800563BC;
extern s32 D_800563C0;
extern s32 D_800563C8;
extern s32 D_800563CC;
extern s32 D_800563D0;
extern s32 D_800563D8;
extern s32 D_800563DC;
extern u8 *D_800563EC;
extern s32 D_800563F0;
extern s32 D_8006BFB8[];
extern s32 D_8006BFBC[];

s32 Lib_PadVSyncHandler(void) {
    D_800563F0 = 1;
    if (D_800563D8 != 0 && D_8006BFB8[0] < 0x96) {
        D_8006BFB8[0]++;
    }
    if (D_800563DC == 0 && D_8006BFBC[0] < 0x96) {
        D_8006BFBC[0]++;
    }
    if (D_800563C0 != 0 && D_800563D8 <= D_800563DC) {
        D_800563CC = 0;
        D_800563C8 = D_800563D8;
        if (Lib_PadTransfer(&D_800563BC[D_800563D8]) == 0) {
            D_80056388(0xFFFF);
        }
        D_800563D0 = 0;
        while (D_800563DC >= D_800563C8) {
            Lib_PadNextStep(&D_800563BC[D_800563C8]);
        }
        *(s16 *)(D_800563EC + 0xE) = 0x88;
    }
    return 0;
}
