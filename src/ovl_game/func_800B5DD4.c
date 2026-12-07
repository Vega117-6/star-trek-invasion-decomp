/** Ship_CollectNearbyWithDistance @ 0x800B5DD4 (GAME.OVL) [confirmed]
 * Read: live ships (+0xfc&0x14)==4 other than param_1; radius param_3 or 15000, large 0x100000:
 * Ai_GetAvoidRadius or radius+0xf8*5; writes (ship, distance) pairs.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[0xF8 - 0xD];
    s32 radius;
    u32 flags;
    u8 pad2[0x130 - 0x100];
    struct Ship *next;
} Ship;

extern Ship *Obj_GetListHead(s32 kind);
extern s32 Ship_GetDistance(Ship *a, Ship *b);
extern s32 Ai_GetAvoidRadius(Ship *a, Ship *b);
s32 Ship_CollectNearbyWithDistance(Ship *self, s32 *out, s32 maxDist) {
    Ship *s;
    s32 dist;
    s32 limit;
    s32 count = 0;

    for (s = Obj_GetListHead(1); s != 0; s = s->next) {
        if (s->active != 0) { if ((s->flags & 0x14) == 4) { if (self != s) {
            dist = Ship_GetDistance(self, s);
            if (maxDist == 0) {
                if (!(s->flags & 0x100000)) {
                    limit = 15000;
                } else if (self->flags & 0x100000) {
                    limit = s->radius * 5;
                } else {
                    limit = Ai_GetAvoidRadius(self, s);
                }
            } else {
                limit = maxDist;
            }
            if (dist <= limit) {
                *out++ = (s32)s;
                *out++ = dist;
                count++;
            }
        }
    }
    }}
    return count;
}
