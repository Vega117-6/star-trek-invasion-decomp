/** GetDispEnv @ 0x800120EC (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern u8 D_80014008[];
void *memcpy(void *, void *, s32);
void *GetDispEnv(void *env) {
    memcpy(env, D_80014008, 0x14);
    return env;
}
