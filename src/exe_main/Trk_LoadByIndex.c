/** Trk_LoadByIndex @ 0x8002B038 (SLUS_009.24) [confirmed]
 * Res_Load(idx,0,1) + Trk_Parse with the name from table 0x8004E8D0, then frees the buffer (FUN_8003D470);
 * returns the model slot.
 */
#include "common.h"

void Mem_Free(void *);
s32 Res_Load(s32, s32, s32);
s32 Trk_Parse(s32, s32, s32);
extern s32 D_8004E8D0[];
extern s32 D_8005C9B0;
extern s32 D_8005C9C4;
extern s32 D_8005C9CC;

s32 Trk_LoadByIndex(s32 arg0, s32 arg1) {
    s32 idx;
    s32 handle;
    s32 result;
    s32 offset;
    s32 flags;
    s16 *ptr;

    idx = arg0 & 0xFFFF;
    handle = Res_Load(idx, 0, 1);
    result = Trk_Parse(handle, arg1, D_8004E8D0[idx]);
    Mem_Free((void *)handle);
    offset = result * 100;
    flags = *(s32 *)((u8 *)&D_8005C9B0 + offset);
    if (flags & 2) {
        return result;
    }
    if (flags & 4) {
        return result;
    }
    if (flags & 1) {
        return result;
    }
    if (*(s32 *)((u8 *)&D_8005C9CC + offset) != 0) {
        return result;
    }
    ptr = *(s16 **)(*(u8 **)((u8 *)&D_8005C9C4 + offset) + 0x30);
    if (ptr != NULL && *ptr == 1) {
        return result;
    }
    *(s32 *)((u8 *)&D_8005C9B0 + offset) = flags | 1;
    return result;
}
