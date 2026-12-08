#include "common.h"
/** AddPrims @ 0x80010838 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { unsigned addr:24; unsigned len:8; } P_TAG_;
void AddPrims(void *ot, void *p0, void *p1)
{
    ((P_TAG_ *)p1)->addr = ((P_TAG_ *)ot)->addr;
    ((P_TAG_ *)ot)->addr = (unsigned long)p0;
}
