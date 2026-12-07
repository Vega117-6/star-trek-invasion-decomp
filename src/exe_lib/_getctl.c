/** _getctl @ 0x80013330 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern unsigned char D_80014104[];
int _getctl(int n) { return D_80014104[n]; }
