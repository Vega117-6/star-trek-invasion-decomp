/** Gfx_FreePrimBuffers @ 0x800299D8 (SLUS_009.24) [confirmed]
 * calls 0x8002A180 and frees with Mem_Free the two primitive buffers 0x8005C3EC/0x8005C464, zeroing the
 * pointers.
 */
#include "common.h"

extern void Gfx_FreeOrderingTables(void);
extern void Mem_Free(void *ptr);
extern s32 D_8005C3EC[];
extern s32 D_8005C464;

void Gfx_FreePrimBuffers(void) {
    Gfx_FreeOrderingTables();
    Mem_Free((void *) D_8005C3EC[0]);
    Mem_Free((void *) D_8005C464);
    D_8005C3EC[0] = 0;
    D_8005C464 = 0;
}
