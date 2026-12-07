/** BorgTube_CollectNearbyNodes @ 0x800D5B54 (GAME.OVL) [confirmed]
 * Depth-first visit from node tube+0x5a up to param_4: neighbors in bytes node+2.. (count from flags 1/2/4),
 * nodes with flag 8 (door) are skipped if the door is closed (flag 1), opens the entry tube's doors with
 * OpenDoor.
 */
#include "common.h"

typedef struct Ship {
    u8 pad0[0xD];
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xEC];
    s32 mat[8];
    u8 pad3[0x160 - 0x10C - 32];
    s16 model;
} Ship;

typedef struct NodeRec {
    u16 flags;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    s16 visited;
    u8 pad[0x14];
} NodeRec;

typedef struct Door {
    s32 flags;
    u8 pad[52];
} Door;

typedef struct BObj {
    Ship *ship;
    Door *doors;
    u8 pad0[4];
    NodeRec *nodes;
    u8 pad1[0x5A - 0x10];
    s16 start;
} BObj;

typedef struct Ctx {
    u8 pad[0xFC];
    s32 node[20];
    s32 depth[20];
    s32 count;
} Ctx;

typedef struct Pt {
    u8 pad[8];
    s32 p[3];
    u8 pad2[0x30 - 0x14];
} Pt;

typedef struct Rec {
    u8 pad[0x18];
    Pt *pts;
    u8 pad2[100 - 0x1C];
} Rec;

typedef struct Other {
    u8 pad[0x14];
    s32 pos[3];
} Other;

extern Ctx *D_80117144;
extern Rec D_8005C9B0[];
extern Other *g_PlayerShips;
extern BObj D_8011DE08;
extern NodeRec *D_8011DE14;
extern Door *D_8011DE0C;

void BorgTube_ClearVisitedNodes(BObj *o, s32 *a);
void BorgTube_PushVisitedNode(BObj *o, s32 *a, s32 *b, s32 node, s32 depth);
void ApplyTransposeMatrixLV(s32 *m, s32 *in, s32 *out);
s32 Math_ApproxDistance3(s32 a, s32 b, s32 c);
void BorgTube_OpenDoor(Door *d);

void BorgTube_CollectNearbyNodes(BObj *obj, s32 *arg1, s32 *arg2, s32 maxDepth) {
    Ship *ship;
    Rec *rec;
    s32 start;
    s32 count;
    s32 node, depth;
    s32 next;
    s32 i, d1;
    s32 tmp[3];
    s32 out[3];
    u8 *nb;
    s32 nbIdx;
    Pt *pt;

    start = obj->start;
    BorgTube_ClearVisitedNodes(obj, arg2);
    D_80117144->node[0] = start;
    D_80117144->depth[0] = 0;
    D_80117144->count = 1;
    ship = obj->ship;
    count = 0;
    rec = &D_8005C9B0[ship->model];
    do {
        D_80117144->count--;
        node = D_80117144->node[D_80117144->count];
        depth = D_80117144->depth[D_80117144->count];
        BorgTube_PushVisitedNode(obj, arg1, arg2, node, depth);
        if (obj->nodes[node].flags & 1) {
            count = 1;
        } else if (obj->nodes[node].flags & 2) {
            count = 2;
        } else if (obj->nodes[node].flags & 4) {
            count = 3;
        } else if (obj->nodes[node].flags & 0x10) {
            count = i = 0;
        }
        if (obj->nodes[node].flags & 8) {
            BorgTube_PushVisitedNode(obj, arg1, arg2, obj->nodes[node].b4, depth);
        }
        next = -1;
        if (start == node) if (obj->nodes[node].flags & 8) {
            tmp[0] = g_PlayerShips->pos[0] - ship->pos[0];
            tmp[1] = g_PlayerShips->pos[1] - ship->pos[1];
            tmp[2] = g_PlayerShips->pos[2] - ship->pos[2];
            tmp[0] = tmp[0] >> ship->shift;
            tmp[1] = tmp[1] >> ship->shift;
            tmp[2] = tmp[2] >> ship->shift;
            ApplyTransposeMatrixLV(ship->mat, tmp, out);
            pt = &rec->pts[obj->nodes[node].b2];
            out[0] -= pt->p[0];
            out[1] -= pt->p[1];
            out[2] -= pt->p[2];
            out[0] = out[0] * (out[0] >> 1);
            out[1] = out[1] * (out[1] >> 1);
            out[2] = out[2] * (out[2] >> 1);
            d1 = Math_ApproxDistance3(out[0], out[1], out[2]);
            ApplyTransposeMatrixLV(ship->mat, tmp, out);
            pt = &rec->pts[obj->nodes[node].b3];
            out[0] -= pt->p[0];
            out[1] -= pt->p[1];
            out[2] -= pt->p[2];
            out[0] = out[0] * (out[0] >> 1);
            out[1] = out[1] * (out[1] >> 1);
            out[2] = out[2] * (out[2] >> 1);
            if (d1 < Math_ApproxDistance3(out[0], out[1], out[2])) {
                next = obj->nodes[node].b2;
            } else {
                next = obj->nodes[node].b3;
            }
        }
        nb = &obj->nodes[node].b2;
        for (i = 0; i < count; nb++) {
                nbIdx = *nb;
                if (obj->nodes[nbIdx].visited == 0) {
                    if (depth < maxDepth) {
                        if (obj->nodes[node].flags & 8) {
                            if (obj->doors[obj->nodes[obj->nodes[node].b4].b2].flags & 1) {
                                if (nbIdx != next) {
                                    goto door;
                                }
                            }
                        }
                        D_80117144->node[D_80117144->count] = nbIdx;
                        if (obj->nodes[node].flags & 0x20) {
                            D_80117144->depth[D_80117144->count] = depth;
                        } else {
                            D_80117144->depth[D_80117144->count] = depth + 1;
                        }
                        D_80117144->count++;
                    door:
                        if (obj == &D_8011DE08) {
                            if (D_8011DE14[node].flags & 8) {
                                BorgTube_OpenDoor(&D_8011DE0C[D_8011DE14[D_8011DE14[node].b4].b2]);
                            }
                        }
                    }
                }
                do { i++; } while (0);
        }
    } while (D_80117144->count > 0);
}
