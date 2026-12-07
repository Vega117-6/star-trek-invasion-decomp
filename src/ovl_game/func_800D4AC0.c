/** Model_DrawNode @ 0x800D4AC0 (GAME.OVL) [confirmed]
 * Node position relative to camera (DAT_80058C98+8) with scale shift, test Model_IsInView (node radius +6)
 * unless param_5, sets 8005B3C0/B430/98A0 and SetLightMatrix, draws the meshes (node list +0x28) with
 * Model_DrawMeshDepthCued or Obj_DrawSubMesh and, if param_6, with probability 1/11 per mesh a lightning bolt
 * Fx_DrawLightningBolt + particles + explosion; callers Borg_DrawInterior and BorgTube_DrawVisibleNodes.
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
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct Camera {
    u8 pad0[8];
    s32 x, y, z;
} Camera;

typedef struct MeshData {
    SVECTOR *verts;
    u8 pad4[4];
    s16 numVerts;
} MeshData;

typedef struct SubMesh {
    MeshData *data;
} SubMesh;

typedef struct MeshEntry {
    u8 pad0[8];
    SubMesh *sub;
} MeshEntry;

typedef struct MeshList {
    s32 count;
    MeshEntry *entries;
} MeshList;

typedef struct NodeObj {
    u8 pad0[6];
    s16 id;
    VECTOR pos;
    s16 rx, ry, rz;
    u8 pad1E[0xA];
    MeshList *meshes;
} NodeObj;

typedef struct Node {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[6];
    s32 x, y, z;
    u8 pad20[0xEC];
    MATRIX mat;
} Node;

extern Camera *D_80058C98;
extern s32 D_80056AE0;
extern s32 D_80056AF0;
extern s32 D_80056AF8;
extern MATRIX D_8005B400[];
extern VECTOR D_80059890[];
extern VECTOR D_8005B420;
extern MATRIX D_8005B430;
extern MATRIX D_80059870;
extern MATRIX D_8005B3C0;
extern MATRIX D_8005B450;
extern MATRIX D_800598A0;

void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
void ApplyMatrix(MATRIX *, SVECTOR *, VECTOR *);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void SetLightMatrix(MATRIX *);
s32 Model_IsInView(s32, s32, VECTOR *);
void Math_ShiftMatrixRot(MATRIX *, MATRIX *, s32);
void Math_EulerToMatrix(MATRIX *, s32, s32, s32);
void Obj_DrawSubMesh(Node *, SubMesh *);
void Model_DrawMeshDepthCued(Node *, SubMesh *);
s32 Math_RandRange(s32, s32);
void Fx_DrawLightningBolt(VECTOR *, VECTOR *, s32, s32, s32, s32);
void Fx_SpawnParticlesRandom(VECTOR *, s32, s32, s32, s32);
void Fx_SpawnExplosionAt(s32, VECTOR *, s32);
void Fx_SpawnDebrisPieces(Node *, s32, VECTOR *, s32);
int abs(int);

s32 Model_DrawNode(Node *node, NodeObj *obj, s32 *offset, s32 useSubMesh, s32 noCull, s32 sparks) {
    VECTOR a;
    VECTOR b;
    MATRIX rot;
    s32 bits;
    s32 n;
    s32 i;
    MeshList *list;
    MeshEntry *e;
    SVECTOR *p0;
    SVECTOR *p1;

    a.vx = node->x - D_80058C98->x;
    a.vy = node->y - D_80058C98->y;
    a.vz = node->z - D_80058C98->z;
    ApplyMatrixLV(&node->mat, &obj->pos, &b);
    a.vx += b.vx << node->shift;
    a.vy += b.vy << node->shift;
    a.vz += b.vz << node->shift;
    a.vx += offset[0];
    a.vy += offset[1];
    a.vz += offset[2];
    D_80056AF0 = 0;
    a.vx >>= node->shift;
    a.vy >>= node->shift;
    a.vz >>= node->shift;
    D_80056AE0 = node->shift;
    D_80056AF8 <<= node->shift;
    bits = (abs(a.vx) | abs(a.vy) | abs(a.vz)) >> 14;
    for (n = 0; bits != 0; n++) {
        D_80056AE0++;
        D_80056AF0++;
        bits >>= 1;
    }
    a.vx >>= n;
    a.vy >>= n;
    a.vz >>= n;
    ApplyMatrixLV(D_8005B400, &a, D_80059890);
    if (noCull == 0 && Model_IsInView(obj->id, node->shift, D_80059890) == 0) {
        goto skip;
    }
    D_8005B420.vx = D_80059890[0].vx << D_80056AE0;
    D_8005B420.vy = D_80059890[0].vy << D_80056AE0;
    D_8005B420.vz = D_80059890[0].vz << D_80056AE0;
    D_8005B430.t[0] = D_80059890[0].vx;
    D_8005B430.t[1] = D_80059890[0].vy;
    D_8005B430.t[2] = D_80059890[0].vz;
    Math_ShiftMatrixRot(&node->mat, &D_80059870, D_80056AF0);
    MulMatrix0(D_8005B400, &D_80059870, &D_8005B3C0);
    Math_EulerToMatrix(&rot, obj->rx, obj->ry, obj->rz);
    MulMatrix0(&D_8005B3C0, &rot, &D_8005B430);
    MulMatrix0(&D_8005B450, &rot, &D_800598A0);
    SetLightMatrix(&D_800598A0);

    list = obj->meshes;
    e = list->entries;
    for (i = 0; i < list->count; i++, e++) {
        if (useSubMesh != 0) {
            Obj_DrawSubMesh(node, e->sub);
        } else {
            Model_DrawMeshDepthCued(node, e->sub);
        }
        if (Math_RandRange(0, 10) == 0 && sparks != 0) {
            p0 = &e->sub->data->verts[Math_RandRange(0, e->sub->data->numVerts - 1)];
            p1 = &e->sub->data->verts[Math_RandRange(0, e->sub->data->numVerts - 1)];
            ApplyMatrix(&rot, p0, &a);
            ApplyMatrix(&rot, p1, &b);
            a.vx += obj->pos.vx;
            a.vy += obj->pos.vy;
            a.vz += obj->pos.vz;
            b.vx += obj->pos.vx;
            b.vy += obj->pos.vy;
            b.vz += obj->pos.vz;
            ApplyMatrixLV(&node->mat, &a, &a);
            ApplyMatrixLV(&node->mat, &b, &b);
            a.vx <<= node->shift;
            a.vy <<= node->shift;
            a.vz <<= node->shift;
            b.vx <<= node->shift;
            b.vy <<= node->shift;
            b.vz <<= node->shift;
            a.vx += node->x;
            a.vy += node->y;
            a.vz += node->z;
            b.vx += node->x;
            b.vy += node->y;
            b.vz += node->z;
            Fx_DrawLightningBolt(&a, &b, 8, 0x1FF, 0xDD3333, 0);
            Fx_SpawnParticlesRandom(&a, 0x808080, 5, 0x14, 0x186);
            Fx_SpawnParticlesRandom(&b, 0x808080, 5, 0x14, 0x186);
            if (Math_RandRange(0, 5) == 2) {
                Fx_SpawnExplosionAt(0, &a, 2);
                Fx_SpawnDebrisPieces(node, 2, &a, 7);
            }
        }
    }
    return 1;
skip:
    return 0;
}
