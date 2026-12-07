/** Vram_SplitNeighbour @ 0x8003CA28 (SLUS_009.24) [confirmed]
 * Resolves the neighbour with Pool_FromHandle(+4 | 0x20000), zeroes links +4 and reduces w/h of one of the two
 * rectangles (Vram_UnlinkFree/InsertFree) after an allocation.
 */
#include "common.h"

typedef struct VramBlock {
    s32 unk0;
    u16 handle; /* 0x4 */
    s16 unk6;
    s16 x;      /* 0x8 */
    s16 y;      /* 0xA */
    u16 w;      /* 0xC */
    s16 h;      /* 0xE */
} VramBlock;

void *Pool_FromHandle(s32);
void Vram_InsertFree(VramBlock *);
void Vram_UnlinkFree(VramBlock *);

void Vram_SplitNeighbour(VramBlock *block, s32 arg1, s32 arg2) {
    s32 unused;
    VramBlock *other;

    other = Pool_FromHandle(0x20000 | block->handle);
    other->handle = 0;
    block->handle = 0;
    if (block->h < other->h) {
        if (other->x < block->x + arg1) {
            Vram_UnlinkFree(other);
            other->h = other->h - block->h;
            Vram_InsertFree(other);
            return;
        }
        block->w = block->w - other->w;
        return;
    }
    if (other->y < block->y + arg2) {
        Vram_UnlinkFree(other);
        other->w = other->w - block->w;
        Vram_InsertFree(other);
        return;
    }
    block->h = block->h - other->h;
}
