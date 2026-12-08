#include "common.h"
/** Collision_ObjectVsShips @ 0x800B6DD4 (GAME.OVL) [confirmed]
 * List 3 object against ships with flag +0xFC&4: if the ship lacks 0x100000, sphere test (max(+0xF8,0x9C4)) with
 * push pos+0x2C += dir*8 and Ship_ApplyImpactSpin; otherwise Collision_SegmentVsShip and bounce with
 * Math_ReflectVector and Collision_StartKnockback; in both cases sound 0x86 and return 1.
 */

typedef struct Quad {
    s32 a, b, c, d;
} Quad;

typedef struct Obj {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[7];
    s32 pos[3];
    s32 prev[3];
    s32 vel[3];
    u8 pad2[0xC0];
    s32 radius;
    u32 flags;
    u8 pad3[0x30];
    struct Obj *next;
} Obj;

extern Quad D_8011D880;

extern Obj *Obj_GetListHead(s32 list);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern s32 Collision_SegmentVsShip(s32 *p0, s32 *p1, Obj *ship, s32 radius, s32 arg5);
extern s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
extern void Math_ReflectVector(s32 *v, s32 *n, s32 *out);
extern void Collision_StartKnockback(Obj *obj, s32 *dir, s32 power, s32 time);
extern void Ship_ApplyImpactSpin(Obj *ship, s32 *pos, s32 *spin);
extern void Snd_PlayAtPosition(s32 *pos, s32 id);

s32 Collision_ObjectVsShips(Obj *obj) {
    Obj *ship;
    s32 hasSegment;
    s32 *pos;
    s32 power;
    s32 dist;
    s32 ax, ay, az;
    s32 r;
    s32 rad;
    s32 dx, dy, dz;
    s32 dir[3];
    s32 spin[3];
    s32 seg[3];
    Quad normal;

    hasSegment = 0;
    ship = Obj_GetListHead(1);
    if (ship == 0) {
        return 0;
    }
    pos = obj->pos;
    do {
        if (ship != obj && ship->active != 0 && (ship->flags & 4)) {
            if (ship->flags & 0x100000) {
                if (!hasSegment) {
                    if (obj->pos[0] == obj->prev[0] && obj->pos[1] == obj->prev[1] && obj->pos[2] == obj->prev[2]) {
                        seg[0] = 0;
                        seg[1] = obj->pos[1] - obj->prev[1];
                        seg[2] = obj->pos[2] - obj->prev[2];
                        Math_NormalizeVector(seg, seg);
                        seg[0] = obj->pos[0] - ((seg[0] * 1000) >> 12);
                        seg[1] = obj->pos[1] - ((seg[1] * 1000) >> 12);
                        seg[2] = obj->pos[2] - ((seg[2] * 1000) >> 12);
                    } else {
                        seg[0] = obj->prev[0];
                        seg[1] = obj->prev[1];
                        seg[2] = obj->prev[2];
                    }
                    hasSegment = 1;
                }
                if (!Collision_SegmentVsShip(pos, seg, ship, obj->radius, 1)) {
                    goto next;
                }
                dir[0] = obj->pos[0] - obj->prev[0];
                dir[1] = obj->pos[1] - obj->prev[1];
                dir[2] = obj->pos[2] - obj->prev[2];
                dist = Math_ApproxDistance3(dir[0], dir[1], dir[2]);
                normal = D_8011D880;
                power = dist >> 2;
                Math_ReflectVector(dir, (s32 *)&normal, dir);
                Math_NormalizeVector(dir, dir);
                do { Collision_StartKnockback(obj, dir, power, 0x12C); } while (0);
                goto hit;
            }
            dir[0] = dx = obj->pos[0] - ship->pos[0];
            dir[1] = dy = obj->pos[1] - ship->pos[1];
            dir[2] = dz = obj->pos[2] - ship->pos[2];
            do { r = 0x9C4; } while (0);
            rad = ship->radius;
            ax = __builtin_abs(dx);
            ay = __builtin_abs(dy);
            az = __builtin_abs(dz);
            do { if (r < rad) {
                r = rad;
            } } while (0);
            if (Math_ApproxDistance3(ax, ay, az) < r) {
                Math_NormalizeVector(dir, dir);
                obj->vel[0] += dir[0] << 3;
                obj->vel[1] += dir[1] << 3;
                obj->vel[2] += dir[2] << 3;
                spin[0] = (ship->pos[0] - ship->prev[0]) >> 1;
                spin[1] = (ship->pos[1] - ship->prev[1]) >> 1;
                spin[2] = (ship->pos[2] - ship->prev[2]) >> 1;
                Ship_ApplyImpactSpin(ship, pos, spin);
hit:
                Snd_PlayAtPosition(pos, 0x86);
                return 1;
            }
        }
next:
        ship = ship->next;
    } while (ship != 0);
    return 0;
}
