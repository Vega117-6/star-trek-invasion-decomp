#include "common.h"
/** Ai_FindShipInCone @ 0x800A8DD8 (GAME.OVL) [confirmed]
 * Among the ships (obj+0xC != 0, (+0xFC&0x3010) == 0x2000 = capturable) within param_3, selects the nearest with
 * dot(direction, unit vector to ship) > 0xE42 (about 15 degrees). Sole caller Ai_UpdateCaptureBeam.
 */

typedef struct ConeObject {
    u8 unk00[0xC];
    s8 active;
    u8 unk0D[0x14 - 0xD];
    s32 pos[3];
    u8 unk20[0xFC - 0x20];
    s32 flags;
    u8 unk100[0x130 - 0x100];
    struct ConeObject *next;
} ConeObject;

s32 Math_ApproxDistance3(s32, s32, s32, s32);       /* extern */
s32 Math_DotProduct(s32 *, s32 *);                  /* extern */
s32 Math_NormalizeVector(s32 *, s32 *);             /* extern */
void *Obj_GetListHead(s32);                         /* extern */

ConeObject *Ai_FindShipInCone(s32 *origin, s32 *direction, s32 maxDist) {
    s32 offset[3];
    s32 facing[3];
    ConeObject *best;
    ConeObject *obj;
    s32 bestDist;
    s32 dist;
    s32 originX;

    best = NULL;
    bestDist = maxDist;
    obj = Obj_GetListHead(1);
    if (obj != NULL) {
        do {
            if (obj->active != 0) {
                if ((obj->flags & 0x3010) == 0x2000) {
                    originX = origin[0];
                    dist = Math_ApproxDistance3(originX - obj->pos[0], origin[1] - obj->pos[1], origin[2] - obj->pos[2], originX);
                    if (dist < bestDist) {
                        offset[0] = obj->pos[0] - origin[0];
                        offset[1] = obj->pos[1] - origin[1];
                        offset[2] = obj->pos[2] - origin[2];
                        Math_NormalizeVector(offset, offset);
                        Math_NormalizeVector(direction, facing);
                        if (Math_DotProduct(facing, offset) >= 0xE43) {
                            best = obj;
                            bestDist = dist;
                        }
                    }
                }
            }
            obj = obj->next;
        } while (obj != NULL);
    }
    return best;
}
