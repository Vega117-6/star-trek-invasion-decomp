/** Gfx_AddPrimLen @ 0x8001D1BC (SLUS_009.24) [confirmed]
 * generic addPrim: inserts the packet at the head of the list *param_1 with tag = old link OR param_3 (length).
 */
#include "common.h"

void Gfx_AddPrimLen(u32 *ot, u32 *prim, u32 len)
{
    union { u64 d; u32 w[2]; float f[2]; } n;
    n.w[1] = *ot;
    *ot = (u32)prim;
    n.w[1] |= len;
    *(float *)prim = n.f[1];
}
