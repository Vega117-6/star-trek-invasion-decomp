/** Tractor_FindTarget @ 0x800E2DBC (GAME.OVL) [confirmed]
 * Walks list 1: alive ships with (+0xfc&0x3010)==0x2000 within the local box (limit 4000 or 8005c9da scaled),
 * cone dot>0xf6e (>3000 if dist<8000), dist < +0x54*15000/+0x58; the nearest one: state +0x60=3, +0xfc|=0x1000,
 * offset +0x20, saves +0x40 and replaces it with 800e31c0, event 0x1a.
 */
#include "common.h"

typedef struct Owner {
    u8 pad00[0x50];
    s32 id;
} Owner;

typedef struct Obj {
    Owner *owner;
    u8 pad04[8];
    s8 active;
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0x20];
    void *hook;
    u8 pad44[0xB8];
    u32 flags;
    u8 pad100[0xC];
    u8 matrix[0x24];
    struct Obj *next;
    u8 pad134[0x2C];
    s16 type;
} Obj;

typedef struct Tractor {
    u8 pad00[4];
    Obj *ship;
    u8 pad08[0x10];
    Obj *target;
    u8 pad1C[4];
    s32 rel[3];
    u8 pad2C[4];
    void *savedHook;
    u8 matrix[0x20];
    s32 range;
    s32 scale;
    u8 pad5C[4];
    s16 state;
    u8 pad62[2];
    s32 speed;
} Tractor;

typedef struct Found {
    Obj *obj;
    s32 dist;
} Found;

typedef struct View {
    u8 pad00[0x1C];
    s16 mat[9];
    u8 pad2E[0x1C0 - 0x2E];
} View;

typedef struct ObjType {
    s16 radius;
    u8 pad02[98];
} ObjType;

extern s16 D_80058DCC;
extern View D_8005BDA8[];
extern ObjType D_8005C9DA[];

Obj *Obj_GetListHead(s32 list);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 Ship_GetDistance(Obj *a, Obj *b);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_DotProduct(s32 *a, s32 *b);
s32 Obj_GetSpeed(Obj *o);
void Math_MulMatrixTransposeLeft(void *a, void *b, void *out);
void Script_RaiseEventWithPair(s32 a, s32 b, s32 c);
void func_800E31C0(void);

void Tractor_FindTarget(Obj *ship, Found *out, Tractor *tr) {
    View *view;
    Obj *obj;
    s32 maxDist;
    s32 vec[3];
    s32 dir[3];
    s32 fwd[3];
    s32 dist;
    s32 radius;
    s32 shift;
    s32 amount;
    s32 type;
    s32 dot;
    s32 limit;
    s16 *m;

    view = &D_8005BDA8[D_80058DCC];
    maxDist = tr->range * 15000 / tr->scale;
    out->obj = 0;
    out->dist = 9999999;
    for (obj = Obj_GetListHead(1); obj != 0; obj = obj->next) {
        if (obj->active == 0) {
            continue;
        }
        if ((obj->flags & 0x3010) != 0x2000) {
            continue;
        }
        vec[0] = ship->pos[0] - obj->pos[0];
        vec[1] = ship->pos[1] - obj->pos[1];
        vec[2] = ship->pos[2] - obj->pos[2];
        shift = obj->shift;
        amount = __builtin_abs(shift);
        type = obj->type;
        if (type != 0) {
            radius = D_8005C9DA[type].radius;
            if (shift >= 0) {
                radius >>= amount;
                vec[0] >>= amount;
                vec[1] >>= amount;
                vec[2] >>= amount;
            } else {
                radius <<= amount;
                vec[0] <<= amount;
                vec[1] <<= amount;
                vec[2] <<= amount;
            }
        } else {
            radius = 4000;
        }
        ApplyTransposeMatrixLV(view->mat, vec, vec);
        if (vec[0] < 0) {
            if (radius < -vec[0]) {
                continue;
            }
        } else if (radius < vec[0]) {
            continue;
        }
        if (vec[1] < 0) {
            if (radius < -vec[1]) {
                continue;
            }
        } else if (radius < vec[1]) {
            continue;
        }
        dist = Ship_GetDistance(ship, obj);
        dir[0] = obj->pos[0] - ship->pos[0];
        dir[1] = obj->pos[1] - ship->pos[1];
        dir[2] = obj->pos[2] - ship->pos[2];
        Math_NormalizeVector(dir, dir);
        m = view->mat;
        fwd[0] = m[2];
        fwd[1] = m[5];
        fwd[2] = m[8];
        dot = Math_DotProduct(fwd, dir);
        if (dist < 8000) {
            limit = 3000;
        } else {
            limit = 3950;
        }
        if (dot <= limit) {
            continue;
        }
        if (dist < out->dist) {
            if (dist < maxDist) {
                out->obj = obj;
                out->dist = dist;
            }
        }
    }
    if (out->obj == 0) {
        return;
    }
    tr->state = 3;
    tr->target->flags |= 0x1000;
    tr->rel[0] = tr->target->pos[0] - tr->ship->pos[0];
    tr->rel[1] = tr->target->pos[1] - tr->ship->pos[1];
    tr->rel[2] = tr->target->pos[2] - tr->ship->pos[2];
    ApplyTransposeMatrixLV(view->mat, tr->rel, tr->rel);
    tr->speed = Obj_GetSpeed(tr->ship);
    tr->savedHook = tr->target->hook;
    tr->target->hook = func_800E31C0;
    Math_MulMatrixTransposeLeft(tr->target->matrix, view->mat, tr->matrix);
    if (out->obj->owner != 0 && out->obj->owner->id != 0) {
        Script_RaiseEventWithPair(out->obj->owner->id, tr->ship->owner->id, 0x1A);
    }
}
