/** Vram_UnlinkFree @ 0x8003CDB8 (SLUS_009.24) [confirmed]
 * Decrements the free counter (byte +1 of 0x80069748+page*2) and unlinks the node from the two doubly linked
 * lists (heads 0x80056C10 and 0x80056C14).
 */
#include "common.h"

void *D_80056C10;
void *D_80056C14;
extern u8 D_80069749[];

u8 Vram_UnlinkFree(void *arg0) {
    s32 idx;
    void *next;
    void *prev;
    void *next2;
    void *prev2;

    idx = *(s16 *)((u8 *)arg0 + 6) * 2;
    D_80069749[idx] = D_80069749[idx] - 1;
    next = *(void **)((u8 *)arg0 + 0x14);
    prev = *(void **)((u8 *)arg0 + 0x10);
    *(void **)((u8 *)prev + 0x14) = next;
    if (next == NULL) {
        D_80056C10 = prev;
    } else {
        *(void **)((u8 *)next + 0x10) = prev;
    }
    next2 = *(void **)((u8 *)arg0 + 0x1C);
    prev2 = *(void **)((u8 *)arg0 + 0x18);
    *(void **)((u8 *)prev2 + 0x1C) = next2;
    if (next2 == NULL) {
        D_80056C14 = prev2;
    } else {
        *(void **)((u8 *)next2 + 0x18) = prev2;
    }
    return D_80069749[*(s16 *)((u8 *)arg0 + 6) * 2];
}
