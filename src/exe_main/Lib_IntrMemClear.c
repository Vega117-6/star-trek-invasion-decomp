/** Lib_IntrMemClear @ 0x80048BBC (SLUS_009.24) [confirmed]
 * Read: zeroes n words (n+1 write-zero iterations); helper of intr.c, called by Lib_StartIntr.
 */
#include "common.h"

void Lib_IntrMemClear(s32 *p, s32 n) {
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
