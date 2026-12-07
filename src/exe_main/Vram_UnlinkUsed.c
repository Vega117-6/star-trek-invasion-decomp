/** Vram_UnlinkUsed @ 0x8003CFB0 (SLUS_009.24) [confirmed]
 * Decrements the used counter (byte 0 of 0x80069748+page*2) and unlinks the node from the used list with head
 * 0x80056C20; returns the counter.
 */
#include "common.h"

void *D_80056C20;
extern u8 D_80069748[];

u8 Vram_UnlinkUsed(void *arg0) {
    s32 idx;
    void *prev;
    void *next;

    idx = *(s16 *)((u8 *)arg0 + 6) * 2;
    D_80069748[idx] = D_80069748[idx] - 1;
    prev = *(void **)((u8 *)arg0 + 0x10);
    if (prev != NULL) {
        *(void **)((u8 *)prev + 0x14) = *(void **)((u8 *)arg0 + 0x14);
    }
    next = *(void **)((u8 *)arg0 + 0x14);
    if (next != NULL) {
        *(void **)((u8 *)next + 0x10) = *(void **)((u8 *)arg0 + 0x10);
    } else {
        D_80056C20 = *(void **)((u8 *)arg0 + 0x10);
    }
    return D_80069748[*(s16 *)((u8 *)arg0 + 6) * 2];
}
