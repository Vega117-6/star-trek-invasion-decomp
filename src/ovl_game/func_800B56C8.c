/** Mission_CollectGroupAlive @ 0x800B56C8 (GAME.OVL) [confirmed]
 * (group, array): writes the member records (index via 0x80115f94, +0xc first) with ship +0x1c non-null and
 * active (+0xc) into the array, returns the count; callers Mission_CollectSetAlive and Mission_CollectRefAlive.
 */
#include "common.h"

typedef struct Inner { u8 pad[0xC]; s8 alive; } Inner;
typedef struct Member { u8 pad[0x1C]; Inner *inner; } Member;
typedef struct Group { u8 pad0[9]; u8 count; u8 pad1[2]; s32 first; } Group;

extern Member **D_80115F94;

s32 Mission_CollectGroupAlive(Group *group, Member **out) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < group->count; i++) {
        Member *m = D_80115F94[i + group->first];
        if (m->inner != 0 && m->inner->alive != 0) {
            *out = m;
            out++;
            n++;
        }
    }
    return n;
}
