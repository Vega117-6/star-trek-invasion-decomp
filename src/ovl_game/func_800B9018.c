/** Ship_GetPartSphere @ 0x800B9018 (GAME.OVL) [confirmed]
 * Radius = short +2 of the shape (part+0x30) and center = part pos +8/+0xC/+0x10 + short +4/+6/+8, scaled with a
 * shift from ship+0xd; with param_6 applies the ship matrix +0x10c and adds position +0x14; used by the three
 * part collisions.
 */
#include "common.h"

typedef struct { u8 pad0[2]; s16 radius; s16 x; s16 y; s16 z; } Sphere;
typedef struct { u8 pad0[8]; s32 x; s32 y; s32 z; u8 pad14[0xC]; void *link; u8 pad24[0xC]; Sphere *sphere; } Part;
typedef struct { u8 pad0[4]; s32 *pos; } Ctx;
typedef struct { u8 pad0[0xD]; s8 scale; u8 pad0E[6]; s32 x; s32 y; s32 z; u8 pad20[0xE0]; u32 flags100; u32 flags104; u8 pad108[4]; u8 matrix[1]; } Ship;

void ApplyMatrixLV(void *, s32 *, s32 *);

void Ship_GetPartSphere(Ship *ship, Part *part, Ctx *ctx, s32 *radius, s32 *out, s32 flag) {
    Sphere *sp = part->sphere;
    s32 sc;
    s32 n;
    void *link;
    if ((ship->flags100 & 0x800) || (ship->flags104 & 0x80000)) {
        if (flag) {
            out[0] = ship->x;
            out[1] = ship->y;
            out[2] = ship->z;
            sc = ship->scale;
            if (sc >= 0) {
                *radius = sp->radius << sc;
            } else {
                *radius = sp->radius >> -sc;
            }
        } else {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            *radius = sp->radius;
        }
        return;
    }
    link = part->link;
    sc = ship->scale;
    n = __builtin_abs(sc);
    if (link) {
        s32 *p = ctx->pos;
        if (flag) {
            if (sc >= 0) {
                *radius = sp->radius << n;
                out[0] = (p[0x30 / 4] + sp->x) << n;
                out[1] = (p[0x34 / 4] + sp->y) << n;
                out[2] = (p[0x38 / 4] + sp->z) << n;
            } else {
                *radius = sp->radius >> n;
                out[0] = (p[0x30 / 4] + sp->x) >> n;
                out[1] = (p[0x34 / 4] + sp->y) >> n;
                out[2] = (p[0x38 / 4] + sp->z) >> n;
            }
            ApplyMatrixLV(ship->matrix, out, out);
        } else {
            *radius = sp->radius;
            out[0] = p[0x30 / 4] + sp->x;
            out[1] = p[0x34 / 4] + sp->y;
            out[2] = p[0x38 / 4] + sp->z;
        }
    } else {
        if (flag) {
            if (sc >= 0) {
                *radius = sp->radius << n;
                out[0] = (part->x + sp->x) << n;
                out[1] = (part->y + sp->y) << n;
                out[2] = (part->z + sp->z) << n;
            } else {
                *radius = sp->radius >> n;
                out[0] = (part->x + sp->x) >> n;
                out[1] = (part->y + sp->y) >> n;
                out[2] = (part->z + sp->z) >> n;
            }
            ApplyMatrixLV(ship->matrix, out, out);
        } else {
            *radius = sp->radius;
            out[0] = part->x + sp->x;
            out[1] = part->y + sp->y;
            out[2] = part->z + sp->z;
        }
    }
    if (flag) {
        out[0] += ship->x;
        out[1] += ship->y;
        out[2] += ship->z;
    }
}
