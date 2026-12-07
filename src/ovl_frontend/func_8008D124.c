/** StarMap_DrawModelPart @ 0x8008D124 (FRONTEND.OVL) [confirmed]
 * Read: draws only sub-object param_4 of the map's TRK model (handle 0x800AF534) with Gte_TransformVertices and
 * Model_DrawList*; no caller found (unused code).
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
    s32 *verts;
} Mesh;

typedef struct {
    Mesh *mesh;
    s16 pad4;
    s16 vertexCount;
} MeshObj;

typedef struct {
    s32 pad0;
    s32 pad4;
    MeshObj *obj;
} MeshSlot;

typedef struct {
    s32 count;
    MeshSlot *slots;
} Model;

typedef struct {
    s32 pad0;
    s32 pad4;
    VECTOR pos;
    u8 pad18[0x14];
    Model *model;
    u8 pad30[0xC];
} Part;

typedef struct {
    u8 pad0[0x10];
    s16 partCount;
    s16 pad12;
    Part *parts;
    u8 pad18[0x4C];
} StarMapEntry;

extern MATRIX D_8005B400;
extern MATRIX D_8005B450;
extern StarMapEntry D_8005C9B0[];
extern s32 D_800AF534;
extern void *D_80056AEC;
extern void *D_80056AE8;
extern u8 D_80059AD8[];
extern u8 D_8005AB70[];

void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
void SetLightMatrix(MATRIX *);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
void Gte_TransformVertices(s32 *, void *, void *, s32);
void Model_DrawListFT3(Mesh *);
void Model_DrawListFT4(Mesh *);
void Model_DrawListGT3(Mesh *);
void Model_DrawListGT4(Mesh *);

void StarMap_DrawModelPart(s32 arg0, VECTOR *offset, MATRIX *rot, s32 partIndex) {
    VECTOR delta;
    MATRIX rotMat;
    MATRIX lightMat;
    StarMapEntry *entry;
    Part *part;
    Model *model;
    MeshSlot *slot;
    s32 i;
    s32 j;

    MulMatrix0(&D_8005B400, rot, &rotMat);
    ApplyMatrixLV(&D_8005B400, offset, &delta);
    MulMatrix0(&D_8005B450, rot, &lightMat);
    SetLightMatrix(&lightMat);
    entry = &D_8005C9B0[D_800AF534];
    part = entry->parts;
    D_80056AEC = D_80059AD8;
    D_80056AE8 = D_8005AB70;
    for (i = 0; i < entry->partCount; i++, part++) {
        if (i == partIndex) {
            ApplyMatrixLV(&rotMat, &part->pos, (VECTOR *)D_8005B400.t);
            D_8005B400.t[0] += delta.vx;
            D_8005B400.t[1] += delta.vy;
            D_8005B400.t[2] += delta.vz;
            SetRotMatrix(&rotMat);
            SetTransMatrix(&D_8005B400);
            model = part->model;
            slot = model->slots;
            for (j = 0; j < model->count; j++, slot++) {
                Gte_TransformVertices(slot->obj->mesh->verts, D_80056AEC, D_80056AE8, slot->obj->vertexCount);
                Model_DrawListFT3(slot->obj->mesh);
                Model_DrawListFT4(slot->obj->mesh);
                Model_DrawListGT3(slot->obj->mesh);
                Model_DrawListGT4(slot->obj->mesh);
            }
        }
    }
}
