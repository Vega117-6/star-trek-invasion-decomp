#include "common.h"
/** Reticle_SelectNextTarget @ 0x800F65C4 (GAME.OVL) [confirmed]
 * Walks Obj_GetListHead(1) (next at +0x130) among living ships with flag 0x8004 and not 0x10 (not the player,
 * filter 0x4000 per 8005BE3A) and picks the one projected closest to the reticle +0x44/+0x46 in pixels
 * (Math_ApproxDistance3), then Reticle_LockTarget or ReleaseTarget if it is already the target.
 */

struct Point {
    s16 x;
    s16 y;
};

struct Obj {
    struct Obj *model;
    u8 pad4[8];
    s8 active;
    u8 padD[0xFC - 0xD];
    u32 flags;
    u8 pad100[0x130 - 0x100];
    struct Obj *next;
};

struct Reticle {
    u8 pad0[0x18];
    struct Obj *locked;
    u8 pad1C[0x44 - 0x1C];
    s16 x;
    s16 y;
    u8 pad48[0x64 - 0x48];
    u8 isLocked;
    u8 pad65[0x80 - 0x65];
    struct Point lastPoint;
};

struct PlayerSlot {
    u8 pad0[0x92];
    s16 mode;
    u8 pad94[0x1C0 - 0x94];
};

struct ShipRef {
    s32 pad0;
    struct Obj *ship;
};

extern s16 D_80058DCC;
extern struct PlayerSlot D_8005BDA8[];
extern struct ShipRef *D_80058C98;

extern struct Obj *Obj_GetListHead(s32 list);
extern s32 Cam_ProjectObjectToScreen(struct Obj *obj, struct Point *out);
extern s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
extern void Reticle_ReleaseTarget(struct Reticle *r);
extern void Reticle_LockTarget(struct Reticle *r, struct Obj *obj);

void Reticle_SelectNextTarget(struct Reticle *r) {
    struct PlayerSlot *slot;
    struct Obj *obj;
    struct Obj *best;
    s32 bestDist;
    s32 dist;
    struct Point proj;
    struct Point bestPoint;

    slot = &D_8005BDA8[D_80058DCC];
    bestDist = 9999999;
    best = 0;
    for (obj = Obj_GetListHead(1); obj != 0; obj = obj->next) {
        if (obj->active == 0) {
            continue;
        }
        if ((obj->flags & 0x8004) == 0) {
            continue;
        }
        if (obj->flags & 0x10) {
            continue;
        }
        if (obj == D_80058C98->ship) {
            continue;
        }
        if (slot->mode == 0) {
            if ((obj->flags & 0x4000) == 0) {
                continue;
            }
        } else if (obj->flags & 0x4000) {
            continue;
        }
        if (obj->model != 0 && *(s32 *)((u8 *)obj->model + 0x168) != 0) {
            continue;
        }
        if (Cam_ProjectObjectToScreen(obj, &proj) == 0) {
            continue;
        }
        dist = Math_ApproxDistance3(r->x - proj.x, r->y - proj.y, 0);
        if (dist < bestDist) {
            bestDist = dist;
            best = obj;
            bestPoint = proj;
        }
    }
    if (best != 0) {
        if (r->isLocked != 0 && best == r->locked) {
            Reticle_ReleaseTarget(r);
        } else {
            Reticle_LockTarget(r, best);
            r->lastPoint = bestPoint;
        }
    }
}
