#include "common.h"
/** GetDrawEnv @ 0x80011C0C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern u8 D_80013FAC[];
void *memcpy(void *, void *, s32);
void *GetDrawEnv(void *env) {
    memcpy(env, D_80013FAC, 0x5C);
    return env;
}
