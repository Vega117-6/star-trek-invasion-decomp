#include "common.h"
/** Gfx_AllocOrderingTables @ 0x8002A0F0 (SLUS_009.24) [confirmed]
 * Allocates the two OTs (0x8005C3E8, 0x8005C460) with Mem_Alloc: 0xC20 entries (0x3080 bytes), or 0x1840 entries
 * (0x6100 bytes) for 2-player missions (id >= 0xF7 or 0x8005BD00); size stored at 0x8005C48C.
 */

void *Mem_Alloc(s32 size);
extern s32 D_8005BCF8;
extern s32 D_8005BCFC;
extern s32 D_8005BD00;
extern void *D_8005C3E8;
extern void *D_8005C460;
extern s16 D_8005C48C;
void Gfx_AllocOrderingTables(void) {
    s32 size;
    s32 h = D_8005BD00;
    if (h == 0) {
        h = D_8005BCFC;
        if (h == 0) {
            h = D_8005BCF8;
        }
    }
    size = 0x3080;
    if (h >= 247) {
        size = 0x6100;
        D_8005C48C = 0x1840;
    } else {
        D_8005C48C = 0xC20;
    }
    D_8005C3E8 = Mem_Alloc(size);
    D_8005C460 = Mem_Alloc(size);
}
