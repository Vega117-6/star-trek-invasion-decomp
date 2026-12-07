/** Snd_VoiceFreePrepend @ 0x8003F038 (SLUS_009.24) [confirmed]
 * Read: inserts the descriptor at the head of the free list.
 */
#include "common.h"

extern void *D_800697F8[];
extern void *D_800697FC;

void Snd_VoiceFreePrepend(void *node) {
    *(void **)((u8 *)node + 0x8) = 0;
    *(void **)((u8 *)node + 0xC) = D_800697F8[0];
    if (D_800697F8[0] == 0) {
        D_800697FC = node;
    } else {
        *(void **)((u8 *)D_800697F8[0] + 0x8) = node;
    }
    D_800697F8[0] = node;
}
