#include "common.h"
/** Vram_Free @ 0x8003C884 (SLUS_009.24) [confirmed]
 * Vram_UnlinkUsed; if the page has no more used nodes and has free rectangles: Pool_Free + Vram_FreePage +
 * Vram_AddPage (whole page), otherwise restores x and w with shift (+8,+0xC << +4) and Vram_InsertFree. No
 * direct caller in the decompile.
 */

typedef struct VramBlock {
    s16 x;
    s16 y;
    s16 shift;
    s16 page;
    s16 w;
    s16 pad;
    s16 h;
} VramBlock;

extern s32 Vram_UnlinkUsed(VramBlock *);
extern void Pool_Free(VramBlock *);
extern void Vram_FreePage(s32);
extern void Vram_AddPage(s32);
extern void Vram_InsertFree(VramBlock *);
extern u8 D_80069749[];

void Vram_Free(VramBlock *block) {
    s32 page;

    if (block != NULL) {
        page = block->page;
        if ((Vram_UnlinkUsed(block) != 0) || (D_80069749[page * 2] == 0)) {
            block->w = block->w << block->shift;
            block->h = block->h << block->shift;
            block->shift = 0;
            Vram_InsertFree(block);
            return;
        }
        Pool_Free(block);
        Vram_FreePage(page);
        Vram_AddPage(page);
    }
}
