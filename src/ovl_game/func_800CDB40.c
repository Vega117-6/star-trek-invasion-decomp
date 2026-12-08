#include "common.h"
/** BorgTube_CollideNodeWithProjectiles @ 0x800CDB40 (GAME.OVL) [confirmed]
 * For tube node param_3: sphere with minimum radius 0x708 (+200 if box), scans the projectile list (link +0x68,
 * skips those with owner +0x100&0x2000) and list 2 objects (link +0x138); a hit projectile is pushed back with
 * SparkBurst + ImpactFlash + Proj_Kill, a list 2 object receives callback +0x50 and +0x58=-1.
 */

typedef struct Body {
    u8 pad00[0xC];
    s8 hasProj;
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0x10C - 0x20];
    u8 matrix[0x54];
    u8 pad160[0x160 - 0x160];
    s16 typeIndex;
} Body;

typedef struct Ent {
    u8 pad00[0x100];
    u32 flags;
} Ent;

typedef struct Owner {
    u8 pad00[0x1C];
    Body *body;
} Owner;

typedef struct Proj {
    u8 active;
    u8 type;
    u8 pad02[0xA];
    Owner *owner;
    Ent *ent;
    u8 pad14[0x2C - 0x14];
    s32 pos[3];
    u8 pad38[0x44 - 0x38];
    s32 prev[3];
    u8 pad50[0x68 - 0x50];
    struct Proj *next;
} Proj;

typedef struct Target {
    u8 pad00[0x14];
    s32 pos[3];
    s32 vec[3];
    u8 pad2C[0x50 - 0x2C];
    void (*onHit)(struct Target *);
    u8 pad54[4];
    s32 state;
    u8 pad5C[0x138 - 0x5C];
    struct Target *next;
} Target;

typedef struct Node {
    u8 pad00[8];
    s32 vec[3];
    s32 pad14;
    s16 rot[3];
    u8 pad1E[0x2C - 0x1E];
    s16 *data;
} Node;

typedef struct Elem {
    u16 flags;
    u8 link;
    u8 pad03[0x1C - 3];
} Elem;

typedef struct Link {
    u8 pad00[4];
    s32 v[3];
    u8 pad10[0x38 - 0x10];
} Link;

typedef struct Tube {
    Body *body;
    Link *links;
    u8 pad08[4];
    Elem *elems;
} Tube;

typedef struct Global {
    u8 pad00[0x59C];
    u8 matrix[1];
} Global;

typedef struct FlashEntry {
    u8 pad00[4];
    s32 a;
    s32 b;
    s32 pad0C;
} FlashEntry;

extern Global *D_80117144;
extern Node *D_8005C9C8[];
extern s32 D_8011D880[];
extern u8 D_80059870[];
extern FlashEntry *D_80116B5C;

Target *Obj_GetListHead(s32 type);
void Math_EulerToMatrix(void *m, s32 x, s32 y, s32 z);
void ApplyMatrixLV(void *m, void *in, void *out);
void BorgTube_GetNodeBoundingSphere(Body *body, s32 *pos, s16 *data, s32 *vec, s32 *radius, s32 *center);
s32 BorgTube_TestSegmentVsNode(s32 *a, s32 *b, s32 *c, s32 radius, s16 *data, s32 *vec, s32 *shifted, Tube *tube);
void Fx_SpawnSparkBurst(s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Fx_SpawnImpactFlash(s32 *pos, s32 *dir, s32 a, s32 b, s32 c, s32 d);
void Proj_Kill(Proj *p);

void BorgTube_CollideNodeWithProjectiles(Tube *tube, Proj *list, s32 nodeIndex) {
    Target *target;
    Body *body;
    Node *node;
    s16 *data;
    s32 *vec;
    s32 *pos;
    s32 *sp;
    Proj *p;
    s32 *tab;
    s32 center[3];
    s32 start[3];
    s32 knock[3];
    s32 shifted[3];
    s32 radius;
    s32 scale;
    FlashEntry *fl;

    target = Obj_GetListHead(2);
    if (list == 0) {
        if (target == 0) {
            return;
        }
    }
    body = tube->body;
    node = (Node *)((u8 *)D_8005C9C8[body->typeIndex * 25] + nodeIndex * 48);
    Math_EulerToMatrix(D_80117144->matrix, node->rot[0], node->rot[1], node->rot[2]);
    if (tube->elems[nodeIndex].flags & 0x10) {
        Link *link = (Link *)((u8 *)tube->links + tube->elems[nodeIndex].link * 56);
        shifted[0] = link->v[0];
        shifted[1] = link->v[1];
        shifted[2] = link->v[2];
        ApplyMatrixLV(D_80117144->matrix, shifted, shifted);
        ApplyMatrixLV(&body->matrix, shifted, shifted);
    } else {
        shifted[0] = 0;
        shifted[1] = 0;
        shifted[2] = 0;
    }
    data = node->data;
    Math_EulerToMatrix(D_80117144->matrix, node->rot[0], node->rot[1], node->rot[2]);
    start[0] = body->pos[0];
    start[1] = body->pos[1];
    start[2] = body->pos[2];
    pos = start;
    vec = node->vec;
    BorgTube_GetNodeBoundingSphere(body, pos, data, vec, &radius, center);
    if (radius < 0x708) {
        radius = 0x708;
    }
    if (data[0] != 0) {
        radius += 0xC8;
    }
    shifted[0] >>= body->shift;
    shifted[1] >>= body->shift;
    shifted[2] >>= body->shift;
    for (p = list; p != 0 && body->hasProj != 0; p = p->next) {
        {
            {
                if (p->active != 0 && (p->ent->flags & 0x2000) == 0 &&
                    (p->owner == 0 || p->owner->body != body)) {
                    start[0] = p->pos[0] - p->prev[0];
                    start[1] = p->pos[1] - p->prev[1];
                    start[2] = p->pos[2] - p->prev[2];
                    sp = p->pos;
                    if (BorgTube_TestSegmentVsNode(sp, center, pos, radius, data, vec, shifted, tube)) {
                        scale = 10 << body->shift;
                        knock[0] = (D_8011D880[0] * scale) >> 12;
                        knock[1] = (D_8011D880[1] * scale) >> 12;
                        knock[2] = (D_8011D880[2] * scale) >> 12;
                        ApplyMatrixLV(D_80059870, knock, knock);
                        p->pos[0] += knock[0];
                        p->pos[1] += knock[1];
                        p->pos[2] += knock[2];
                        Fx_SpawnSparkBurst(sp, 0x14, 0, 0xFFFF, 0xF);
                        fl = D_80116B5C;
                        start[2] = 0;
                        start[1] = 0;
                        start[0] = 0;
                        Fx_SpawnImpactFlash(sp, pos, fl[p->type].a, fl[p->type].b, 1, 0x14);
                        Proj_Kill(p);
                    }
                }
            }
        }
    }
    if (target != 0) {
        do {
            if (BorgTube_TestSegmentVsNode(target->pos, center, target->vec, radius, data, vec, shifted, tube)) {
                target->onHit(target);
                target->state = -1;
            }
            target = target->next;
        } while (target != 0);
    }
}
