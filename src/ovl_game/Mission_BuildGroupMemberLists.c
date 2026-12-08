#include "common.h"
/** Mission_BuildGroupMemberLists @ 0x80095DAC (GAME.OVL) [confirmed]
 * If 80115f94 is null allocates it (n*4); for each group clears byte +9 (member count), +0xc..+0xf = first
 * index, and appends pointers to the objects whose byte +0x1b equals it. Read by Script_DispatchEvent (+9 and
 * +0xc). Freed by Mission_FreeRuntime.
 */

typedef struct GroupEntry {
    u8 pad0[9];
    u8 count;
    u8 padA[2];
    s32 first;
    u8 pad10[4];
} GroupEntry;
typedef struct MissionObj {
    u8 pad0[0x1B];
    u8 group;
    u8 pad1C[8];
} MissionObj;

extern GroupEntry *D_8011C2E4;
extern MissionObj *D_8011C2DC;
extern u16 D_8011C2E0;
extern u16 D_8011C2D6;
extern MissionObj **D_80115F94;
extern s32 Mission_CountGroupedObjects(void);
extern void *Mem_Alloc(s32 size);

void Mission_BuildGroupMemberLists(void) {
    u16 gi;
    u16 i;
    u16 j;
    GroupEntry *entry;
    MissionObj *obj;

    if (D_80115F94 == 0) {
        D_80115F94 = Mem_Alloc((u16)Mission_CountGroupedObjects() * 4);
    }
    gi = 0;
    entry = D_8011C2E4;
    for (i = 0; i < D_8011C2E0; i++) {
        entry->count = 0;
        entry->first = -1;
        obj = D_8011C2DC;
        for (j = 0; j < D_8011C2D6; j++) {
            if (obj->group == i) {
                if (*(u16 *)&entry->first == 0xFFFF) {
                    entry->first = gi;
                }
                D_80115F94[gi++] = obj;
                entry->count++;
            }
            obj++;
        }
        entry++;
    }
}
