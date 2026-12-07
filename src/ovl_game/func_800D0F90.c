/** Model_WorldToNode @ 0x800D0F90 (GAME.OVL) [confirmed]
 * Inverse of Model_NodeDistanceToPoint: (world pos - obj+0x14) with the transpose of matrix obj+0x10C, >> scale
 * obj+0xd, minus node offset (table 8005C9C8 +0x30*n, +8..+0x10) and the transpose of the Euler matrix (node
 * +0x18..+0x1C); callers Borg_CollidePlayerShip and Borg_DetachPart.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct {
    u8 pad0[0x8];
    s32 x, y, z;
    u8 pad14[0x4];
    s16 rx, ry, rz;
    u8 pad1e[0x12];
} ModelNode;

typedef struct {
    ModelNode *nodes;
    u8 pad4[0x60];
} ModelType;

typedef struct {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[0x6];
    s32 x, y, z;
    u8 pad20[0xEC];
    MATRIX mat;
    u8 pad12C[0x34];
    s16 type;
} Model;

typedef struct {
    Model *model;
} ModelRef;

extern ModelType D_8005C9C8[];
void Math_EulerToMatrix(MATRIX *m, s32 rx, s32 ry, s32 rz);
VECTOR *ApplyTransposeMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
void Model_WorldToNode(ModelRef *ref, s32 unused, s32 index, VECTOR *in, VECTOR *out)
{
    MATRIX mat;
    Model *model;
    ModelNode *node;

    model = ref->model;
    node = D_8005C9C8[model->type].nodes + index;
    out->vx = in->vx - model->x;
    out->vy = in->vy - model->y;
    out->vz = in->vz - model->z;
    ApplyTransposeMatrixLV(&model->mat, out, out);
    out->vx >>= model->shift;
    out->vy >>= model->shift;
    out->vz >>= model->shift;
    out->vx -= node->x;
    out->vy -= node->y;
    out->vz -= node->z;
    Math_EulerToMatrix(&mat, node->rx, node->ry, node->rz);
    ApplyTransposeMatrixLV(&mat, out, out);
}
