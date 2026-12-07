/** _ctl @ 0x80013308 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern unsigned long *D_80014070;
extern unsigned char D_80014104[];
void _ctl(unsigned long data) { *D_80014070 = data; D_80014104[data >> 24] = data; }
