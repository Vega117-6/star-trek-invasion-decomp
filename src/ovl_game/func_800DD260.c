#include "common.h"
/** EnergyBarrier_Update @ 0x800DD260 (GAME.OVL) [confirmed]
 * With both ships alive (+0xc and no 0x40000000 in +0xfc) makes 6 trails flicker between hardpoints 3..6 (plus 2
 * midpoints) of ship A and B, 15 points with random offset rsin>>2, trail i follows point 5-i of the other ship;
 * if the barrier is on (+0x56) and player 80115ed4 is in box 15000 and the angle between the two extremes
 * exceeds about 142 degrees (dot < -0xcb2) calls Player_ApplyDamageTick(0); if one ship dies it marks the other
 * |=0x2000, Trail_Clear x6, Obj_Destroy and white flash 200.
 */

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;

typedef struct { s16 x, y, z; s16 pad[3]; } TrailPoint;

typedef struct Trail {
    u8 pad0[4];
    s32 unk4;
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[8];
    s32 scaleX;
    s32 scaleY;
    s32 unk24;
    u16 flags;
    s16 unk2A;
    s32 width;
    s32 length;
    TrailPoint pts[15];
} Trail;

typedef struct Node {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[7];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xFC - 0x20];
    s32 flags;
    s32 flags2;
    u8 pad104[8];
    MATRIX mat;
} Node;

typedef struct Barrier {
    u8 pad0[2];
    s16 enabled;
    Node *a;
    Node *b;
    Trail *trails[6];
    s16 flashIdx;
    s16 flashDir;
} Barrier;

typedef struct Obj {
    u8 pad0[0x48];
    void (*update)(struct Obj *);
    u8 pad4C[8];
    Barrier barrier;
} Obj;

typedef struct Ship {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} Ship;

extern s32 g_RandomSeed;
extern s32 D_8005699C;
extern Ship *g_PlayerShips;

void Trail_Clear(Trail *);
void Obj_Destroy(Obj *);
void Fx_AddScreenFlash(s32, s32, s32);
void Ship_GetHardpointLocalPosUnscaled(Node *, s32, VECTOR *, s32);
s32 Gfx_ScaleColor(s32, s32);
void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
s32 rsin(s32);
s32 Math_RandRange(s32, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
void Player_ApplyDamageTick(s32);

#define RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void EnergyBarrier_Update(Obj *obj) {
    VECTOR mid;
    VECTOR p1;
    VECTOR p2;
    VECTOR step;
    VECTOR cur;
    VECTOR hp[6];
    VECTOR d;
    VECTOR d1;
    VECTOR d2;
    s32 i;
    s32 j;
    s32 ang;
    s32 r;
    s32 color;
    s32 dead;
    s32 hit;
    s32 inRange;
    s32 v;
    s32 dot;
    s32 dist;
    Barrier *b;
    Trail *t;
    TrailPoint *pt;

    b = &obj->barrier;
    hit = 0;
    inRange = 1;
    if (obj->barrier.a->alive == 0 || obj->barrier.b->alive == 0 ||
        (obj->barrier.a->flags2 & 0x40000000) || (obj->barrier.b->flags2 & 0x40000000)) {
        if (((b->a->flags & 0x40000000) || b->a->alive == 0) && b->b->alive != 0) {
            b->b->flags |= 0x2000;
        } else if (b->a->alive != 0 && ((b->b->flags & 0x40000000) || b->b->alive == 0)) {
            b->a->flags |= 0x2000;
        }
        for (i = 0; i < 6; i++) {
            Trail_Clear(b->trails[i]);
        }
        Obj_Destroy(obj);
        Fx_AddScreenFlash(200, 200, 200);
        return;
    }

    if (b->a->x < b->b->x) {
        if (b->a->x - g_PlayerShips->x > 15000) { inRange = 0; j = 0; }
        v = g_PlayerShips->x - b->b->x;
    } else {
        if (b->b->x - g_PlayerShips->x > 15000) { inRange = 0; j = 0; }
        v = g_PlayerShips->x - b->a->x;
    }
    if (v > 15000) { inRange = 0; j = 0; }
    if (inRange) {
        if (b->a->y < b->b->y) {
            if (b->a->y - g_PlayerShips->y > 15000) { inRange = 0; j = 0; }
            v = g_PlayerShips->y - b->b->y;
        } else {
            if (b->b->y - g_PlayerShips->y > 15000) { inRange = 0; j = 0; }
            v = g_PlayerShips->y - b->a->y;
        }
        if (v > 15000) { inRange = 0; j = 0; }
        if (inRange) {
            if (b->a->z < b->b->z) {
                if (b->a->z - g_PlayerShips->z > 15000) { inRange = 0; j = 0; }
                v = g_PlayerShips->z - b->b->z;
            } else {
                if (b->b->z - g_PlayerShips->z > 15000) { inRange = 0; j = 0; }
                v = g_PlayerShips->z - b->a->z;
            }
            if (v > 15000) { inRange = 0; j = 0; }
        }
    }

    Ship_GetHardpointLocalPosUnscaled(b->a, 3, &hp[0], 1);
    Ship_GetHardpointLocalPosUnscaled(b->a, 4, &hp[2], 1);
    Ship_GetHardpointLocalPosUnscaled(b->a, 5, &hp[3], 1);
    Ship_GetHardpointLocalPosUnscaled(b->a, 6, &hp[5], 1);
    hp[1].vx = (hp[0].vx + hp[2].vx) >> 1;
    hp[1].vy = (hp[0].vy + hp[2].vy) >> 1;
    hp[1].vz = (hp[0].vz + hp[2].vz) >> 1;
    hp[4].vx = (hp[3].vx + hp[5].vx) >> 1;
    hp[4].vy = (hp[3].vy + hp[5].vy) >> 1;
    hp[4].vz = (hp[3].vz + hp[5].vz) >> 1;

    for (i = 0; i < 6; i++) {
        color = Gfx_ScaleColor(0x3E20A020, RAND() & 0xFFF);
        t = b->trails[i];
        t->scaleX = color;
        t->scaleY = color;
    }

    if (b->flashIdx >= 0) {
        b->trails[b->flashIdx]->scaleY = 0x3EFFFFFF;
        b->flashIdx += b->flashDir;
        if ((u16)b->flashIdx >= 6) {
            b->flashIdx = -1;
        }
    } else if ((RAND() & 0x7FFFFFFF) % 15 == 0) {
        if (RAND() & 1) {
            b->flashIdx = 0;
            b->flashDir = 1;
        } else {
            b->flashIdx = 5;
            b->flashDir = -1;
        }
    }

    for (i = 0; i < 6; i++) {
        b->trails[i]->flags = b->enabled | 0x30;
        if (b->enabled) {
            ApplyMatrixLV(&b->a->mat, &hp[i], &p1);
            p1.vx += b->a->x;
            p1.vy += b->a->y;
            p1.vz += b->a->z;
            ApplyMatrixLV(&b->b->mat, &hp[5 - i], &p2);
            p2.vx += b->b->x;
            p2.vy += b->b->y;
            p2.vz += b->b->z;
            mid.vx = (p1.vx + p2.vx) >> 1;
            mid.vy = (p1.vy + p2.vy) >> 1;
            mid.vz = (p1.vz + p2.vz) >> 1;
            p1.vx -= mid.vx;
            p1.vy -= mid.vy;
            p1.vz -= mid.vz;
            p2.vx -= mid.vx;
            p2.vy -= mid.vy;
            p2.vz -= mid.vz;
            step.vx = (p2.vx - p1.vx) / 14;
            step.vy = (p2.vy - p1.vy) / 14;
            step.vz = (p2.vz - p1.vz) / 14;
            b->trails[i]->x = mid.vx;
            b->trails[i]->y = mid.vy;
            b->trails[i]->z = mid.vz;
            cur.vx = p1.vx;
            cur.vy = p1.vy;
            cur.vz = p1.vz;
            pt = b->trails[i]->pts;
            for (j = 0, ang = 0; j < 15; j++, ang += 0x92) {
                r = rsin(ang) >> 2;
                pt->x = cur.vx + Math_RandRange(-r, r);
                pt->y = cur.vy + Math_RandRange(-r, r);
                pt->z = cur.vz + Math_RandRange(-r, r);
                pt++;
                cur.vx += step.vx;
                cur.vy += step.vy;
                cur.vz += step.vz;
            }
            if (!hit) if (inRange) {
                d.vx = g_PlayerShips->x - mid.vx;
                d.vy = g_PlayerShips->y - mid.vy;
                d.vz = g_PlayerShips->z - mid.vz;
                d1.vx = (d.vx - p1.vx) >> 6;
                d1.vy = (d.vy - p1.vy) >> 6;
                d1.vz = (d.vz - p1.vz) >> 6;
                d2.vx = (d.vx - p2.vx) >> 6;
                d2.vy = (d.vy - p2.vy) >> 6;
                d2.vz = (d.vz - p2.vz) >> 6;
                dot = d1.vx * d2.vx + d1.vy * d2.vy + d1.vz * d2.vz;
                if (dot < 0) {
                    dist = Math_ApproxDistance3(d1.vx, d1.vy, d1.vz);
                    if ((dot << 12) / (dist * Math_ApproxDistance3(d2.vx, d2.vy, d2.vz)) < -3250) {
                        hit = 1;
                    }
                }
            }
        }
    }

    if (hit) {
        Player_ApplyDamageTick(0);
        if (D_8005699C < 0x80) {
            Fx_AddScreenFlash(0, 0x10, 0);
        }
    }
}
