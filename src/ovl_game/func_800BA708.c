#include "common.h"
/** Collision_SegmentVsShip @ 0x800BA708 (GAME.OVL) [confirmed]
 * Zeroes g8011d810/d824/d83c, for each active part (part flag &2, step 0x10 in array +0x144, part record step
 * 0x3c in table 8005c9c4) uses Ship_GetPartSphere + Collision_SegmentNearSphere and, if the part has a mesh,
 * Collision_SegmentVsPartMesh with step g80116d8c; saves hit part in g8011d810/g8011d824 and point in g8011d7b8;
 * 5 callers including Tractor_UpdateHeldObject and Player_UpdateLockMode.
 */

typedef struct PartMesh {
    s16 isSphere;
    s16 radius;
} PartMesh;

typedef struct ShipPart {
    u8 pad0[0x30];
    PartMesh *mesh;
    u8 pad1[8];
} ShipPart;

typedef struct PartInst {
    u32 flags;
    u8 pad[0xC];
} PartInst;

typedef struct ShipDef {
    u32 flags;
    u8 pad0[0xC];
    s16 partCount;
    s16 pad1;
    ShipPart *parts;
    u8 pad2[4];
    PartMesh *hullMesh;
    u8 pad3[0x44];
} ShipDef;

typedef struct Ship {
    u8 pad0[0xD];
    s8 scale;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xE0];
    u32 flags;
    u32 flags2;
    u8 pad3[0x3C];
    PartInst *insts;
    u8 pad4[0x18];
    s16 defIndex;
    u8 pad5[9];
    u8 partIndex;
} Ship;

extern ShipDef D_8005C9B0[];
extern s32 D_8011D810;
extern s32 D_8011D824;
extern s32 D_8011D83C;
extern s32 D_8011D7B8[];
extern s32 D_80116D8C;

extern void Ship_GetPartSphere(Ship *ship, ShipPart *part, PartInst *inst, s32 *out, s32 *vec, s32 arg5);
extern s32 Collision_SegmentNearSphere(s32 *p0, s32 *p1, s32 *vec, s32 radius, s32 flag);
extern s32 Collision_SegmentVsPartMesh(s32 *p0, s32 *p1, Ship *ship, ShipPart *part, PartInst *inst, s32 arg5, s32 arg6, s32 arg7);
extern s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);

s32 Collision_SegmentVsShip(s32 *p0, s32 *p1, Ship *ship, s32 maxDist, s32 arg5) {
    ShipDef *def;
    ShipPart *part;
    PartInst *inst;
    s32 count;
    s32 i;
    s32 vec[3];
    s32 radius;
    s32 dx, dy, dz;
    PartMesh *mesh;
    s32 *dst;
    s32 *vp;

    def = &D_8005C9B0[ship->defIndex];
    D_8011D810 = 0;
    D_8011D824 = 0;
    D_8011D83C = 0;
    if (!(def->flags & 1) && !(ship->flags & 0x1000)) {
        if ((ship->flags & 0x800) || (ship->flags2 & 0x80000)) {
            inst = ship->insts + ship->partIndex;
            part = def->parts + ship->partIndex;
            count = 1;
            D_8011D83C = count;
        } else {
            inst = ship->insts;
            part = def->parts;
            count = def->partCount;
        }
        for (i = 0; i < count; part++, i++, inst++) {
            vp = vec;
            dst = D_8011D7B8;
            if (!(inst->flags & 2)) {
                continue;
            }
            Ship_GetPartSphere(ship, part, inst, &radius, vp, arg5);
            if (part->mesh->isSphere == 0) {
                s32 hit;
                if (radius < maxDist) {
                    hit = Collision_SegmentNearSphere(p0, p1, vp, maxDist, 0);
                } else {
                    hit = Collision_SegmentNearSphere(p0, p1, vp, radius, 0);
                }
                if (!hit) {
                    continue;
                }
                do { dst[0] = p0[0];
                dst[1] = p0[1];
                dst[2] = p0[2];
                D_8011D810 = (s32)inst;
                D_8011D824 = (s32)part;
                return 1; } while (0);
                
return 1;
            }
            if (!Collision_SegmentNearSphere(p0, p1, vp, radius, 1)) {
                continue;
            }
            if (Collision_SegmentVsPartMesh(p0, p1, ship, part, inst, arg5, D_80116D8C, 0)) {
                D_8011D810 = (s32)inst;
                D_8011D824 = (s32)part;
                return 1;
            }
        }
        return 0;
    }
    mesh = def->hullMesh;
    if (mesh->isSphere != 0) {
        return 0;
    }
    if (ship->scale >= 0) {
        radius = mesh->radius << ship->scale;
    } else {
        radius = mesh->radius >> -ship->scale;
    }
    if (radius < maxDist) {
        radius = maxDist;
    }
    dx = p0[0] - ship->pos[0];
    if (dx < 0) {
        dx = ship->pos[0] - p0[0];
    }
    if (radius < dx) {
        return 0;
    }
    dy = p0[1] - ship->pos[1];
    if (dy < 0) {
        dy = ship->pos[1] - p0[1];
    }
    if (radius < dy) {
        return 0;
    }
    dz = p0[2] - ship->pos[2];
    if (dz < 0) {
        dz = ship->pos[2] - p0[2];
    }
    if (radius >= dz) {
        if (Math_ApproxDistance3(dx, dy, dz) < radius) {
            return 1;
        }
    }
    return 0;
}
