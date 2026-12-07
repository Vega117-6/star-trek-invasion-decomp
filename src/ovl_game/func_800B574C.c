/** Mission_CollectSetAlive @ 0x800B574C (GAME.OVL) [confirmed]
 * (set, array): scans the 0x8011c2bc entries with set == Script_GetObjectIndex; for type 1 appends the living
 * members of the group (Mission_CollectGroupAlive), for type 0 the object if alive; returns the count. Callers:
 * Ai_FireTurretAtSet, Mission_UpdateSetDrift.
 */
#include "common.h"

typedef struct MissionRef {
    u16 id;
    u16 unk2;
    u16 match;
    u16 unk6;
    u32 unk8;
} MissionRef;

extern MissionRef *D_8011C2BC;
extern u16 D_8011C2B8;
extern u8 *D_8011C29C;
extern void **D_80116134;
extern s32 Mission_GetCompositeIndex(void *obj);
extern s32 Mission_CollectGroupAlive(void *obj, void **out);

s32 Mission_CollectSetAlive(u8 *set, void **out) {
    s32 idx;
    s32 count;
    MissionRef *p;
    u16 id;
    s32 type;
    void *obj;
    void *sub;

    idx = Mission_GetCompositeIndex(set);
    count = 0;
    for (p = D_8011C2BC + *(u16 *)(set + 8); p < D_8011C2BC + D_8011C2B8; p++) {
        if (p->match != (u16)idx) {
            return count;
        }
        id = p->id;
        type = D_8011C29C[id * 8];
        if (type != 1) {
            if (type < 2) {
                if (type == 0) {
                    obj = D_80116134[id];
                    sub = *(void **)((u8 *)obj + 0x1C);
                    if (sub != 0 && *(s8 *)((u8 *)sub + 0xC) != 0) {
                        *out++ = obj;
                        count++;
                    }
                }
            }
        } else {
            count += Mission_CollectGroupAlive(D_80116134[id], out);
        }
    }
    return count;
}
