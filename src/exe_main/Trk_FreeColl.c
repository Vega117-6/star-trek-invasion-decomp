#include "common.h"
/** Trk_FreeColl @ 0x8002A834 (SLUS_009.24) [confirmed]
 * Frees the 0x10-byte COLL structure (+0 short flag, +0xC pointer to the 0x28-byte root). If the root has +0x10
 * child nodes (stride 0x28, array at +0x14), frees for each the two lists (+0x1C and +0x24, counts +0x18/+0x20);
 * otherwise the root's lists. Then root and structure. Called from Model_FreePart, Model_FreeMesh,
 * Model_FreeSlot, Trk_LoadColl.
 */

struct TrkCollEntry {
    u8 pad00[0x18];
    s32 flagA;
    void *ptrA;
    s32 flagB;
    void *ptrB;
};

struct TrkCollData {
    u8 pad00[0x10];
    s16 entryCount;
    s16 pad12;
    struct TrkCollEntry *entries;
    s32 flag18;
    void *ptr1C;
    s32 flag20;
    void *ptr24;
};

struct TrkColl {
    s16 kindA;
    u8 pad02[0x0A];
    struct TrkCollData *data;
};

extern void Mem_Free(void *ptr);

void Trk_FreeColl(struct TrkColl *coll) {
    struct TrkCollData *data;
    struct TrkCollEntry *entry;
    s16 count;
    s16 index;

    if (coll->kindA != 0) {
        data = coll->data;
        count = data->entryCount;
        if (count != 0) {
            entry = data->entries;
            for (index = 0; index < count; index++) {
                if (entry->flagA != 0) {
                    Mem_Free(entry->ptrA);
                }
                if (entry->flagB != 0) {
                    Mem_Free(entry->ptrB);
                }
                entry++;
            }
            Mem_Free(coll->data->entries);
        } else {
            if (data->flag18 != 0) {
                Mem_Free(data->ptr1C);
            }
            if (coll->data->flag20 != 0) {
                Mem_Free(coll->data->ptr24);
            }
        }
        Mem_Free(coll->data);
    }
    Mem_Free(coll);
}
