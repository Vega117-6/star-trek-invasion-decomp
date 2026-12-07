/** Mission_PickSetMemberInRange @ 0x800B5348 (GAME.OVL) [confirmed]
 * Like the group version but for a set: members 0x8011c2bc (12 bytes, +0 index, +4 set) of the set (+8); type
 * from 0x8011c29c[i*8]: 0 object, 1 group (expanded); same distance filters and flag 0x10; returns one at
 * random.
 */
#include "common.h"

typedef struct MissionRef {
    u16 id;
    u16 unk2;
    u16 match;
    u16 unk6;
    u32 unk8;
} MissionRef;

typedef struct Sub { u8 pad[0xC]; s8 alive; u8 pad1[0xEF]; u32 flags; } Sub;
typedef struct Member { u8 pad[0x1C]; Sub *sub; } Member;
typedef struct Group { u8 pad0[9]; u8 count; u8 pad1[2]; s32 first; } Group;

extern MissionRef *D_8011C2BC;
extern u16 D_8011C2B8;
typedef struct RefInfo { u8 type; u8 pad[7]; } RefInfo;
extern RefInfo *D_8011C29C;
extern Group **D_80116134;
extern Member **D_80115F94;
extern Member *D_80059AD8[];
extern s32 Mission_GetCompositeIndex(void *obj);
extern s32 Ship_GetDistance(void *ship, void *sub);
extern s32 Math_RandRange(s32 lo, s32 hi);

Member *Mission_PickSetMemberInRange(u8 *set, void *ship, s32 range) {
    s32 idx = Mission_GetCompositeIndex(set);
    Member *result = 0;
    Member **out = D_80059AD8;
    s32 count = 0;
    MissionRef *p = D_8011C2BC + *(u16 *)(set + 8);

    while (p < D_8011C2BC + D_8011C2B8 && p->match == (u16)idx) {
        {
            switch (D_8011C29C[p->id].type) {
            case 0: {
                Member *m = (Member *)D_80116134[p->id];
                Sub *sub = m->sub;
                if (sub != 0 && sub->alive != 0 && Ship_GetDistance(ship, sub) < range && (m->sub->flags & 0x10) == 0) {
                    *out = m;
                    out++;
                    count++;
                }
                break;
            }
            case 1: {
                s32 i;
                for (i = 0; i < D_80116134[p->id]->count; i++) {
                    Member *m = D_80115F94[i + D_80116134[p->id]->first];
                    Sub *sub = m->sub;
                    if (sub != 0 && sub->alive != 0 && Ship_GetDistance(ship, sub) < range && (m->sub->flags & 0x10) == 0) {
                        *out = m;
                        out++;
                        count++;
                    }
                }
                break;
            }
            case 2:
                break;
            }
        }
        p++;
    }
    if (count != 0) {
        result = D_80059AD8[Math_RandRange(0, count - 1)];
    }
    return result;
}
