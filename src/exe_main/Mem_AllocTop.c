/** Mem_AllocTop @ 0x8003D378 (SLUS_009.24) [confirmed]
 * Size aligned to 4, taken from the tail of the last free block (descriptor+0xC) with header |0x80000000; falls
 * back to Mem_Alloc if there is not enough room. Used by Pool_Init (0x1900), Gfx_LoadScreenImage,
 * Hud_LoadSprites.
 */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 *first;
    s32 *cur;
    s32 *top;
    s32 unk10;
    s32 freeBytes;
} MemPool;

void *Mem_Alloc(s32);
MemPool *D_80056AAC;

void *Mem_AllocTop(s32 size) {
    MemPool *pool;
    s32 *top;
    s32 *p;
    s32 avail;
    s32 aligned;
    s32 remain;
    s32 step;

    pool = D_80056AAC;
    top = pool->top;
    avail = *top;
    aligned = (size + 3) & ~3;
    if (aligned < avail) {
        step = avail - 4;
        remain = step - aligned;
        *top = remain;
        step = remain + 4;
        top = (s32 *)((u8 *)top + step);
        *top = aligned | 0x80000000;
        remain = D_80056AAC->freeBytes - 4;
        D_80056AAC->freeBytes = remain - aligned;
        return top + 1;
    }
    if (avail < aligned) {
        return Mem_Alloc(aligned);
    }
    { s32 fb = pool->freeBytes; fb -= aligned; p = pool->cur; pool->freeBytes = fb; }

    if (p == pool->top) {
        pool->top = &pool->freeBytes;
        pool->cur = pool->first;
    } else {
        do {
            avail = *p;
            if (avail >= 0) {
                pool->top = p;
            } else {
                avail ^= 0x80000000;
            }
            p = (s32 *)((u8 *)p + (avail + 4));
        } while (p != top);
    }
    return top + 1;
}
