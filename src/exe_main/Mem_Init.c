#include "common.h"
/** Mem_Init @ 0x8003D0B0 (SLUS_009.24) [confirmed]
 * Heap descriptor = *0x8004F95C (6 words: [0] start of blocks, [1] end sentinel with 0x80000000, [4] size), size
 * from 0x8004F960, then Mem_Reset; saved in 0x80056AAC. Called from main.
 */

extern void Mem_Reset(void *block);
extern u8 *D_8004F95C;
extern s32 D_8004F960;
void *D_80056AAC;
typedef struct Heap { u8 *cur; s32 *tail; u8 pad[8]; s32 size; } Heap;
void Mem_Init(void) {
    Heap *heap = (Heap *)D_8004F95C;
    s32 size;
    s32 *tail;

    heap->cur = (u8 *)heap + 0x18;
    size = D_8004F960 - 0x1C;
    D_80056AAC = heap;
    tail = (s32 *)(heap->cur + size);
    heap->size = size;
    heap->tail = tail;
    *tail = 0x80000000;
    Mem_Reset(tail);
}
