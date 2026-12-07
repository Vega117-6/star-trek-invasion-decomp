/** Tractor_UpdateHeldObject @ 0x800E22B8 (GAME.OVL) [confirmed]
 * Object held at +0x18 at offset +0x20..0x28 in the ship system, rotated toward the reticle (ratan2) and kept
 * beyond 5000 with thrust 0xaf; collides with ships in list 1 flag 4 (radius max(0x9c4,+0xf8)) or
 * Collision_SegmentVsShip: impulse x8 on the holding ship, Ship_ApplyImpactSpin on both, sound 0x86.
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x14];
    MATRIX mat;
    u8 pad3C[0x1C0 - 0x3C];
} PlayerCtl;

typedef struct {
    u8 pad0[0x2C];
    s32 speed;
} ShipInfo;

typedef struct Obj {
    ShipInfo *info;
    u8 pad4[8];
    s8 active;
    u8 padD[7];
    s32 x, y, z;
    s32 ox, oy, oz;
    s32 vx, vy, vz;
    u8 pad38[0xF8 - 0x38];
    s32 radius;
    s32 flags;
    u8 pad100[0x30];
    struct Obj *next;
} Obj;

typedef struct {
    u8 pad0[4];
    Obj *ship;
    u8 pad8[0x10];
    Obj *held;
    u8 pad1C[4];
    s32 dir[3];
    u8 pad2C[0x34];
    s16 unk60;
    s16 roll;
    s32 speed;
    u8 pad68[0x5A];
    s16 released;
} Tractor;

void Math_NormalizeVector(void *in, void *out);
s32 Math_DotProduct(void *a, void *b);
void ApplyTransposeMatrixLV(MATRIX *m, void *in, void *out);
void ApplyMatrixLV(MATRIX *m, void *in, void *out);
s32 ratan2(s32 y, s32 x);
void Math_SetIdentityMatrix(MATRIX *m);
void Math_RotateMatrixX(MATRIX *in, MATRIX *out, s32 a);
void Math_RotateMatrixY(MATRIX *in, MATRIX *out, s32 a);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
Obj *Obj_GetListHead(s32 list);
s32 Collision_SegmentVsShip(s32 *a, VECTOR *b, Obj *o, s32 radius, s32 mode);
void Ship_ApplyImpactSpin(Obj *o, s32 *pos, VECTOR *v);
void Snd_PlayAtPosition(s32 *pos, s32 id);

extern s16 D_80058DCC;
extern PlayerCtl D_8005BF68[];

void Tractor_UpdateHeldObject(Tractor *t, s32 *src) {
    VECTOR d;
    VECTOR axis;
    VECTOR loc;
    VECTOR spin;
    VECTOR seg;
    MATRIX m;
    s32 first;
    Obj *ship;
    Obj *obj;
    Obj *o;
    PlayerCtl *p;
    s32 dot;
    s32 yaw;
    s32 pitch;
    s32 step;
    s32 a;
    s32 speed;
    s32 target;
    s32 cur;
    s32 r;
    s32 rad;
    s32 num, den, q;
    s32 ax, ay, az;

    ship = t->ship;
    first = 0;
    p = D_8005BF68;
    obj = t->held;
    if (ship->flags & 0x20000) {
        p--;
    }
    d.vx = obj->x - src[0];
    d.vy = t->held->y - src[1];
    d.vz = t->held->z - src[2];
    Math_NormalizeVector(&d, &d);
    axis.vx = p->mat.m[0][2];
    axis.vy = p->mat.m[1][2];
    axis.vz = p->mat.m[2][2];
    Math_NormalizeVector(&axis, &axis);
    dot = Math_DotProduct(&axis, &d);
    loc.vx = obj->x - src[0];
    loc.vy = obj->y - src[1];
    loc.vz = obj->z - src[2];
    ApplyTransposeMatrixLV(&p->mat, &loc, &loc);
    yaw = ratan2(loc.vx, loc.vz);
    pitch = ratan2(-loc.vy, __builtin_abs(loc.vz));
    if (pitch > 0) {
        step = -1;
        if (pitch >= 6) {
            step = -2;
            a = 0;
        }
        Math_SetIdentityMatrix(&m);
        Math_RotateMatrixX(&m, &m, step);
        ApplyMatrixLV(&m, t->dir, t->dir);
    }
    if (dot > 500) if (yaw != 0) {
        a = __builtin_abs(yaw);
        step = 4;
        if (a < 4) {
            step = a;
        }
        if (yaw >= 2) {
            yaw = step;
        }
        if (yaw < -1) {
            yaw = -step;
        }
        Math_SetIdentityMatrix(&m);
        Math_RotateMatrixY(&m, &m, yaw);
        ApplyMatrixLV(&m, t->dir, t->dir);
    }
    ApplyMatrixLV(&p->mat, t->dir, &obj->x);
    obj->x += ship->x;
    obj->y += ship->y;
    obj->z += ship->z;
    if (t->released == 0 && D_80058DCC == 0) {
        if (Math_ApproxDistance3(obj->x - ship->x, obj->y - ship->y, obj->z - ship->z) < 5000) {
            d.vx = obj->x - ship->x;
            d.vy = obj->y - ship->y;
            d.vz = obj->z - ship->z;
            Math_NormalizeVector(&d, &d);
            obj->x += (d.vx * 175) >> 12;
            obj->y += (d.vy * 175) >> 12;
            obj->z += (d.vz * 175) >> 12;
            d.vx = obj->x - ship->x;
            d.vy = obj->y - ship->y;
            d.vz = obj->z - ship->z;
            ApplyTransposeMatrixLV(&p->mat, &d, t->dir);
        } else {
            t->released = 1;
        }
    }
    speed = ship->info->speed;
    if (D_80058DCC == 0 && t->unk60 != 4) {
        if (speed > 0) {
            if (dot >= -0xE73) {
                goto go;
            }
        }
        if (speed < 0) {
            if (pitch < -0x5A) {
            go:
            if (speed > 0) {
                num = speed * 100;
                den = p->unk0;
                q = num / den;
                target = -(q * 25) / 100;
            } else {
                num = speed * 100;
                den = p->unk4;
                q = num / den;
                if (dot < 0) {
                    target = q / 4;
                } else if (dot < 2000) {
                    target = q * 12 / 100;
                } else {
                    target = q * 6 / 100;
                }
            }
            if (t->roll < target) {
                t->roll += 2;
                if (target < t->roll) {
                    t->roll = target;
                }
            } else if (target < t->roll) {
                t->roll -= 2;
                if (t->roll < target) {
                    t->roll = target;
                }
            }
            goto check;
            }
        }
        t->roll = 0;
    check:
        if (t->roll != 0) {
            Math_SetIdentityMatrix(&m);
            Math_RotateMatrixX(&m, &m, t->roll);
            ApplyMatrixLV(&m, t->dir, t->dir);
        }
    }
    *(s32 *)((u8 *)t + 0x64) = speed;
    if (D_80058DCC == 0) {
        for (o = Obj_GetListHead(1); o != NULL; o = o->next) {
            if (o->active == 0) {
                continue;
            }
            if (o == obj) {
                continue;
            }
            if (o == ship) {
                continue;
            }
            if (!(o->flags & 4)) {
                continue;
            }
            r = 2500;
            if (o->flags & 0x100000) {
                if (!first) {
                    if (obj->x == obj->ox && obj->y == obj->oy && obj->z == obj->oz) {
                        seg.vx = 0;
                        seg.vy = obj->y - obj->oy;
                        seg.vz = obj->z - obj->oz;
                        Math_NormalizeVector(&seg, &seg);
                        seg.vx = obj->x - ((seg.vx * 1000) >> 12);
                        seg.vy = obj->y - ((seg.vy * 1000) >> 12);
                        seg.vz = obj->z - ((seg.vz * 1000) >> 12);
                    } else {
                        seg.vx = obj->ox;
                        seg.vy = obj->oy;
                        seg.vz = obj->oz;
                    }
                    first = 1;
                }
                if (Collision_SegmentVsShip(&obj->x, &seg, o, obj->radius, 1) != 0) {
                    d.vx = obj->x - obj->ox;
                    d.vy = obj->y - obj->oy;
                    d.vz = obj->z - obj->oz;
                    Math_NormalizeVector(&d, &d);
                    obj->x = obj->ox;
                    obj->y = obj->oy;
                    obj->z = obj->oz;
                    ship->vx -= d.vx * 8;
                    ship->vy -= d.vy * 8;
                    ship->vz -= d.vz * 8;
                    spin.vx = (o->x - o->ox) >> 1;
                    spin.vy = (o->y - o->oy) >> 1;
                    spin.vz = (o->z - o->oz) >> 1;
                    Ship_ApplyImpactSpin(ship, &obj->x, &spin);
                    Ship_ApplyImpactSpin(o, &obj->x, &spin);
                    Snd_PlayAtPosition(&obj->x, 0x86);
                    return;
                }
            } else {
                d.vx = obj->x - o->x;
                d.vy = obj->y - o->y;
                d.vz = obj->z - o->z;
                rad = o->radius;
                ax = __builtin_abs(d.vx);
                ay = __builtin_abs(d.vy);
                az = __builtin_abs(d.vz);
                if (r < rad) {
                    r = rad;
                }
                if (Math_ApproxDistance3(ax, ay, az) < r) {
                    Math_NormalizeVector(&d, &d);
                    ship->vx += d.vx * 8;
                    ship->vy += d.vy * 8;
                    ship->vz += d.vz * 8;
                    spin.vx = (o->x - o->ox) >> 1;
                    spin.vy = (o->y - o->oy) >> 1;
                    spin.vz = (o->z - o->oz) >> 1;
                    Ship_ApplyImpactSpin(ship, &obj->x, &spin);
                    Ship_ApplyImpactSpin(o, &obj->x, &spin);
                    Snd_PlayAtPosition(&obj->x, 0x86);
                    return;
                }
            }
        }
    }
}
