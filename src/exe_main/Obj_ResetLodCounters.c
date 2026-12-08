#include "common.h"
/** Obj_ResetLodCounters @ 0x8001F3C8 (SLUS_009.24) [confirmed]
 * for each object in list 1 (Obj_GetListHead(1), link +0x130) sets to 1 the counter at obj+0x158+cam*4;
 * Obj_DrawModel (8001ae08) decrements it and at <1 calls Model_SelectLod (new LOD in +0x15A+cam*4, then a random
 * countdown 2..9); called from Cam_ApplySavedStates.
 */

typedef struct { u8 pad[0x130]; u8 *next; u8 pad2[0x24]; struct { s16 v; s16 p; } lod[1]; } Obj;
extern Obj *Obj_GetListHead(s32 list);
void Obj_ResetLodCounters(s32 index) {
    Obj *obj = Obj_GetListHead(1);
    while (obj != NULL) {
        obj->lod[index].v = 1;
        obj = (Obj *)obj->next;
    }
}
