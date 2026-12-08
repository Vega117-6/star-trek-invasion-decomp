#include "common.h"
/** Vram_Reset @ 0x8003C594 (SLUS_009.24) [confirmed]
 * Walks the free list by width from 0x80056C10 and the used-rectangle list 0x80056C20, freeing nodes
 * (Vram_UnlinkFree/Used + Pool_Free), then zeroes counters and mask 0x80056C18.
 */

void Pool_Free(void *);
void Vram_UnlinkFree(void *);
void Vram_UnlinkUsed(void *);
void *D_80056C10;
s32 D_80056C18;
void *D_80056C20;
extern s32 D_80069748[];

void Vram_Reset(void) {
    void *node;
    void *next;
    s32 *p;
    s32 *end;

    node = D_80056C10;
    next = *(void **)((u8 *)node + 0x10);
    if (next != NULL) {
        do {
            Vram_UnlinkFree(node);
            Pool_Free(node);
            node = next;
            next = *(void **)((u8 *)node + 0x10);
        } while (next != NULL);
    }
    node = D_80056C20;
    if (node != NULL) {
        do {
            next = *(void **)((u8 *)node + 0x10);
            Vram_UnlinkUsed(node);
            Pool_Free(node);
            node = next;
        } while (node != NULL);
    }
    p = D_80069748;
    end = p + 16;
    if (p < end) {
        do {
            *p = 0;
            p++;
        } while (p < end);
    }
    D_80056C18 = 0;
}
