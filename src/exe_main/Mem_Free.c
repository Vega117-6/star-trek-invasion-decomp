/** Mem_Free @ 0x8003D470 (SLUS_009.24) [confirmed]
 * Frees the block (header bit 31 cleared), checks range and alignment, merges with the next and previous free
 * blocks and updates the first/last free pointers (descriptor +8/+0xC) and free bytes +0x14.
 */
#include "common.h"

typedef struct Heap {
    u32 *start;
    u32 *end;
    u32 *low;
    u32 *high;
    s32 pad10;
    s32 freeBytes;
} Heap;

Heap *D_80056AAC;

void Mem_Free(void *ptr) {
    Heap *heap;
    Heap *heap2;
    u32 *hdr;

    u32 *prev;
    u32 *cur;
    s32 header;

    s32 prevHeader;
    s32 size;
    s32 used;

    if (ptr == 0) {
        return;
    }
    hdr = (u32 *)ptr - 1;
    heap = D_80056AAC;
    if (hdr < heap->start) {
        return;
    }
    if (hdr >= heap->end) {
        return;
    }
    if ((u32)hdr & 3) {
        return;
    }
    header = *(s32 *)hdr;
    if (header >= 0) {
        return;
    }
    size = header ^ 0x80000000;
    used = heap->freeBytes + size;
    prev = (u32 *)((u8 *)hdr + size + 4);
    heap->freeBytes = used;
    prevHeader = *(s32 *)prev;
    if (prevHeader >= 0) {
        { s32 extra = size + 4; size = extra + prevHeader; }
        heap->freeBytes = used + 4;
        if (prev == heap->high) {
            heap->high = hdr;
        }
        if (prev == D_80056AAC->low) {
            D_80056AAC->low = hdr;
        }
    }
    cur = D_80056AAC->start;
    do {
        prev = cur;
        prevHeader = *(s32 *)prev;
        { s32 step = (prevHeader & 0x7FFFFFFC) + 4;
        cur = (u32 *)((u8 *)prev + step); }
    } while (cur < hdr);
    if (prevHeader >= 0) {
        heap2 = D_80056AAC;
        { s32 extra = size + 4; size = extra + prevHeader; }
        heap2->freeBytes = heap2->freeBytes + 4;
        if (hdr == heap2->high) {
            heap2->high = prev;
        }
        hdr = prev;
    }
    if (hdr < D_80056AAC->low) {
            D_80056AAC->low = hdr;
        }
        if (D_80056AAC->high < hdr) {
            D_80056AAC->high = hdr;
        }
    *(s32 *)hdr = size;
}
