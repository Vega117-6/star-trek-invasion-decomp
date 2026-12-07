/** Borg_CollidePlayerShip @ 0x800CF1D8 (GAME.OVL) [confirmed]
 * For 14 probe points and nearby nodes calls 800cea70, accumulates contacts (80117144+0x1a0, normals +0x1a4,
 * points +0x284, weights +0x364), jet spark 800ae58c, reflects the velocity (Math_ReflectVector) and reduces the
 * ship's 0x2c; for tube 8011de08 node 0 with +0x5d8 pushes back beyond local z -4000; called by
 * Borg_UpdateLevel.
 */
#include "common.h"

typedef struct { s32 x, y, z, pad; } VECTOR;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;

typedef struct {
    u8 pad0[0xD];
    s8 level;
    u8 padE[0xFE];
    MATRIX mat;
    u8 pad12C[0x34];
    s16 type;
} Obj;

typedef struct {
    u8 pad0[0x18];
    s16 rx, ry, rz;
    u8 pad1E[0x12];
} TubeNode;

typedef struct {
    s32 flags;
    u8 pad4[0x14];
    TubeNode *nodes;
    u8 pad1C[0x48];
} ShipClass;

typedef struct {
    u16 flags;
    u8 idx;
    u8 pad3[0x19];
} TubeSeg;

typedef struct {
    s32 pad0;
    s32 x, y, z;
    u8 pad10[0x28];
} TubeDoor;

typedef struct {
    Obj *obj;
    TubeDoor *doors;
    void *unk8;
    TubeSeg *segs;
    u8 pad10[0x4A];
    s16 unk5A;
} BorgTube;

typedef struct {
    u8 pad0[0x2C];
    s32 speed;
} ShipStats;

typedef struct {
    ShipStats *stats;
    u8 pad4[0x10];
    s32 pos[3];
    s32 prev[3];
    s32 vel[3];
    u8 pad38[0xD4];
    MATRIX mat;
} PlayerShip;

typedef struct {
    u8 pad0[0x14];
    s32 pos[3];
} CamObj;

typedef struct {
    s32 pad0;
    CamObj *obj;
} Camera;

typedef struct {
    u8 pad0[0x54];
    s32 nodes[20];
    s32 nodeCount;
    u8 padA8[0xF8];
    s32 hitCount;
    VECTOR normals[14];
    VECTOR points[14];
    s32 weights[14];
    u8 pad39C[0x38];
    VECTOR dirs[14];
    VECTOR probes[14];
    u8 pad594[8];
    MATRIX mat;
    u8 pad5BC[0x1C];
    s32 unk5D8;
} BorgState;

void ApplyMatrixLV(MATRIX *m, void *a, void *b);
void Borg_ComputePlayerProbePoints(void);
void BorgTube_CollectNearbyNodes(BorgTube *t, s32 *nodes, s32 *count, s32 flag);
s32 BorgTube_CollideSegmentWithNode(Obj *o, TubeNode *n, VECTOR *probe, s32 *cam, VECTOR *off);
void Borg_PlayerImpactFeedback(void);
void Fx_SpawnSparkJet(void *pos, VECTOR *dir, s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
void Math_EulerToMatrix(MATRIX *m, s32 x, s32 y, s32 z);
void Math_NormalizeVector(VECTOR *a, VECTOR *b);
void Math_ReflectVector(VECTOR *a, VECTOR *b, VECTOR *c);
void Model_WorldToNode(BorgTube *t, void *buf, s32 a, void *in, VECTOR *out);

extern Camera *g_CurrentCamera;
extern s16 D_8005BEA0;
extern s16 D_8005BEB4;
extern ShipClass D_8005C9B0[];
extern PlayerShip *g_PlayerShips;
extern BorgState *D_80117144;
extern s32 D_8011877C;
extern VECTOR D_8011D7B8;
extern VECTOR D_8011D880;
extern VECTOR D_8011DDF8;
extern BorgTube D_8011DE08;

void Borg_CollidePlayerShip(BorgTube *tube) {
    VECTOR off;
    VECTOR d;
    VECTOR w;
    VECTOR n;
    VECTOR v;
    VECTOR r;
    VECTOR s;
    s32 buf[30];
    Obj *obj;
    ShipClass *cls;
    VECTOR *probe;
    TubeNode *node;
    TubeSeg *seg;
    TubeDoor *door;
    PlayerShip *ship;
    s32 i, k, dist, sum, d2, f, z;

    if (tube->unk5A == -1) {
        return;
    }
    obj = tube->obj;
    cls = &D_8005C9B0[obj->type];
    Borg_ComputePlayerProbePoints();
    BorgTube_CollectNearbyNodes(tube, D_80117144->nodes, &D_80117144->nodeCount, 1);
    probe = D_80117144->probes;
    D_80117144->hitCount = 0;
    for (k = 0; k < 14; k++, probe++) {
        for (i = 0; i < D_80117144->nodeCount; i++) {
            node = &cls->nodes[D_80117144->nodes[i]];
            Math_EulerToMatrix(&D_80117144->mat, node->rx, node->ry, node->rz);
            if (tube == &D_8011DE08 && D_80117144->nodes[i] == 0 && D_80117144->unk5D8 != 0) if (k == 0) {
                n.x = g_PlayerShips->pos[0] - g_PlayerShips->prev[0];
                n.y = g_PlayerShips->pos[1] - g_PlayerShips->prev[1];
                n.z = g_PlayerShips->pos[2] - g_PlayerShips->prev[2];
                if (n.x != 0 || n.y != 0 || n.z != 0) {
                    Math_NormalizeVector(&n, &n);
                    n.x = g_PlayerShips->pos[0] + (n.x * 7000 >> 12);
                    n.y = g_PlayerShips->pos[1] + (n.y * 7000 >> 12);
                    n.z = g_PlayerShips->pos[2] + (n.z * 7000 >> 12);
                    Model_WorldToNode(&D_8011DE08, buf, 0, &n, &v);
                    Model_WorldToNode(&D_8011DE08, buf, 0, g_PlayerShips->pos, &w);
                    dist = v.z;
                    if (dist < -4000) {
                        D_80117144->normals[D_80117144->hitCount].x = 0;
                        D_80117144->normals[D_80117144->hitCount].y = 0;
                        D_80117144->normals[D_80117144->hitCount].z = 0x1000;
                        z = __builtin_abs(dist + 4000);
                        ApplyMatrixLV(&D_80117144->mat, &D_80117144->normals[D_80117144->hitCount],
                                      &D_80117144->normals[D_80117144->hitCount]);
                        ApplyMatrixLV(&tube->obj->mat, &D_80117144->normals[D_80117144->hitCount],
                                      &D_80117144->normals[D_80117144->hitCount]);
                        d.x = g_PlayerShips->pos[0] + (g_PlayerShips->pos[0] - g_PlayerShips->prev[0]) * 2;
                        d.y = g_PlayerShips->pos[1] + (g_PlayerShips->pos[1] - g_PlayerShips->prev[1]) * 2;
                        d.z = g_PlayerShips->pos[2] + (g_PlayerShips->pos[2] - g_PlayerShips->prev[2]) * 2;
                        D_80117144->points[D_80117144->hitCount].x = d.x * 2;
                        D_80117144->points[D_80117144->hitCount].y = d.y * 2;
                        D_80117144->points[D_80117144->hitCount].z = d.z * 2;
                        D_80117144->weights[D_80117144->hitCount] = z * 4;
                        D_80117144->hitCount++;
                        d.x = g_PlayerShips->pos[0] - D_8011DDF8.x;
                        d.y = g_PlayerShips->pos[1] - D_8011DDF8.y;
                        d.z = g_PlayerShips->pos[2] - D_8011DDF8.z;
                        dist = Math_ApproxDistance3(d.x, d.y, d.z) * 8;
                        Math_NormalizeVector(&d, &d);
                        Fx_SpawnSparkJet(g_PlayerShips->pos, &d, 5, dist, 0xCCCC, 7, dist);
                        Borg_PlayerImpactFeedback();
                        g_PlayerShips->pos[0] = g_PlayerShips->prev[0];
                        g_PlayerShips->pos[1] = g_PlayerShips->prev[1];
                        g_PlayerShips->pos[2] = g_PlayerShips->prev[2];
                    }
                }
            }
            if (tube->segs[D_80117144->nodes[i]].flags & 0x10) {
                door = &tube->doors[tube->segs[D_80117144->nodes[i]].idx];
                off.x = door->x;
                off.y = door->y;
                off.z = door->z;
                ApplyMatrixLV(&D_80117144->mat, &off, &off);
                ApplyMatrixLV(&obj->mat, &off, &off);
                off.x >>= obj->level;
                off.y >>= obj->level;
                off.z >>= obj->level;
            } else {
                off.x = 0;
                off.y = 0;
                off.z = 0;
            }
            if (BorgTube_CollideSegmentWithNode(obj, node, probe, g_CurrentCamera->obj->pos, &off)) {
                D_80117144->normals[D_80117144->hitCount].x = D_8011D880.x;
                D_80117144->normals[D_80117144->hitCount].y = D_8011D880.y;
                D_80117144->normals[D_80117144->hitCount].z = D_8011D880.z;
                D_80117144->points[D_80117144->hitCount].x = D_8011D7B8.x;
                D_80117144->points[D_80117144->hitCount].y = D_8011D7B8.y;
                D_80117144->points[D_80117144->hitCount].z = D_8011D7B8.z;
                D_80117144->weights[D_80117144->hitCount] = 0xE64;
                D_80117144->hitCount++;
                ApplyMatrixLV(&g_PlayerShips->mat, &D_80117144->dirs[k], &s);
                s.x = g_PlayerShips->pos[0] + (s.x * 700 >> 12);
                s.y = g_PlayerShips->pos[1] + (s.y * 700 >> 12);
                s.z = g_PlayerShips->pos[2] + (s.z * 700 >> 12);
                d.x = g_PlayerShips->pos[0] - D_8011DDF8.x;
                d.y = g_PlayerShips->pos[1] - D_8011DDF8.y;
                d.z = g_PlayerShips->pos[2] - D_8011DDF8.z;
                dist = Math_ApproxDistance3(d.x, d.y, d.z);
                Math_NormalizeVector(&d, &d);
                Fx_SpawnSparkJet(&s, &d, 5, dist, 0xCCCC, 7, dist);
                i = D_80117144->nodeCount + 1;
            }
        }
    }

    if (D_80117144->hitCount != 0) {
        Borg_PlayerImpactFeedback();
        v.x = g_CurrentCamera->obj->pos[0];
        v.y = g_CurrentCamera->obj->pos[1];
        v.z = g_CurrentCamera->obj->pos[2];
        w.x = w.y = w.z = 0;
        n.x = n.y = n.z = 0;
        sum = 0;
        for (i = 0; i < D_80117144->hitCount; i++) {
            w.x += D_80117144->normals[i].x;
            w.y += D_80117144->normals[i].y;
            w.z += D_80117144->normals[i].z;
            n.x += D_80117144->points[i].x;
            n.y += D_80117144->points[i].y;
            n.z += D_80117144->points[i].z;
            sum += D_80117144->weights[i];
        }
        w.x /= D_80117144->hitCount;
        w.y /= D_80117144->hitCount;
        w.z /= D_80117144->hitCount;
        n.x /= D_80117144->hitCount;
        n.y /= D_80117144->hitCount;
        n.z /= D_80117144->hitCount;
        sum /= D_80117144->hitCount;
        d.x = g_PlayerShips->pos[0] - g_PlayerShips->prev[0];
        d.y = g_PlayerShips->pos[1] - g_PlayerShips->prev[1];
        d.z = g_PlayerShips->pos[2] - g_PlayerShips->prev[2];
        if (d.x == 0 && d.y == 0 && d.z == 0) {
            r.x = w.x;
            r.y = w.y;
            r.z = w.z;
        } else {
            Math_NormalizeVector(&d, &d);
            Math_ReflectVector(&d, &w, &r);
        }
        v.x = n.x - v.x;
        v.y = n.y - v.y;
        v.z = n.z - v.z;
        d.x = g_PlayerShips->pos[0] - D_8011DDF8.x;
        d.y = g_PlayerShips->pos[1] - D_8011DDF8.y;
        d.z = g_PlayerShips->pos[2] - D_8011DDF8.z;
        dist = Math_ApproxDistance3(d.x, d.y, d.z);
        d.x = g_PlayerShips->pos[0] - n.x;
        d.y = g_PlayerShips->pos[1] - n.y;
        d.z = g_PlayerShips->pos[2] - n.z;
        d2 = Math_ApproxDistance3(d.x, d.y, d.z);
        if (d2 < 0xDAC) {
            if (dist == 0) {
                dist = 1;
            }
            f = dist * (d2 >> 3) * 7 >> 5;
            if (D_8011877C < f) {
                f = D_8011877C;
            }
        } else {
            if (dist == 0) {
                dist = 1;
            }
            f = dist * (d2 >> 3) >> 5;
            if (D_8011877C < f) {
                f = D_8011877C;
            }
        }
        g_PlayerShips->vel[0] += w.x * f >> 12;
        g_PlayerShips->vel[1] += w.y * f >> 12;
        g_PlayerShips->vel[2] += w.z * f >> 12;
        g_PlayerShips->vel[0] += r.x * f >> 12;
        g_PlayerShips->vel[1] += r.y * f >> 12;
        *(volatile s32 *)&g_PlayerShips->vel[2] += r.z * f >> 12;
        ship = *(PlayerShip *volatile *)&g_PlayerShips;
        ship->stats->speed -= sum << 8;
        if (ship->stats->speed >> 8 < 350) {
            ship->stats->speed = 0;
        }
        D_8005BEA0 = 0;
        D_8005BEB4 = 0;
    }
    D_8011DDF8.x = g_PlayerShips->pos[0];
    D_8011DDF8.y = g_PlayerShips->pos[1];
    D_8011DDF8.z = g_PlayerShips->pos[2];
}
