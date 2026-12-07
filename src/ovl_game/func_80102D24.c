/** BorgTube_UpdateSphere @ 0x80102D24 (GAME.OVL) [confirmed]
 * Update (+0x48) of the sphere: state machine on +0xb3 (0 init, 1 motion, 2 wait, 3 aim and fire
 * Ai_TryFireAtPlayer), UpdateElementNode, Mine_CheckPlayerProximity; threshold 0x9c41.
 */
#include "common.h"

typedef struct B8 { u8 b[8]; } B8;

typedef struct Node {
    s32 f0;
    u8 pad4[8];
    s32 base;
} Node;

typedef struct Elem {
    u8 pad0[0x58];
    s32 index;
} Elem;

typedef struct Sub {
    u8 pad0[0x2D];
    u8 step;
    u8 pad2E[6];
    s16 angle;
    s8 f36;
    s8 shots;
    u8 pad38[0x10];
    s8 f48;
    u8 f49;
    u8 pad4A;
    u8 f4B;
} Sub;

typedef struct Sphere {
    u8 pad0[0xE];
    u16 energy;
    u8 pad10[4];
    s32 pos[3];
    u8 pad20[0x34];
    Node *node;
    Elem *elem;
    u8 pad5C[0xC];
    u8 sub[0x22];
    s8 f8A;
    u8 pad8B[9];
    u8 speed;
    u8 maxSpeed;
    u8 pad96[6];
    s16 blend;
    s8 t;
    s8 f9F;
    s16 from[3];
    u8 padA6[2];
    s16 to[3];
    u8 padAE[2];
    u8 fB0;
    u8 fB1;
    u8 padB2;
    u8 state;
    u8 padB4[0x58];
    s16 mat[9];
} Sphere;

typedef struct Player {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad20[0xEC];
    s16 mat[9];
} Player;

extern B8 D_8006CF30;
extern Player *D_80115ED4;
extern s32 D_8005695C;

s32 Math_ApproxDistance3();
void BorgTube_UpdateElementNode();
void BorgTube_InitSphereMotion();
void BorgTube_AlwaysFalse();
void BorgTube_TryFireAtPlayer();
void BorgTube_DetonateSphereNearPlayer();
void Vec3_Sub();
void Math_NormalizeVector();
void Math_LookAtMatrix();
void Math_RotateMatrixX();

void BorgTube_UpdateSphere(Sphere *o) {
    s32 v18[3];
    s32 v28[3];
    B8 v38;
    s32 v40[8];
    Node *node;
    Elem *elem;
    Sub *sub;
    Sub *sub2;
    s32 target;
    s32 dist;
    u8 state;
    s32 seed;
    s32 r;
    s16 bl;

    v38 = D_8006CF30;
    sub = (Sub *)o->sub;
    sub2 = (Sub *)o->sub;
    node = o->node;
    elem = o->elem;
    BorgTube_UpdateElementNode(o, elem, node->f0);
    target = node->base + elem->index * 28;
    dist = Math_ApproxDistance3(o->pos[0] - D_80115ED4->pos[0],
                                o->pos[1] - D_80115ED4->pos[1],
                                o->pos[2] - D_80115ED4->pos[2]);
    state = o->state;

    switch (state) {
    case 0:
        BorgTube_InitSphereMotion(o, sub, elem, target, 1);
        break;
    case 1:
        if (o->f8A == 0) {
            o->state = state + 1;
        } else {
            if (o->speed < o->maxSpeed) {
                o->speed++;
            }
            o->energy += o->speed;
            if (dist <= 0x9C40 && o->fB1 == 0) {
                o->state = 3;
            }
            if (o->fB1 != 0) {
                sub->f49--;
            }
            BorgTube_AlwaysFalse(o, sub2, node, target);
            r = D_8005695C;
            seed = (-r >> 3) ^ (r << 5);
            D_8005695C = seed;
            if ((seed & 0x3FF) == 0) {
                sub->f4B++;
            }
        }
        break;
    case 2:
        if (o->speed != 0) {
            o->speed--;
        } else if (dist <= 0x9C40) {
            o->state = 3;
        } else {
            r = D_8005695C;
            seed = (-r >> 3) ^ (r << 5);
            D_8005695C = seed;
            if ((seed & 0xF) == 0) {
                o->state = 1;
            }
        }
        break;
    case 3:
        if (o->speed != 0) {
            o->speed--;
        }
        if (o->blend == 0) {
            o->blend = 1;
            o->from[0] = o->mat[2];
            o->from[1] = o->mat[5];
            o->from[2] = o->mat[8];
            o->to[0] = -o->mat[1];
            o->to[1] = -o->mat[4];
            o->to[2] = -o->mat[7];
        }
        Vec3_Sub(v28, D_80115ED4->pos, o->pos);
        Math_NormalizeVector(v28, v28);
        v18[0] = -D_80115ED4->mat[1];
        v18[1] = -D_80115ED4->mat[4];
        v18[2] = -D_80115ED4->mat[7];
        if (o->t < 0x40) {
            v28[0] = o->from[0] + (((v28[0] - o->from[0]) * o->t) >> 6);
            v28[1] = o->from[1] + (((v28[1] - o->from[1]) * o->t) >> 6);
            v28[2] = o->from[2] + (((v28[2] - o->from[2]) * o->t) >> 6);
            v18[0] = o->to[0] + (((v18[0] - o->to[0]) * o->t) >> 6);
            v18[1] = o->to[1] + (((v18[1] - o->to[1]) * o->t) >> 6);
            v18[2] = o->to[2] + (((v18[2] - o->to[2]) * o->t) >> 6);
            o->t++;
        } else if ((bl = o->blend) < 0x400 && o->fB0 == 0) {
            o->f9F = 0xF;
            o->blend = bl + o->maxSpeed;
        } else if (sub->shots != 0) {
            BorgTube_TryFireAtPlayer(o, &v38, 0, 1);
            sub->shots--;
        } else {
            sub->f48 = 1;
            if (sub->angle > 0) {
                sub->angle = sub->angle - sub->step;
            } else {
                sub->angle = 0;
                sub->f36 = 0;
                sub->f48 = 0;
                sub->f49 = 0xF;
                sub->f4B = 1;
            }
        }
        Math_LookAtMatrix(v28, v18, v40);
        Math_RotateMatrixX(v40, o->mat, -sub->angle);
        break;
    }
    BorgTube_DetonateSphereNearPlayer(o);
}
