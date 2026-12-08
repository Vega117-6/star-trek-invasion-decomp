#include "common.h"
/** Fx_FreeSuns @ 0x80024C3C (SLUS_009.24) [confirmed]
 * Mem_Free of each of the 0x800569A4 pointers in 0x8005BBC0 (0x374-byte blocks from Fx_CreateSun); called from
 * Game_Main at shutdown.
 */

void Mem_Free(void *p);
s32 D_800569A4;
extern void *D_8005BBC0[];
void Fx_FreeSuns(void) {
    s32 i;
    for (i = 0; i < D_800569A4; i++) {
        Mem_Free(D_8005BBC0[i]);
    }
}
