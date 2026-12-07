/** AddPrim @ 0x800107FC (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { unsigned addr:24; unsigned len:8; } P_TAG_;
void AddPrim(void *ot, void *p)
{
    ((P_TAG_ *)p)->addr = ((P_TAG_ *)ot)->addr;
    ((P_TAG_ *)ot)->addr = (unsigned long)p;
}
