#include "common.h"
/** Mission_CountGroupAlive @ 0x800B607C (GAME.OVL) [confirmed]
 * Counts the group members (+9 count, +0xc first index in 0x80115f94) with ship +0x1c non-null and active
 * (+0xc). Callers Mission_CountRefAlive and Mission_CountSetAlive.
 */

typedef struct Sub { u8 pad[0xC]; s8 alive; } Sub;
typedef struct Obj { u8 pad[0x1C]; Sub *sub; } Obj;
typedef struct Group { u8 pad[9]; u8 count; u8 pad2[2]; s32 first; } Group;
extern Obj **D_80115F94;
s32 Mission_CountGroupAlive(Group *group) {
    s32 i;
    s32 alive = 0;
    for (i = 0; i < group->count; i++) {
        Sub *sub = D_80115F94[i + group->first]->sub;
        if (sub != 0) {
            if (sub->alive != 0) {
                alive++; sub = 0;
            }
        }
    }
    return alive;
}
