/** MargePrim @ 0x80010C54 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { unsigned addr: 24; unsigned len: 8; unsigned char r0, g0, b0, code; } P_TAG_;
int MargePrim(void *p0, void *p1)
{
    int len = ((P_TAG_ *)p0)->len + ((P_TAG_ *)p1)->len + 1;
    if (len > 16) return -1;
    ((P_TAG_ *)p0)->len = len;
    *(unsigned long *)p1 = 0;
    return 0;
}
