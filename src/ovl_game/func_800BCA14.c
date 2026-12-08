#include "common.h"
/** Ai_CanHitTarget @ 0x800BCA14 (GAME.OVL) [confirmed]
 * Target must be in the field of view (Model_IsInView) and at distance <= 8*own radius (+0xF8); for capitals it
 * instead traces a ray along the forward axis (Collision_RaycastShip) within 80116DC4. Callers Ai_FindObstacle,
 * Ai_FireBeamAtTarget, Ai_UpdateAttack.
 */

typedef struct { s16 v; u8 pad[98]; } ModelEntry;

typedef struct Ship {
    u8 pad0[0xD];
    s8 d;
    u8 padE[0x14 - 0xE];
    s32 x, y, z;
    u8 pad20[0xF8 - 0x20];
    s32 range;
    u32 flags;
    u8 pad100[0x10C - 0x100];
    u8 matrix[4];
    s16 dirX;
    u8 pad112[4];
    s16 dirY;
    u8 pad118[4];
    s16 dirZ;
    u8 pad11E[0x160 - 0x11E];
    s16 model;
} Ship;

extern ModelEntry D_8005C9DA[];
extern s32 D_80116DC4;

void ApplyTransposeMatrixLV(void *, s32 *, s32 *);
s32 Model_IsInView(s32, s32, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);
s32 Collision_RaycastShip(s32 *, s32 *, Ship *, s32);

s32 Ai_CanHitTarget(Ship *a, Ship *b, s32 arg2, u8 *out) {
    s32 d[3];
    s32 loc[3];
    s32 end[3];
    s32 start[3];
    s32 dist;

    d[0] = b->x - a->x;
    d[1] = b->y - a->y;
    d[2] = b->z - a->z;
    ApplyTransposeMatrixLV(a->matrix, d, loc);
    if (Model_IsInView(D_8005C9DA[b->model].v, b->d, loc) == 0) goto fail;
    dist = Math_ApproxDistance3(d[0], d[1], d[2]);
    if (!(b->flags & 0x100000)) {
        return a->range * 8 >= dist;
    }
    if (D_80116DC4 < dist) goto fail;
    end[0] = a->x + ((a->dirX * dist) >> 12);
    end[1] = a->y + ((a->dirY * dist) >> 12);
    end[2] = a->z + ((a->dirZ * dist) >> 12);
    start[0] = a->x;
    start[1] = a->y;
    start[2] = a->z;
    if (out != 0) *out = 1;
    if (Collision_RaycastShip(start, end, b, arg2)) return 1;
fail:
    return 0;
}
