#include "common.h"
/** Lib_IntrMemClear2 @ 0x80048D30 (SLUS_009.24) [confirmed]
 * Read: zeroes n words; called by Lib_StartIntrVSync (identical copy of Lib_IntrMemClear).
 */

/* identical to Lib_IntrMemClear (matched), with its names changed by decomp.wtf */
void Lib_IntrMemClear2(s32 *p, s32 n) {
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
