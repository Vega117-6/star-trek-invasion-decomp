#include "common.h"
/** Fx_FreeParticles @ 0x80033410 (SLUS_009.24) [confirmed]
 * Verified: Mem_Free(0x80056B70) without null check. Called from Game_Main.
 */

void Mem_Free(void *p);

void *D_80056B70;

void Fx_FreeParticles(void) {
    Mem_Free(D_80056B70);
}
