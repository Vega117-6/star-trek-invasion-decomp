#include "common.h"
/** Model_FreePart @ 0x8002A968 (SLUS_009.24) [confirmed]
 * Frees a part (element of 0x3C in the slot): table at +0x20 (count +0x28, array of 8-byte entries at +0x2C with
 * pointer in +4), 8-byte array at +0x2C (count +0x28) and collision at +0x30 via Trk_FreeColl. Only caller:
 * Model_FreeSlot. Meaning of the blocks not verified.
 */

void Mem_Free(void *);
void Trk_FreeColl(s32);

void Model_FreePart(u8 *self) {
    s32 i;
    u8 *entry;

    if (*(u8 **)(self + 0x20) != NULL) {
        for (i = 0; i < *(s32 *)(*(u8 **)(self + 0x20) + 0x28); i++) {
            Mem_Free(*(void **)(*(u8 **)(*(u8 **)(self + 0x20) + 0x2C) + i * 8 + 4));
        }
        Mem_Free(*(void **)(*(u8 **)(self + 0x20) + 0x2C));
        Mem_Free(*(void **)(self + 0x20));
    }
    entry = *(u8 **)(self + 0x2C);
    for (i = 0; i < *(s32 *)(self + 0x28); i++) {
        Mem_Free(*(void **)(entry + 4));
        entry += 8;
    }
    Mem_Free(*(void **)(self + 0x2C));
    if (*(s32 *)(self + 0x30) != 0) {
        Trk_FreeColl(*(s32 *)(self + 0x30));
    }
}
