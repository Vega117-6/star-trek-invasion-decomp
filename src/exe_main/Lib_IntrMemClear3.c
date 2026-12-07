/** Lib_IntrMemClear3 @ 0x80048FD8 (SLUS_009.24) [confirmed]
 * Read: zeroes n words; called by Lib_StartIntrDMA.
 */
#include "common.h"

/* identical to Lib_IntrMemClear (matched), with its names changed by decomp.wtf */
void Lib_IntrMemClear3(s32 *p, s32 n) {
    s32 i;

    i = n - 1;
    if (n != 0) {
        do {
            *p = 0;
            i--;
            p++;
        } while (i != -1);
    }
}
