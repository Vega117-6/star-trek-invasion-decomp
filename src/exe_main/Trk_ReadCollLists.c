/** Trk_ReadCollLists @ 0x8002B148 (SLUS_009.24) [confirmed]
 * Reads from the cursor (param_2) two lists: short count + count*0x28 bytes copied into a Mem_Alloc at +0x1C
 * (count at +0x18); then short count + count*0x24 bytes at +0x24 (count at +0x20). Advances the cursor. Only
 * caller: Trk_ParseColl.
 */
#include "common.h"

extern void *Mem_Alloc(s32);
extern void *memcpy(void *, void *, s32);

void Trk_ReadCollLists(u8 *arg0, u8 **arg1) {
    u8 *src;

    src = *arg1;
    *(s32 *)(arg0 + 0x18) = *(s16 *)src;
    src += 2;
    if (*(s32 *)(arg0 + 0x18) != 0) {
        *(void **)(arg0 + 0x1C) = Mem_Alloc(*(s32 *)(arg0 + 0x18) * 0x28);
        memcpy(*(void **)(arg0 + 0x1C), src, *(s32 *)(arg0 + 0x18) * 0x28);
        src += *(s32 *)(arg0 + 0x18) * 0x28;
    }
    *(s32 *)(arg0 + 0x20) = *(s16 *)src;
    src += 2;
    if (*(s32 *)(arg0 + 0x20) != 0) {
        *(void **)(arg0 + 0x24) = Mem_Alloc(*(s32 *)(arg0 + 0x20) * 0x24);
        memcpy(*(void **)(arg0 + 0x24), src, *(s32 *)(arg0 + 0x20) * 0x24);
        src += *(s32 *)(arg0 + 0x20) * 0x24;
    }
    *arg1 = src;
}
