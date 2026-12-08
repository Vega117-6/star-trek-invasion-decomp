#include "common.h"
/** Lib_StSetCallback @ 0x800482B4 (SLUS_009.24) [confirmed]
 * Read: swaps the global 0x8006BF8C and returns the old value; called by StUnSetRing (which zeroes it).
 */

/* identical to func_800482A0 (matched), with its names changed by decomp.wtf */
extern s32 D_8006BF8C[];

s32 Lib_StSetCallback(s32 arg0) {
    s32 old;

    old = D_8006BF8C[0];
    D_8006BF8C[0] = arg0;
    return old;
}
