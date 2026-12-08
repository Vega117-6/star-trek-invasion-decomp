#include "common.h"
/** Obj_PushFree @ 0x8003042C (SLUS_009.24) [confirmed]
 * Puts the object back at the head of the free list 0x80065F48.
 */

extern void *D_80065F48[];

void Obj_PushFree(void *obj) {
    if (D_80065F48[0] != NULL) {
        *(void **)((u8 *)obj + 0x12C) = *(void **)((u8 *)D_80065F48[0] + 0x12C);
        *(void **)((u8 *)D_80065F48[0] + 0x12C) = obj;
    }
    *(void **)((u8 *)obj + 0x130) = D_80065F48[0];
    D_80065F48[0] = obj;
}
