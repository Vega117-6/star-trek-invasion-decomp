#include "common.h"
/** Obj_FindInRadius @ 0x800BC384 (GAME.OVL) [confirmed]
 * Walks the list with next +0x138 (only live objects +0xc!=0): box pre-test |dx|,|dy|,|dz|<=r then
 * Math_ApproxDistance3<=param_3 from point param_2; sole caller Tractor_UpdateShipLink.
 */

s32 Math_ApproxDistance3(s32, s32, s32);
typedef struct Obj { u8 p0[0xC]; s8 active; u8 pD[7]; s32 x, y, z; u8 p20[0x118]; struct Obj *next; } Obj;
Obj *Obj_FindInRadius(Obj *obj, s32 *pos, s32 radius) {
    s32 dx, dy, dz;
    for (; obj != 0; obj = obj->next) {
        if (obj->active) {
            dx = obj->x - pos[0];
            if (dx < 0) dx = pos[0] - obj->x;
            dy = obj->y - pos[1];
            if (dy < 0) dy = pos[1] - obj->y;
            dz = obj->z - pos[2];
            if (dz < 0) dz = pos[2] - obj->z;
            if (radius < dx) continue;
            if (radius < dy) continue;
            if (radius < dz) continue;
            if (!(radius < Math_ApproxDistance3(dx, dy, dz))) return obj;
        }
    }
    return obj;
}
