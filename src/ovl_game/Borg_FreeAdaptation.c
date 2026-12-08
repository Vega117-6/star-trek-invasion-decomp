#include "common.h"
/** Borg_FreeAdaptation @ 0x8009D3AC (GAME.OVL) [confirmed]
 * If 80058dc4 is non-null, Mem_Free (0x80-byte block from Borg_InitAdaptation) and clears it; called by
 * Game_Main at shutdown.
 */

void Mem_Free(void *);
extern void *D_80058DC4[];

void Borg_FreeAdaptation(void) {
    if (D_80058DC4[0] != 0) {
        Mem_Free(D_80058DC4[0]);
    }
    D_80058DC4[0] = 0;
}
