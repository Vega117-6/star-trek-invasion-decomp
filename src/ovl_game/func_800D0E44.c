/** Model_NodeToWorld @ 0x800D0E44 (GAME.OVL) [confirmed]
 * Node 8005c9c8[model]+idx*0x30: Math_EulerToMatrix from short node+0x18/0x1a/0x1c, rotates param_2, adds
 * node+8..+0x10, left shift of obj+0xd, matrix +0x10c and position +0x14: the node's local point in world
 * coordinates in param_4.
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

extern ModelType D_8005C9C8[];
void Math_EulerToMatrix(MATRIX *m, s32 rx, s32 ry, s32 rz);
VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);

void Model_NodeToWorld(Model *model, VECTOR *in, s32 index, VECTOR *out)
{
    MATRIX mat;
    VECTOR v;
    ModelNode *node;

    node = D_8005C9C8[model->type].nodes + index;
    Math_EulerToMatrix(&mat, node->rx, node->ry, node->rz);
    ApplyMatrixLV(&mat, in, &v);
    v.vx += node->x;
    v.vy += node->y;
    v.vz += node->z;
    v.vx <<= model->shift;
    v.vy <<= model->shift;
    v.vz <<= model->shift;
    ApplyMatrixLV(&model->mat, &v, &v);
    out->vx = v.vx + model->x;
    out->vy = v.vy + model->y;
    out->vz = v.vz + model->z;
}
