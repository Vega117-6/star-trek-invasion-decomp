/** Gfx_AllocPrimBuffers @ 0x8002992C (SLUS_009.24) [confirmed]
 * allocates with Mem_Alloc two primitive buffers (0x8005C3EC and 0x8005C464, one per video buffer) of the given
 * size rounded to 8, and writes the sentinel 0x06031769 in the last word; then 0x8002A0F0.
 */
#include "common.h"

extern s32 *Mem_Alloc(s32);
extern void Gfx_AllocOrderingTables(void);
extern s32 *D_8005C3EC[];
extern s32 *D_8005C464;
extern s32 D_8005C47C;

void Gfx_AllocPrimBuffers(s32 size) {
    s32 *base;
    s32 *ptr;
    size /= 8;
    size *= 8;
    D_8005C3EC[0] = Mem_Alloc(size);
    D_8005C464 = Mem_Alloc(size);
    base = D_8005C3EC[0];
    D_8005C47C = size;
    ptr = (s32 *)((u8 *)base + (size / 4) * 4 - 4);
    *ptr = 0x06031769;
    base = *(s32 *volatile *)&D_8005C464;
    ptr = (s32 *)((u8 *)base + (size / 4) * 4 - 4);
    *ptr = 0x06031769;
    Gfx_AllocOrderingTables();
}
