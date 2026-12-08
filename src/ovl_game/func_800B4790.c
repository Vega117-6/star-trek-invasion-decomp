#include "common.h"
/** Obj_GetSpeed @ 0x800B4790 (GAME.OVL) [confirmed]
 * Math_Sqrt of (pos +0x14..+0x1c minus previous position +0x20..+0x28)^2: displacement per frame; ~20 callers
 * including Projectile_Spawn*, Ai_Order*, Pad_RumbleOnImpact.
 */

typedef struct { u8 pad[0x14]; s32 x, y, z; s32 prevX, prevY, prevZ; } Obj;
s32 Math_Sqrt(s32 v);
s32 Obj_GetSpeed(Obj *o) {
    s32 dx = o->x - o->prevX;
    s32 dy = o->y - o->prevY;
    s32 dz = o->z - o->prevZ;
    return Math_Sqrt(dx * dx + dy * dy + dz * dz);
}
