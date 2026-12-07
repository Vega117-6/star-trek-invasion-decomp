/** Mem_GetLargestFree @ 0x8003D130 (SLUS_009.24) [confirmed]
 * Scans the blocks from descriptor+8 to +0xC (header = size, bit 31 = used, so negatives do not count) and
 * returns the maximum. Only caller: Movie_Open.
 */
#include "common.h"

struct MemHeap { s32 pad0; s32 pad4; s32 *first; s32 *last; };
struct MemHeap *D_80056AAC;

s32 Mem_GetLargestFree(void) {
    s32 *cur;
    s32 *end;
    s32 *limit;
    s32 largest;
    s32 size;

    cur = D_80056AAC->first;
    end = D_80056AAC->last;
    largest = 0;
    if (cur <= end) {
        s32 mask = 0x7FFFFFFC;
        limit = end;
        do {
            size = *cur;
            if (largest < size) {
                largest = size;
            }
            cur = (s32 *)((u8 *)cur + ((size & mask) + 4));
        } while (cur <= limit);
    }
    return largest;
}
