#include "common.h"
/** StarMap_IsSharedEdge @ 0x8008B15C (FRONTEND.OVL) [confirmed]
 * Returns 1 if the edge (param_1,param_2) also belongs to another quad of the mesh (excluding param_3)
 */

typedef struct StarEdge {
    s16 p0;
    s16 p1;
    s16 p2;
    s16 p3;
    u8 rest[0x1C - 8];
} StarEdge;

typedef struct StarMap {
    u8 pad0[0x12];
    s16 edgeCount;
    u8 pad1[0x20 - 0x14];
    StarEdge *edges;
} StarMap;

s32 StarMap_IsSharedEdge(s32 arg0, s32 arg1, s32 arg2, StarMap *arg3) {
    s32 result;
    s32 i;
    StarEdge *edge;
    s32 p0; s32 p1; s32 p2; s32 p3;
    for (i = 0; i < arg3->edgeCount; i++) {
        if (i != arg2) {
            edge = (StarEdge *)(i * 0x1C + (s32)arg3->edges);
            p0 = edge->p0;
            p1 = edge->p1;
            p3 = edge->p3;
            p2 = edge->p2;
            if (p0 == arg0) { if (p1 == arg1) goto found; }
            if (p0 == arg1) { if (p1 == arg0) { result = 1; goto done; } }
            if (p1 == arg0) { if (p3 == arg1) goto found; }
            if (p1 == arg1) { if (p3 == arg0) { result = 1; goto done; } }
            if (p3 == arg0) { if (p2 == arg1) goto found; }
            if (p3 == arg1) { if (p2 == arg0) { result = 1; goto done; } }
            if (p2 == arg0) { if (p0 == arg1) goto found; }
            if (p2 == arg1) { if (p0 == arg0) { found: return 1; } }
        }
    }
    result = 0;
done: return result;
}
