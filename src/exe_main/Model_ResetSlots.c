#include "common.h"
/** Model_ResetSlots @ 0x8002A73C (SLUS_009.24) [confirmed]
 * Sets 0x800569EC=1 and 0x80056B20=0; for the 36 (0x24) slots of 100 bytes at 0x8005C9B0 calls Model_ClearSlot
 * (memset 0) and writes 2000 into the four shorts +0x24..+0x2A (LOD thresholds); then Mem_AllocTop(0xA30) into
 * 0x800569E0 (texture table, +0 is 0xFFFF) and Mem_AllocTop(0xC) into 0x800569E4 (CLUT allocator).
 */

void *Mem_AllocTop(s32);
void Model_ClearSlot(void *);

void *D_800569E0;
void *D_800569E4;
s32 D_800569EC;
s32 D_80056B20;

extern u8 D_8005C9B0[];
extern u8 D_8005C9D4[];
extern u8 D_8005C9D6[];
extern u8 D_8005C9D8[];
extern u8 D_8005C9DA[];
void Model_ResetSlots(void) {
    u8 *table;
    s32 i;
    s32 timeout;
    u8 *slot;
    s32 offset;
    i = 0;
    timeout = 0x7D0;
    slot = D_8005C9B0;
    offset = 0;
    D_80056B20 = 0;
    D_800569EC = 1;
    while (i < 0x24) {
        Model_ClearSlot(slot);
        slot += 0x64;
        *(s16 *)(D_8005C9D4 + offset) = timeout;
        *(s16 *)(D_8005C9D6 + offset) = timeout;
        *(s16 *)(D_8005C9D8 + offset) = timeout;
        *(s16 *)(D_8005C9DA + offset) = timeout;
        offset += 0x64;
        i++;
    }    D_800569E0 = Mem_AllocTop(0xA30);
    D_800569E4 = Mem_AllocTop(0xC);
    table = D_800569E0;
    *(s16 *)(table + 2) = 0;
    *(s16 *)(table + 0) = -1;
    *(s16 *)(table + 6) = 0;
    *(s16 *)(table + 4) = 0;
}
