#include "common.h"
/** Gfx_GetPrimBufferFree @ 0x8002A2BC (SLUS_009.24) [confirmed]
 * Returns the primitive buffer size at 0x8005C47C minus the space already used (pointer 0x1F8001C8 minus buffer
 * start at +0x74 of the current buffer).
 */

typedef struct { u8 pad[0x70]; s32 ot; s32 prim; } DB;
s32 D_80056B18;
extern DB *D_8005C468;
extern s32 D_8005C47C;
s32 Gfx_GetPrimBufferFree(void) {
    s32 used;
    used = D_80056B18;
    used -= D_8005C468->prim & 0xFFFFFF;
    return D_8005C47C - used;
}
