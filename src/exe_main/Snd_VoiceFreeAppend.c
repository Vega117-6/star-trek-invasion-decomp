/** Snd_VoiceFreeAppend @ 0x8003EFE0 (SLUS_009.24) [confirmed]
 * Read: inserts the descriptor at the tail of the doubly linked free list 0x800697F8/FC.
 */
#include "common.h"

extern void *D_800697F8;
extern void *D_800697FC[];

void Snd_VoiceFreeAppend(void *node) {
    *(void **)((u8 *)node + 0xC) = 0;
    *(void **)((u8 *)node + 0x8) = D_800697FC[0];
    if (D_800697FC[0] == 0) {
        D_800697F8 = node;
    } else {
        *(void **)((u8 *)D_800697FC[0] + 0xC) = node;
    }
    D_800697FC[0] = node;
}
