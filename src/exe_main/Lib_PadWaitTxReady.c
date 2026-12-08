#include "common.h"
/** Lib_PadWaitTxReady @ 0x8004BDA8 (SLUS_009.24) [confirmed]
 * Read: spins on JOY_STAT bit 1 (TX ready); called by Lib_PadExchangeData and Lib_PadTransfer.
 */

/* DIAGNOSTIC ONLY: the dummy function lets the file go through GNU as (gas-functions.txt) */
extern void *D_800563EC;

void Lib_PadWaitTxReady(void) {
    while (!(*(volatile u16 *)((u8 *)D_800563EC + 4) & 2));
}

void Lib_PadTakeFlag(void) {
}
