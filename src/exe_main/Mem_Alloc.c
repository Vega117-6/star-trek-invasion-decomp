/** Mem_Alloc @ 0x8003D190 (SLUS_009.24) [confirmed]
 * Best-fit on the block heap with header size|0x80000000; 'MEMORY FAILURE' if full. 16 callers.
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

extern char D_8001897C[];
void FatalError(char *msg);
MemPool *D_80056AAC;

void *Mem_Alloc(s32 size)
{
    MemPool *pool;
    s32 *p;
    s32 *end;
    s32 *best;
    s32 bestSize;
    s32 hdr;
    s32 mask;
    s32 *last;

    if (size == 0) {
        return 0;
    }
    size = (size + 3) & ~3;
    p = D_80056AAC->cur;
    end = D_80056AAC->top;
    best = 0;
    bestSize = 0x7FFFFFFF;
if (p <= end) {
        mask = 0x7FFFFFFC;
        last = end;
        do {
            hdr = *p;
            if (hdr >= size) {
                if (hdr < bestSize) {
                    best = p;
                    bestSize = hdr;
                    if (hdr == size) {
                        goto done;
                    }
                }
            }
            p = (s32 *)((u8 *)p + ((hdr & mask) + 4));
        } while (p <= last);
    }
done:
    if (best == 0) {
        FatalError(D_8001897C);
        for (;;) {
        }
    }
    *best = size | 0x80000000;
    if (bestSize != size) {
        size += 4;
        p = (s32 *)((u8 *)best + size);
        *p = bestSize - size;
        if (best == D_80056AAC->cur) {
            D_80056AAC->cur = p;
        }
        if (best == D_80056AAC->top) {
            D_80056AAC->top = p;
        }
    } else {
        pool = D_80056AAC;
        if (pool->cur == pool->top) {
            pool->top = &pool->freeBytes;
            pool->cur = pool->first;
        } else if (best == pool->cur) {
            p = (s32 *)((u8 *)best + size) + 1;
            hdr = *p;
            while (hdr < 0) {
                p = (s32 *)((u8 *)p + ((hdr ^ 0x80000000) + 4));
                hdr = *p;
            }
            D_80056AAC->cur = p;
        } else if (best == pool->top) {
            p = pool->cur;
            do {
                hdr = *p;
                if (hdr >= 0) {
                    pool->top = p;
                } else {
                    hdr ^= 0x80000000;
                }
                p = (s32 *)((u8 *)p + (hdr + 4));
            } while (p != best);
        }
    }
    D_80056AAC->freeBytes -= size;
    return best + 1;
}
