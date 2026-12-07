/** Xa_FreeBanks @ 0x80041908 (SLUS_009.24) [confirmed]
 * Read: for the 4 .XAD tables in 0x800699D0 does Mem_Free and zeroes; no direct caller.
 */
#include "common.h"

void Mem_Free(void *p);
extern void *D_800699D0[4];
void Xa_FreeBanks(void) {
    s32 i;
    for (i = 0; i != 4; i++) {
        Mem_Free(D_800699D0[i]);
        D_800699D0[i] = NULL;
    }
}
