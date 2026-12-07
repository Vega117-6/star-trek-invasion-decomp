/** Obj_UnlinkFromClassList @ 0x80030480 (SLUS_009.24) [confirmed]
 * Removes from the class doubly linked list (links +0x134/+0x138, heads 0x80065F54 and tails 0x80065F58, stride
 * 8) and zeroes the links; class passed in a1 (shown as param_2 in the decompile). Called from
 * Obj_FlushPendingFrees.
 */
#include "common.h"

extern s32 D_80065F54;
extern s32 D_80065F58;

void Obj_UnlinkFromClassList(void *obj, s32 cls) {
    void *prev = *(void **)((u8 *)obj + 0x134);
    void *next = *(void **)((u8 *)obj + 0x138);

    if (prev != NULL) {
        *(void **)((u8 *)prev + 0x138) = next;
        goto block_4;
    }
    *(void **)((u8 *)&D_80065F54 + cls * 8) = next;
    if (next != NULL) {
        *(void **)((u8 *)next + 0x134) = NULL;
block_4:
        if (next != NULL) {
            *(void **)((u8 *)next + 0x134) = prev;
        } else {
            goto block_6;
        }
    } else {
block_6:
        *(void **)((u8 *)&D_80065F58 + cls * 8) = prev;
        if (prev != NULL) {
            *(void **)((u8 *)prev + 0x138) = NULL;
        }
    }
    *(void **)((u8 *)obj + 0x134) = NULL;
    *(void **)((u8 *)obj + 0x138) = NULL;
}
