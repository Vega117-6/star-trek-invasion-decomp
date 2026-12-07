/** Obj_GetDistance @ 0x80031968 (SLUS_009.24) [confirmed]
 * Returns Math_ApproxDistance3 of the difference of positions +0x14/+0x18/+0x1C of two objects. Only caller:
 * Ai_UpdateStrafeTargetOrder.
 */
#include "common.h"

typedef struct { u8 pad[0x14]; s32 x; s32 y; s32 z; } Obj;
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
s32 Obj_GetDistance(Obj *a, Obj *b) {
    return Math_ApproxDistance3(b->x - a->x, b->y - a->y, b->z - a->z);
}
