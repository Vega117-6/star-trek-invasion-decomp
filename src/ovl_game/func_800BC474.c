/** Projectile_FindInRadius @ 0x800BC474 (GAME.OVL) [confirmed]
 * Scans the list from param_1 via link +0x68, skips inactive ones (+0), prefilters |dx|,|dy|,|dz| <= radius on
 * position +0x2C..0x34 and then Math_ApproxDistance3; returns the first within radius; callers
 * Tractor_UpdateLink and Tractor_UpdateShipLink; twin of Obj_FindInRadius 800BC384 on the ship list.
 */
#include "common.h"

#define F32(p, off) (*(s32 *)((u8 *)(p) + (off)))
extern s32 Math_ApproxDistance3(s32, s32, s32);
void *Projectile_FindInRadius(void *list, s32 *pos, s32 radius) {
    s32 dx, dy, dz;
    while (list != NULL) {
        if (*(u8 *)list != 0) {
            dx = F32(list, 0x2C) - pos[0];
            if (dx < 0) dx = pos[0] - F32(list, 0x2C);
            dy = F32(list, 0x30) - pos[1];
            if (dy < 0) dy = pos[1] - F32(list, 0x30);
            dz = F32(list, 0x34) - pos[2];
            if (dz < 0) dz = pos[2] - F32(list, 0x34);
            if (radius >= dx) {
                if (radius >= dy) {
                    if (radius >= dz) {
                        if (radius >= Math_ApproxDistance3(dx, dy, dz)) return list;
                    }
                }
            }
        }
        list = *(void **)((u8 *)list + 0x68);
    }
    return list;
}
