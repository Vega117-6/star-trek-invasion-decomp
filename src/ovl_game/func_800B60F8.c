/** Mission_CountSetAlive @ 0x800B60F8 (GAME.OVL) [confirmed]
 * For a set (0x8011c2bc entries with set == Script_GetObjectIndex) sums the living members of the groups
 * (Mission_CountGroupAlive) and adds 1 for each single object with active ship.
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
extern s32 Mission_CountGroupAlive(void *obj);

s32 Mission_CountSetAlive(u8 *a0) {
    s32 idx = Mission_GetCompositeIndex(a0);
    s32 count = 0;
    MissionRef *p = D_8011C2BC + *(u16 *)(a0 + 8);

    if (p < D_8011C2BC + D_8011C2B8) {
        do {
            u16 id;
            s32 type;

            if (p->match != (u16)idx) {
                return count;
            }
            id = p->id;
            type = D_8011C29C[id * 8];
            if (type != 1) {
                if (type < 2) {
                    if (type == 0) {
                        void *obj = D_80116134[id];
                        void *sub = *(void **)((u8 *)obj + 0x1C);

                        if (sub != 0 && *(s8 *)((u8 *)sub + 0xC) != 0) {
                            s32 t; count = t = count + 1;
                        }
                    }
                }
            } else {
                count += Mission_CountGroupAlive(D_80116134[id]);
            }
            p++;
        } while (p < D_8011C2BC + D_8011C2B8);
    }
    return count;
}
