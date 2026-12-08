#include "common.h"
/** Vram_LinkUsed @ 0x8003D040 (SLUS_009.24) [confirmed]
 * Increments the page's used counter and inserts the node at the head of the used list 0x80056C20.
 */

extern u8 D_80069748[];
void *D_80056C20;

u8 Vram_LinkUsed(void *arg0) {
    s32 idx;
    s32 idxRet;
    void *head;

    idx = *(s16 *)((u8 *)arg0 + 6) * 2;
    D_80069748[idx] = D_80069748[idx] + 1;
    head = D_80056C20;
    *(s32 *)((u8 *)arg0 + 0x14) = 0;
    *(void **)((u8 *)arg0 + 0x10) = head;
    if (head != NULL) {
        *(void **)((u8 *)head + 0x14) = arg0;
    }
    idxRet = *(s16 *)((u8 *)arg0 + 6) * 2;
    D_80056C20 = arg0;
    return D_80069748[idxRet];
}
