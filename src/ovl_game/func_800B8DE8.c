/** Collision_ShipVsShipPart @ 0x800B8DE8 (GAME.OVL) [confirmed]
 * If the part (param_3) has flag +0x34&8 exits with 0; without mesh (**(short**)(p3+0x30)==0) or with ship flag
 * +0x100&0x1000 uses a sphere of radius max(+0xf8 of both ships) and Math_ApproxDistance3; otherwise for each
 * probe point (g8011d8a4 for player 0 80115ed4, g8011d8a8 for player 2, step 0x10, count g8011d808) calls
 * Collision_SegmentVsPartMesh; caller Collision_ShipVsShip.
 */
#include "common.h"

typedef struct Vec { s32 x, y, z, pad; } Vec;
typedef struct PartDef { s16 kind; } PartDef;
typedef struct Part { u8 pad0[0x30]; PartDef *def; s32 flags; } Part;
typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0xF8 - 0x20];
    s32 radius;
    u8 padFC[4];
    s32 flags;
} Ship;
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Ship_GetPartSphere(Ship *ship, Part *part, s32 idx, s32 *radius, Vec *center, s32 flag);
extern s32 Collision_SegmentVsPartMesh(u8 *mesh, s32 *pos, Ship *ship, Part *part, s32 idx, s32 a, s32 b, s32 c);
extern struct { Ship *volatile p0; Ship *p1; } g_PlayerShips;
extern u8 *D_8011D8A4;
extern u8 *D_8011D8A8;
extern s32 D_8011D808;

s32 Collision_ShipVsShipPart(Ship *a, Ship *b, Part *part, s32 idx)
{
    Vec c;
    Vec d;
    s32 radius;
    u8 *mesh = 0;
    s32 i;
    s32 dx, dy, dz;

    if (part->flags & 8) return 0;
    if (part->def->kind == 0 || (b->flags & 0x1000)) {
        radius = b->radius;
        if (radius < a->radius) radius = a->radius;
        d.x = dx = b->x - a->x;
        d.y = dy = b->y - a->y;
        d.z = dz = b->z - a->z;
        if (radius < dx) return 0;
        if (radius < dy) return 0;
        if (radius < dz) return 0;
        if (radius < Math_ApproxDistance3(dx, dy, dz)) goto zero;
        return 1;
    }
    Ship_GetPartSphere(b, part, idx, &radius, &c, 1);
    {
        s32 cx = c.x, cy = c.y;
        dx = a->x;
        d.x = dx = dx - cx;
        d.y = a->y - cy;
        *(volatile s32 *)&d.z = a->z - c.z;
    }
    if (a == g_PlayerShips.p0) mesh = D_8011D8A4;
    else if (a == g_PlayerShips.p1) mesh = D_8011D8A8;
    for (i = 0; i < D_8011D808; i++, mesh += 0x10) {
        if (Collision_SegmentVsPartMesh(mesh, &a->x, b, part, idx, 1, 0, 1)) return 1;
    }
zero:
    return 0;
}
