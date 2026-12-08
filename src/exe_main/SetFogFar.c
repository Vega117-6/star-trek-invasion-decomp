#include "common.h"
/** SetFogFar @ 0x800491A0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern void SetDQA(s32);
extern void SetDQB(s32);

void SetFogFar(s32 arg0, s32 arg1) {
    SetDQA((-arg0 * 64) / arg1);
    SetDQB(0x01400000);
}
