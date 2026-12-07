/** Fx_UpdateSortGroups @ 0x80109BE8 (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll (0x800D6728) every frame: for the 29 slots of 0x80121180 clears flag +0; if int timer
 * +0xC is 0 clears counter +2 (free slot), otherwise decrements it.
 */
#include "common.h"

typedef struct SortGroup {
    s16 head;
    s16 flag;
    s16 pad[4];
    s32 timer;
} SortGroup;

extern SortGroup *D_80121180;

void Fx_UpdateSortGroups(void) {
    SortGroup *group;
    SortGroup *entry;
    s32 i;

    group = D_80121180;
    i = 0;
    entry = group;
    do {
        group->head = 0;
        if (entry->timer != 0) {
            entry->timer -= 1;
        } else {
            entry->flag = 0;
        }
        i++;
        entry++;
        group++;
    } while (i < 0x1D);
}
