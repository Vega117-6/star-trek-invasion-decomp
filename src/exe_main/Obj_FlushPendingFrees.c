#include "common.h"
/** Obj_FlushPendingFrees @ 0x80030320 (SLUS_009.24) [confirmed]
 * For each object in the pending queue 0x80065E30 (short count 0x80065FA6, max 0x46): +0xC=0, Obj_UnlinkActive,
 * Obj_PushFree, removes from the class list if +0x16A!=0, decrements the total 0x80065FA4. Called every frame
 * from Obj_RenderAll.
 */

struct PendingFreeList {
    void *entries[93];
    u16 freeCount;
    s16 pendingCount;
};
extern s16 D_80065FA6[];
void Obj_UnlinkActive(void *);
void Obj_PushFree(void *);
void Obj_UnlinkFromClassList(void *, u8);

void Obj_FlushPendingFrees(void) {
    s32 unused[2];
    struct PendingFreeList *list;
    void **entry;
    u8 *obj;
    s32 i;
    s16 *countp;

    countp = D_80065FA6;
    do { i = 0; } while (0);
    if (*countp > 0) {
        list = (struct PendingFreeList *)((u8 *)countp - 0x176);
        entry = list->entries;
        do {
            obj = *entry;
            obj[0xC] = 0;
            Obj_UnlinkActive(obj);
            Obj_PushFree(obj);
            if (obj[0x16A] != 0) {
                Obj_UnlinkFromClassList(obj, obj[0x16A]);
            }
            entry++;
            i++;
            list->freeCount--;
        } while (i < list->pendingCount);
    }
    D_80065FA6[0] = 0;
}
